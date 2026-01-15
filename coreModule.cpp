#include <stack>
#include <iostream>

#include "coreModule.h"
#include "additionalFunctions.h"
#include "allDictionaries.h"
#include "personalDebugTools.h"

ExpressionNode* makeExpressionTree(const std::string& expressionStr, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo) {
    ErrorCode resultErrorCode = ERR_NOERROR;                                                  // Код ошибки работы по сборке дерева выражения

    std::vector<std::string> expressionWords = splitString(expressionStr, "[^\\s]+");          // Набор слов выражения, разделенных пробелами
    std::vector<int> expressionWordsPos = getWordsPosFromString(expressionStr, "[^\\s]+");     // Набор позиций слов выражения, разделенных пробелами
    std::vector<ExpressionNode*> exprNodesStack;                                              // Стек узлов дерева выражения

    ExpressionNode* operationNodeWithError = nullptr;                                         // Ошибочный узел-операция, у которого не хватает операндов

    // Сборка дерева выражения
    for (auto wordIter = expressionWords.begin(); wordIter != expressionWords.end() && resultErrorCode == ERR_NOERROR; wordIter++) { // Для каждого слова, и Пока не обнаружены ошибки
        ExpressionNode* currExprNode = convertStringToExprNode(*wordIter, expressionWordsPos[ wordIter - expressionWords.begin() ], expressionNeededInfo, errorsInfo); // Конвертировать слово в узел дерева выражения

        if (currExprNode != nullptr) { // Если конвертация прошла успешно
            if (currExprNode->getUserDefinedDataType() != nullptr && currExprNode->getUserDefinedDataType()->getMainDataType() == DT_NONE) { // Считать, что возникла ошибка, если пользователь указал некорректный тип данных
                resultErrorCode = ERR_EXPR_STR_004;
            }

            if (currExprNode->getNodeType() == NODE_OPER) { // Если узел является узлом-операцией
                unsigned int operArity = ((OperExprNode*)currExprNode)->getArity(); // Получить арность операции
                if (exprNodesStack.size() >= operArity) { // Если операции хватает операндов
                    ((OperExprNode*)currExprNode)->setOperands({ exprNodesStack.end() - operArity, exprNodesStack.end() }); // Привязать операнды к узлу-операции, взяв их со стека
                    exprNodesStack.erase( exprNodesStack.end() - operArity, exprNodesStack.end() ); // Удалить со стека взятые операнды
                }
                else {
                    resultErrorCode = ERR_EXPR_STR_003; // Считать, что возникла ошибка (операции не хватает операндов)
                    operationNodeWithError = currExprNode; // Запомнить узел-операцию, у которой не хватает операндов
                }
            }

            if (resultErrorCode == ERR_NOERROR) { // Добавить текущий узел в стек узлов, если в процессе его конвертации и обработки не возникло ошибок
                exprNodesStack.push_back(currExprNode);
            }
        }
        else {
            resultErrorCode = ERR_EXPR_STR_001; // Считать, что возникла ошибка (обнаружена неизвестная последовательность символов в выражении)
        }
    }

    if (exprNodesStack.size() > 1 && resultErrorCode != ERR_EXPR_STR_003) { // Если стек узлов содержит несколько узлов, и не была операция без нужного количества операндов
        resultErrorCode = ERR_EXPR_STR_002; // Считать, что возникла ошибка (обнаружены операнды, несвязанные операцией)
    }

    // Обработка найденных ошибок
    if (resultErrorCode == ERR_NOERROR) { // Если ошибок не было в процессе сборки дерева выражения
        return exprNodesStack.front(); // Считать результатом единственный элемент стека узлов
    }
    else if (resultErrorCode == ERR_EXPR_STR_002) { // ИначеЕсли обнаружены операнды, несвязанные операцией
        // Запомнить позиции найденных операндов без операции
        int firstUnrelateOperandPos = (*(exprNodesStack.end()-2))->getPositionInExpression();
        int secondUnrelateOperandPos = (*(exprNodesStack.end()-1))->getPositionInExpression();

        // Добавить найденную ошибку в общий набор ошибок работы программы
        errorsInfo.insert( ErrorInfo(ERR_EXPR_STR_002, { { firstUnrelateOperandPos, secondUnrelateOperandPos } } ) );
    }
    else if (resultErrorCode == ERR_EXPR_STR_003) { // ИначеЕсли обнаружена операция, которой не хватает операндов
        // Запомнить позицию найденной операции, арность найденной операции и реального количества узлов в стеке узлов
        int operationArity = ((OperExprNode*)operationNodeWithError)->getArity();
        int realOperandsCount = exprNodesStack.size();

        // Добавить найденную ошибку в общий набор ошибок работы программы
        errorsInfo.insert( ErrorInfo(ERR_EXPR_STR_003, { { operationNodeWithError->getPositionInExpression() }, { operationArity, realOperandsCount } } ) );
    }

    if (resultErrorCode != ERR_NOERROR) { // Если была обнаружена ошибка при сборке дерева выражения
        std::for_each( exprNodesStack.begin(), exprNodesStack.end(), [&](const auto& exprNode){ delete exprNode; } ); // Удалить созданные узлы со стека узлов
        return nullptr; // Считать результатом фиктивное значение узла дерева выражения
    }
}

void calculateExpressionTree(ExpressionNode* expressionTree, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo, std::vector<ExpressionNode*>& wrongNodes) {
    if ( expressionTree->getNodeType() == NODE_VAR ) // Если текущий узел является узлом-переменная
    {
        const auto& varIter = expressionNeededInfo.findVarInfoByVarName( ((VarExprNode*)expressionTree)->getVarId() );  // Произвести поиск переменной по её имени

        // Записать считанный тип данных найденной переменной в данный узел-переменную дерева выражения
        expressionTree->setRealDataType( new DataType( varIter->dataType ) );
    }
    else if ( expressionTree->getNodeType() == NODE_OPER ) // ИначеЕсли текущий узел является узлом-операцией
    {
        std::set<ErrorInfo> operandsErrorsInfo; // Набор описаний ошибок, связанный с вычислением типа данных операции

        // Определить типы данных операндов данной операции
        auto beginOperandIter = ((OperExprNode*)expressionTree)->getOperands().begin();
        auto endOperandIter = ((OperExprNode*)expressionTree)->getOperands().end();

        std::for_each( beginOperandIter, endOperandIter, [&](auto& operand){ calculateExpressionTree( operand, expressionNeededInfo, operandsErrorsInfo, wrongNodes ); } );

        // Вычислить тип данных операции
        if ( operandsErrorsInfo.empty() ) // Если все операнды являются неошибочными узлами
        {
            std::set<ErrorInfo> operationErrorsInfo; // Набор описаний ошибок, связанный с вычислением типа данных операции

            auto isCustomData = [&](const auto& dataType){  if (dataType == nullptr) return false;
                                                            bool isCustomData = dataType->getMainDataType() == DT_CLASS || dataType->getMainDataType() == DT_UNION || dataType->getMainDataType() == DT_STRUCT;
                                                            bool isReferenceOfCustomData = dataType->getMainDataType() == DT_REFERENCE && ( dataType->getBasicType()->getMainDataType() == DT_CLASS || dataType->getBasicType()->getMainDataType() == DT_UNION || dataType->getBasicType()->getMainDataType() == DT_STRUCT );
                                                            return isCustomData || isReferenceOfCustomData; };

            // Определить, имеют ли операнды операции пользовательские типы данных
            bool isFirstOperCustomData = false;
            bool isSecondOperCustomData = false;

            if ( std::find( nonOverloadableOperations.begin(), nonOverloadableOperations.end(), ((OperExprNode*)expressionTree)->getOperType() ) == nonOverloadableOperations.end() ) { // Если операция является перегружаемой операцией
                if (((OperExprNode*)expressionTree)->getArity() == 1 || ((OperExprNode*)expressionTree)->getArity() == 2 ) { // Если операция является унарной или бинарной
                    isFirstOperCustomData = isCustomData( ((OperExprNode*)expressionTree)->getOperands()[0]->getRealDataType() ); // Определить, является ли тип данных первого операнда пользовательским типом данных

                    if (((OperExprNode*)expressionTree)->getArity() == 2) { // Если операция является бинарной
                        isSecondOperCustomData = isCustomData( ((OperExprNode*)expressionTree)->getOperands()[1]->getRealDataType() ); // Определить, является ли тип данных второго операнда пользовательским типом данных
                    }
                }
            }

            if ( isFirstOperCustomData || isSecondOperCustomData ) {
                // Найти перегруженный оператор в виде метода или функции...
                std::string overloadOperatorName = ((OperExprNode*)expressionTree)->getExprNodeStr();

                std::set<ErrorInfo> operationErrorsInfo;
                ExpressionNode* overloadOperatorAsFunction = nullptr;
                ExpressionNode* overloadOperatorAsMethod = nullptr;

                //... Определить операнды перегруженной операции
                std::vector<ExpressionNode*> operatorOperands = std::vector<ExpressionNode*>( ((OperExprNode*)expressionTree)->getArity(), nullptr );

                if (operatorOperands.size() == 1) {
                    operatorOperands[0] = new VarExprNode("id");
                    operatorOperands[0]->setRealDataType(new DataType( ((OperExprNode*)expressionTree)->getOperands()[0]->getRealDataType() ));
                }
                else if (operatorOperands.size() == 2) {
                    if (isFirstOperCustomData) { operatorOperands[0] = new VarExprNode("id"); } else { operatorOperands[0] = new ValueExprNode(false, "", false); }
                    operatorOperands[0]->setRealDataType(new DataType( ((OperExprNode*)expressionTree)->getOperands()[0]->getRealDataType() ));

                    if (isSecondOperCustomData) { operatorOperands[1] = new VarExprNode("id"); } else { operatorOperands[1] = new ValueExprNode(false, "", false); }
                    operatorOperands[1]->setRealDataType(new DataType( ((OperExprNode*)expressionTree)->getOperands()[1]->getRealDataType() ));
                }

                //... Попробовать найти метод и функцию с найденными операндами перегруженной операции
                if (isFirstOperCustomData) {
                    overloadOperatorAsMethod = new MethodCallOperatorNode(overloadOperatorName, false, operatorOperands.size());
                    ((OperExprNode*)overloadOperatorAsMethod)->setOperands(operatorOperands);
                    ((OperExprNode*)overloadOperatorAsMethod)->calculate(expressionNeededInfo, operationErrorsInfo);
                }

                overloadOperatorAsFunction = new ScopeFuncCallOperatorNode(overloadOperatorName, true, operatorOperands.size());
                ((OperExprNode*)overloadOperatorAsFunction)->setOperands(operatorOperands);
                ((OperExprNode*)overloadOperatorAsMethod)->calculate(expressionNeededInfo, operationErrorsInfo);

                // Записать вычисленный тип данных, если перегруженный оператор удалось найти в одном экземпляре
                bool isMethodFound = overloadOperatorAsMethod->getRealDataType() != nullptr;
                bool isFunctionFound = overloadOperatorAsFunction->getRealDataType() != nullptr;

                if (isMethodFound && !isFunctionFound) {
                    ((OperExprNode*)expressionTree)->setRealDataType( new DataType(overloadOperatorAsMethod->getRealDataType()) );
                }
                else if (isFunctionFound && !isMethodFound) {
                    ((OperExprNode*)expressionTree)->setRealDataType( new DataType(overloadOperatorAsFunction->getRealDataType()) );
                }
                else if (isMethodFound && isFunctionFound) {
                    std::string methodReturnType = overloadOperatorAsMethod->getRealDataType()->toString();
                    std::string functionReturnType = overloadOperatorAsFunction->getRealDataType()->toString();

                    std::string methodNamespace = "";

                    std::string operands = "";
                    int i=0;
                    for (const auto& operandInfo : ((OperExprNode*)expressionTree)->getOperands()) {
                        if (i != 0) {
                            operands += " ";
                        }
                        operands += operandInfo->getRealDataType()->toString();
                        i++;
                    }

                    std::string methodSignature = methodReturnType + " " + methodNamespace + "#" + overloadOperatorName + "( " + operands + " )";
                    std::string functionSignature = functionReturnType + " " + overloadOperatorName + "( " + operands + " )";

                    errorsInfo.insert( ErrorInfo(ERR_EXPR_CALC_FUNC_003, { { expressionTree->getPositionInExpression() }, { methodSignature, functionSignature } }) );
                }

                ((OperExprNode*)overloadOperatorAsMethod)->setOperands({});
                ((OperExprNode*)overloadOperatorAsFunction)->setOperands({});

                if (overloadOperatorAsMethod) delete overloadOperatorAsMethod;
                if (overloadOperatorAsFunction) delete overloadOperatorAsFunction;

                for (auto& operandInfo : operatorOperands) {
                    delete operandInfo;
                }
            }
            else {
                ((OperExprNode*)expressionTree)->calculate(expressionNeededInfo, operationErrorsInfo); // Выполнить правила вычисления типа данных выражения на данной операции
            }

            if ( !operationErrorsInfo.empty() ) // Если возникли ошибки при вычислении типа данных результата выполнения операции
            {
                errorsInfo.insert( operationErrorsInfo.begin(), operationErrorsInfo.end() ); // Добавить полученные ошибки в набор ошибок вычисления дерева выражения
                expressionTree->setRealDataType( new DataType(DT_NONE, 0, nullptr, "", nullptr) ); // Пометить данный узел как ошибочный узел дерева выражения
            }
        }
        else
        {
            errorsInfo.insert( operandsErrorsInfo.begin(), operandsErrorsInfo.end() ); // Добавить полученные ошибки в набор ошибок вычисления дерева выражения
            expressionTree->setRealDataType( new DataType(DT_NONE, 0, nullptr, "", nullptr) ); // Пометить данный узел как ошибочный узел дерева выражения
        }
    }

    DataType* userDefDType = (DataType*)expressionTree->getUserDefinedDataType();
    DataType* realDType = (DataType*)expressionTree->getRealDataType();

    if ( userDefDType != nullptr && !compareTwoDTypes( userDefDType, realDType ) ) // Если тип данных был указан пользователем и не соотвествует вычисленному типу данных, и тип данных данного узла был вычислен успешно
    {
        wrongNodes.push_back(expressionTree); // Считать, данный узел неверным, записав его в набор неверных узлов
    }
}

ExpressionNode* convertStringToExprNode(const std::string& exprNodeStr, int exprNodePos, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* convertedExprNode = nullptr; // Результирующий отконвертированный из строки узел дерева выражения

    std::regex exprNodeStrTemplate("([^$,])+([$]([^$,])+(([^$,])+)*[$])?"); // Шаблон узла дерева выражения
    if ( !std::regex_match(exprNodeStr, exprNodeStrTemplate) ) // Если строка не соответстует шаблону узла дерева выражения
    {
        errorsInfo.insert( ErrorInfo( ERR_EXPR_STR_001, { {exprNodePos} } ) );
    }

    // Выделить из строки информацию об узле дерева выражения и о типе данных, который пользователь указал, если тип данных приведен...
    int delimiterPos = exprNodeStr.find_first_of("$"); //... Найти позицию разделителя между описанием узла и его типа данных
    std::string nodeInfoStr = exprNodeStr.substr(0, delimiterPos); //... Выделить информацию об узле
    //... Выделить информацию о типе данных, указанному пользователем, убрав знаки разделителей, расположенных в начале и конце
    std::string dataTypeStr = "";
    if (delimiterPos != std::string::npos)
    {
        dataTypeStr = exprNodeStr.substr(delimiterPos+1, exprNodeStr.size()-delimiterPos-2);
    }

    // Конвертировать строку с типом данных, указанный пользователем, в тип данных и записать в результирующий узел...
    std::vector<std::string> dataTypeStrVec;    // Набор строк типов данных, указанных пользователем для узла дерева выражения
    DataType* dataTypeInfo = nullptr;           // Тип данных, указанный пользователем
    bool isDataTypeErroneous = false;           // Признак того, что тип данных указанный пользователем не корректен
    std::set<ErrorInfo> dataTypeErrorsInfo;     // Ошибки при конвертации типа данных

    if (dataTypeStr != "") //... Выделить подстроки с отдельными типами данных из строки с указанными пользователем типами данных, если пользователь указал тип данных
    {
        dataTypeInfo = new DataType( dataTypeStr, exprNeedInfo, dataTypeErrorsInfo );
    }

    // Конвертировать строку с информацией об узле дерева выражения...
    ExpressionNode* valueExprNode = convertStrToValueExprNode(nodeInfoStr, exprNeedInfo);   //... попытаться конвертировать строку в узел-значение дерева выражения
    ExpressionNode* varExprNode = convertStrToVarExprNode(nodeInfoStr, exprNeedInfo);       //... попытаться конвертировать строку в узел-переменную дерева выражения
    ExpressionNode* operExprNode = convertStrToOperExprNode(nodeInfoStr, exprNeedInfo);     //... попытаться конвертировать строку в узел-операцию дерева выражения

    if ( valueExprNode != nullptr && varExprNode == nullptr ) // Если конвертация строку в узел-значение произошла успешно и не удалось отконвертировать строку в узел-переменную
    {
        convertedExprNode = valueExprNode; // Считать результатом полученный узел-значение
    }
    else if ( varExprNode != nullptr ) // ИначеЕсли конвертация строку в узел-переменную произошла успешно
    {
        convertedExprNode = varExprNode; // Считать результатом полученный узел-переменную
    }
    else if ( operExprNode != nullptr ) // ИначеЕсли конвертация строку в узел-операцию произошла успешно
    {
        convertedExprNode = operExprNode; // Считать результатом полученный узел-операцию
    }
    else
    {
        // Считать, что возникла ошибка при конвертации слова в узел дерева выражения
        errorsInfo.insert( ErrorInfo( ERR_EXPR_STR_001, { {exprNodePos} } ) );
    }

    if ( convertedExprNode != nullptr ) // Если узел был отконвертирован успешно
    {
        if ( convertedExprNode->getNodeType() == NODE_OPER && dataTypeInfo == nullptr ) // Если пользователь не указал тип данных у операции
        {
            // Считать, что возникла ошибка при конвертации слова в узел дерева выражения
            errorsInfo.insert( ErrorInfo( ERR_EXPR_STR_005, { {exprNodePos} } ) );

            delete convertedExprNode;       // Освободить память, выделенную под отконвертированный узел дерева выражения
            convertedExprNode = nullptr;    // Считать, что узел не был отконвертирован успешно
        }
        else if ( convertedExprNode->getNodeType() == NODE_VALUE && ((ValueExprNode*)convertedExprNode)->checkIfDataType() && dataTypeInfo != nullptr ) // ИначеЕсли пользователь указал тип данных у узла-значения, которое является типом данных
        {
            // Считать, что возникла ошибка при конвертации слова в узел дерева выражения
            errorsInfo.insert( ErrorInfo( ERR_EXPR_STR_006, { {exprNodePos} } ) );

            delete convertedExprNode;       // Освободить память, выделенную под отконвертированный узел дерева выражения
            convertedExprNode = nullptr;    // Считать, что узел не был отконвертирован успешно
        }
        else if (dataTypeErrorsInfo.empty()) // ИначеЕсли не возникло ошибок при конвертации типа данных, который был указан пользователем
        {
            convertedExprNode->setPositionInExpression( exprNodePos ); // записать в узел позицию узла в исходной строке выражения

            if (dataTypeStr != "") // Если пользователь указал тип данных
            {
                convertedExprNode->setUserDataType( dataTypeInfo ); // записать в узел тип данных, заданный пользователем
            }
        }
        else
        {
            // Считать, что возникла ошибка при конвертации типа данных
            ExplainErrorInfo dtypeExplainErrorsInfo = { { exprNodePos }, {} };

            for (const auto& dataTypeErrorInfo : dataTypeErrorsInfo)
            {
                auto dtypeErrorsInfo = dataTypeErrorInfo.getAdditionalInfo().front().front();
                ErrorCode dtypeErrorCode = *std::get_if<ErrorCode>(&dtypeErrorsInfo);

                dtypeExplainErrorsInfo.at(1).push_back(dtypeErrorCode);
            }

            errorsInfo.insert( ErrorInfo( ERR_EXPR_STR_004, dtypeExplainErrorsInfo ) );

            delete convertedExprNode;       // Освободить память, выделенную под отконвертированный узел дерева выражения
            convertedExprNode = nullptr;    // Считать, что узел не был отконвертирован успешно
        }
    }

    return convertedExprNode;
}

ExpressionNode* convertStrToValueExprNode(const std::string& valueNodeStr, const ExpressionNeededInfo& expressionNeededInfo)
{
    ExpressionNode* result = nullptr;                                                       // Узел-значение, которое получится в результате конветрации
    DataType* resultDataType = nullptr;                                                     // Тип данных узла-значения

    std::regex isBoolValueTempl("(true|false)");                                          // Шаблон логического значения
    std::regex isIntValueTempl("([+]|[-])?[0-9]+");                                       // Шаблон целочисленного значения
    std::regex isFloatValueTempl("([+]|[-])?(([0-9]+[.][0-9]*)|([0-9]*[.][0-9]+))");      // Шаблон дробного значения

    if ( std::regex_match(valueNodeStr, isBoolValueTempl) ) // Если строка соотвествует шаблону логического значения
    {
        // Создать узел-значение логического значения
        result = new ValueExprNode();
        resultDataType = new DataType(DT_BOOL, 0, nullptr, "", nullptr);
    }
    else if ( std::regex_match(valueNodeStr, isIntValueTempl) ) // Если строка соотвествует шаблону целочисленного значения
    {
        // Создать узел-значение целочисленного значения
        result = new ValueExprNode();
        resultDataType = new DataType(DT_INT, 0, nullptr, "", nullptr);
    }
    else if ( std::regex_match(valueNodeStr, isFloatValueTempl) ) // Если строка соотвествует шаблону дробного значения
    {
        // Создать узел-значение дробного значения
        result = new ValueExprNode();
        resultDataType = new DataType(DT_FLOAT, 0, nullptr, "", nullptr);
    }
    else if ( expressionNeededInfo.getExprScope() != nullptr && valueNodeStr == "this" )
    {
        std::set<ErrorInfo> thisPtrErrors;

        result = new ValueExprNode(false, "", true);
        // resultDataType = new DataType("*" + expressionNeededInfo.getExprScopeName(), expressionNeededInfo, thisPtrErrors); ================================================================================
    }
    else
    {
        // Искать перечислимый тип данных, имя одного из перечислителей которых совпадает с заданной строкой
        const auto enumWithEnumer = expressionNeededInfo.findEnumInfoByEnumerName( valueNodeStr );

        if ( !enumWithEnumer.empty() ) // Если поиск перечислимого типа данных прошёл успешно
        {
            result = new ValueExprNode();
            resultDataType = new DataType(DT_ENUM, 0, nullptr, enumWithEnumer.front()->id, nullptr);
        }

        // Искать заданную строку среди наименований типов данных
        if ( result == nullptr)
        {
            // Попытаться отконвертировать строку в тип данных
            std::set<ErrorInfo> dtypeErrorsInfo;
            DataType* valueDType = new DataType( valueNodeStr, expressionNeededInfo, dtypeErrorsInfo);

            if (dtypeErrorsInfo.empty() && valueDType->getMainDataType() != DT_REFERENCE) // Если конвертация прошла успешно и тип данных не является ссылкой
            {
                result = new ValueExprNode(true, "", false);
                resultDataType = valueDType;
            }
            else
            {
                delete valueDType;
            }
        }

        // Искать заданную строку среди наименований перечислимых типов данных
        const auto enumInfo = expressionNeededInfo.findEnumInfo(valueNodeStr);

        if ( result == nullptr && enumInfo != nullptr ) // ИначеЕсли заданная строка была найдена среди перечислимых типов данных
        {
            result = new ValueExprNode(true, enumInfo->id, false);
            resultDataType = new DataType(DT_ENUM, 0, nullptr, enumInfo->id, nullptr);
        }

        // Искать заданную строку среди наименований пользовательских типов данных
        std::vector<std::string> valueNodeAsWords = splitString(valueNodeStr, "[^\\#]+");
        std::vector<CustomDataInfo*> foundCustomData = expressionNeededInfo.findCustomDataInfo( std::vector<std::string>(valueNodeAsWords) );

        if ( result == nullptr && !foundCustomData.empty() ) // ИначеЕсли заданная строка была найдена среди пользовательских типов данных
        {
            result = new ValueExprNode(true, foundCustomData.front()->id, false);
            resultDataType = new DataType(foundCustomData.front()->type, 0, nullptr, foundCustomData.front()->id, foundCustomData.front());
        }
    }

    if (result != nullptr)
      result->setRealDataType( resultDataType );

    return result;
}

ExpressionNode* convertStrToVarExprNode(const std::string& varNodeStr, const ExpressionNeededInfo& expressionNeededInfo)
{
    ExpressionNode* result = nullptr; // Узел-переменная, которая получится в результате конветрации

    // Провести поиск среди глобальных переменных
    const VariableInfo* varInfo = expressionNeededInfo.findVarInfoByVarName(varNodeStr);

    if (varInfo != nullptr) // Если поиск среди глобальных переменных или полей пользовательских типов данных прошёл успешно
    {
        result = new VarExprNode(varNodeStr); // Создать узел-переменную и заполнить её необходимой информацией
    }

    return result;
}

ExpressionNode* convertStrToOperExprNode(const std::string& operNodeStr, const ExpressionNeededInfo& expressionNeededInfo)
{
    ExpressionNode* result = nullptr; // Узел-операция, которая получится в результате конветрации

    // Провести поиск среди базовых операций
    if ( std::regex_match(operNodeStr, std::regex("([+]|[-]|[*]|[/])")) ) // Если бинарная арифметическая операция
    {
        result = new BinaryArithmeticOperatorNode( binArithmTypeDict[operNodeStr] );
    }
    else if ( std::regex_match(operNodeStr, std::regex("((#[+])|(#[-]))")) ) // Если унарная арифметическая операция
    {
        result = new UnaryArithmeticOperatorNode( unArithmTypeDict[operNodeStr] );
    }
    else if ( std::regex_match(operNodeStr, std::regex("([%])")) ) // Если бинарная целочисленная арифметическая операция
    {
        result = new BinaryIntArithmeticOperatorNode();
    }
    else if ( std::regex_match(operNodeStr, std::regex("(([+][+][_])|([-][-][_])|([_][+][+])|([_][-][-]))")) ) // Если унарная целочисленная арифметическая операция
    {
        result = new UnaryIntArithmeticOperatorNode( unIntArithmTypeDict[operNodeStr] );
    }
    else if ( std::regex_match(operNodeStr, std::regex("(=|[+]=|[-]=|[*]=|[/]=|[&]=|[|]=|\^=|[%]=|[<][<]=|[>][>]=)")) ) // Если операция присваивания
    {
        result = new AssigningOperatorNode( assignTypeDict[operNodeStr] );
    }
    else if ( std::regex_match(operNodeStr, std::regex("([&]|[|]|\^|[<][<]|[>][>])")) ) // Если бинарная побитовая операция
    {
        result = new BinBitwiseOperatorNode( binBitwiseTypeDict[operNodeStr] );
    }
    else if ( std::regex_match(operNodeStr, std::regex("([~])")) ) // Если унарная побитовая операция
    {
        result = new UnBitwiseOperatorNode();
    }
    else if ( std::regex_match(operNodeStr, std::regex("([&][&]|[|][|])")) ) // Если бинарная логическая операция
    {
        result = new BinaryLogicOperatorNode( binLogicTypeDict[operNodeStr] );
    }
    else if ( std::regex_match(operNodeStr, std::regex("([!])")) ) // Если унарная логическая операция
    {
        result = new UnaryLogicOperatorNode();
    }
    else if ( std::regex_match(operNodeStr, std::regex("(==|[!]=|[<]=|[>]=|[<]|[>])")) ) // Если операция сравнения
    {
        result = new ComparisonOperatorNode( compareTypeDict[operNodeStr] );
    }
    else if ( std::regex_match(operNodeStr, std::regex("(\\[\\])")) ) // Если операция доступа к элементу массива
    {
        result = new AccessArrElemOperatorNode();
    }
    else if ( std::regex_match(operNodeStr, std::regex("([#][*])")) ) // Если операция разыменовывания указателя
    {
        result = new DereferPointerOperatorNode();
    }
    else if ( std::regex_match(operNodeStr, std::regex("(typecast)")) ) // Если операция приведения типа данных
    {
        result = new TypecastOperatorNode();
    }
    else if ( std::regex_match(operNodeStr, std::regex("(sizeof)")) ) // Если операция получения размера типа данных
    {
        result = new SizeofOperatorNode();
    }
    else if ( std::regex_match(operNodeStr, std::regex("[.][_A-Za-z]+[_A-Za-z0-9]*")) ) // Если операция доступа к полю пользовательского типа данных
    {
        std::string name = operNodeStr.substr(1, operNodeStr.size()-1);
        result = new AccessFieldOperatorNode(name, false);
    }
    else if ( std::regex_match(operNodeStr, std::regex("[-][>][_A-Za-z]+[_A-Za-z0-9]*")) ) // Если операция доступа к полю пользовательского типа данных по указателю
    {
        std::string name = operNodeStr.substr(2, operNodeStr.size()-2);
        result = new AccessFieldOperatorNode(name, true);
    }
    else if ( std::regex_match(operNodeStr, std::regex("([:][:])[_A-Za-z]+[_A-Za-z0-9]*")) ) // Если операция разрешения области видимости
    {
        std::string name = operNodeStr.substr(2, operNodeStr.size()-2);
        result = new ScopeOperatorNode(name, false);
    }
    else if ( std::regex_match(operNodeStr, std::regex("([_][:][:])[_A-Za-z]+[_A-Za-z0-9]*")) ) // Если операция разрешения глобальной области видимости
    {
        std::string name = operNodeStr.substr(3, operNodeStr.size()-3);
        result = new ScopeOperatorNode(name, true);
    }
    else if ( std::regex_match(operNodeStr, std::regex("[@][0-9]+[_A-Za-z]+[_A-Za-z0-9]*")) ) // Если вызов функции
    {
        std::regex operCountRegex("[0-9]+");
        std::regex nameRegex("[_A-Za-z]+[_A-Za-z0-9]*");

        std::sregex_token_iterator operCountIter(operNodeStr.begin(), operNodeStr.end(), operCountRegex);
        std::sregex_token_iterator nameIter(operNodeStr.begin(), operNodeStr.end(), nameRegex);

        result = new FuncCallOperatorNode( nameIter->str(), std::atoi(operCountIter->str().c_str()) );
    }
    else if ( std::regex_match(operNodeStr, std::regex("[@][0-9]+[.][_A-Za-z]+[_A-Za-z0-9]*")) ) // Если вызов метода
    {
        std::regex operCountRegex("[0-9]+");
        std::regex nameRegex("[_A-Za-z]+[_A-Za-z0-9]*");

        std::sregex_token_iterator operCountIter(operNodeStr.begin(), operNodeStr.end(), operCountRegex);
        std::sregex_token_iterator nameIter(operNodeStr.begin(), operNodeStr.end(), nameRegex);

        result = new MethodCallOperatorNode( nameIter->str(), false, std::atoi(operCountIter->str().c_str())+1 );
    }
    else if ( std::regex_match(operNodeStr, std::regex("[@][0-9]+[-][>][_A-Za-z]+[_A-Za-z0-9]*")) ) // Если вызов метода через указатель
    {
        std::regex operCountRegex("[0-9]+");
        std::regex nameRegex("[_A-Za-z]+[_A-Za-z0-9]*");

        std::sregex_token_iterator operCountIter(operNodeStr.begin(), operNodeStr.end(), operCountRegex);
        std::sregex_token_iterator nameIter(operNodeStr.begin(), operNodeStr.end(), nameRegex);

        result = new MethodCallOperatorNode( nameIter->str(), true, std::atoi(operCountIter->str().c_str())+1 );
    }
    else if ( std::regex_match(operNodeStr, std::regex("[@][0-9]+[:][:][_A-Za-z]+[_A-Za-z0-9]*")) ) // Если статический метод
    {
        std::regex operCountRegex("[0-9]+");
        std::regex nameRegex("[_A-Za-z]+[_A-Za-z0-9]*");

        std::sregex_token_iterator operCountIter(operNodeStr.begin(), operNodeStr.end(), operCountRegex);
        std::sregex_token_iterator nameIter(operNodeStr.begin(), operNodeStr.end(), nameRegex);

        result = new ScopeFuncCallOperatorNode( nameIter->str(), false, std::atoi(operCountIter->str().c_str())+1 );
    }
    else if ( std::regex_match(operNodeStr, std::regex("[@][0-9]+[_][:][:][_A-Za-z]+[_A-Za-z0-9]*")) ) // Если статический метод через глобальную область видимости
    {
        std::regex operCountRegex("[0-9]+");
        std::regex nameRegex("[_A-Za-z]+[_A-Za-z0-9]*");

        std::sregex_token_iterator operCountIter(operNodeStr.begin(), operNodeStr.end(), operCountRegex);
        std::sregex_token_iterator nameIter(operNodeStr.begin(), operNodeStr.end(), nameRegex);

        result = new ScopeFuncCallOperatorNode( nameIter->str(), true, std::atoi(operCountIter->str().c_str()) );
    }

    if (result != nullptr) {
        ((OperExprNode*)result)->setExprNodeStr(operNodeStr);
    }

    return result;
}
