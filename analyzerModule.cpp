#include "analyzerModule.h"
#include "additionalFunctions.h"

#include <iostream>
#include <algorithm>

#include "exprNeedInfo.h"

bool isCPPkeyword(const std::string& identificator) {
    std::vector<std::string> allCPPkeywords = { "alignas",          "alignof",      "and",          "and_eq",       "asm",          "atomic_cancel",    "atomic_commit",    "atomic_noexcept",  "auto",             "bitand",       "bitor",
                                                "bool",             "break",        "case",         "catch",        "char",         "char8_t",          "char16_t",         "char32_t",         "class",            "compl",        "concept",
                                                "const",            "consteval",    "constexpr",    "constinit",    "const_cast",   "continue",         "co_await",         "co_return",        "co_yield",         "decltype",     "default",
                                                "delete",           "do",           "double",       "dynamic_cast", "else",         "enum",             "explicit",         "export",           "extern",           "false",        "float",
                                                "for",              "friend",       "goto",         "if",           "inline",       "int",              "long",             "mutable",          "namespace",        "new",          "noexcept",
                                                "not",              "not_eq",       "nullptr",      "operator",     "or",           "or_eq",            "private",          "protected",        "public",           "reflexpr",     "register",
                                                "reinterpret_cast", "requires",     "return",       "short",        "signed",       "sizeof",           "static",           "static_assert",    "static_cast",      "struct",       "switch",
                                                "synchronized",     "template",     "this",         "thread_local", "throw",        "true",             "try",              "typedef",          "typeid",           "typename",     "union",
                                                "unsigned",         "using",        "virtual",      "void",         "volatile",     "wchar_t",          "while",            "xor",              "xor_eq"  };

    return ( std::find(allCPPkeywords.begin(), allCPPkeywords.end(), identificator) != allCPPkeywords.end() );
}

bool hasXMLNodeGivenAttribs(const tinyxml2::XMLNode* xmlNode, const std::set<std::string>& attribsNames, const std::set<std::string>& extraAttribsNames, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName) {
    bool result = true;                                                                       // Признак успешности проверки
    std::vector<tinyxml2::XMLAttribute*> attribsByNames( attribsNames.size(), nullptr );      // Набор аттрибутов, распределенных по именам

    // Распределить аттрибуты узла по именам
    tinyxml2::XMLAttribute* currAttrib = (tinyxml2::XMLAttribute*)xmlNode->ToElement()->FirstAttribute();     // Текущий аттрибут рассматриваемого узла

    while (currAttrib != nullptr) { // Пока не рассмотрели все аттрибуты
        std::string currAttribName = currAttrib->Name();                                                                // Имя текущего аттрибута

        auto currAttribIter = std::find(attribsNames.begin(), attribsNames.end(), currAttribName);                      // Найденный аттрибут внутри набора наименований аттрибутов
        int currAttribIndex = std::distance( attribsNames.begin(), currAttribIter );                                    // Позиция текущего аттрибута внутри набора наименований аттрибутов
        int endAttribIndex = std::distance( attribsNames.begin(), attribsNames.end() );                                 // Фиктивная позиция аттрибута внутри набора наименований аттрибутов

        auto currExtraAttribIter = std::find(extraAttribsNames.begin(), extraAttribsNames.end(), currAttribName);       // Найденный аттрибут внутри набора наименований дополнительных аттрибутов
        int currExtraAttribIndex = std::distance( extraAttribsNames.begin(), currExtraAttribIter );                     // Позиция текущего аттрибута внутри набора наименований дополнительных аттрибутов
        int endExtraAttribIndex = std::distance( extraAttribsNames.begin(), extraAttribsNames.end() );                  // Фиктивная позиция аттрибута внутри набора наименований дополнительных аттрибутов

        if (currAttribIndex != endAttribIndex) { // Если удалось найти аттрибут по имени
            attribsByNames.at( currAttribIndex ) = currAttrib; // Добавить его в соответствующую позицию в наборе аттрибутов, распределенных по именам
        }
        else if (currExtraAttribIndex == endExtraAttribIndex) { // ИначеЕсли аттрибут не был найден среди дополнительных аттрибутов, считать, что возникла ошибка наличия неизвестного аттрибута узла
            errorsInfo.insert( ErrorInfo( ERR_FILE_XML_004, { { xmlFileName, xmlNode->GetLineNum() }, { currAttrib->Name() } } ) );
            result = false;
        }

        currAttrib = (tinyxml2::XMLAttribute*)currAttrib->Next(); // Перейти к следующему аттрибуту узла
    }

    // Определить, каких аттрибутов не хватает, и какие аттрибуты встречаются несколько раз
    for (unsigned int i=0; i<attribsByNames.size(); i++) { // Для каждого наименования аттрибута
        if (attribsByNames.at(i) == nullptr) { // Если аттрибута с данным именем нет
            // Считать, что возникла ошибка отсутствия аттрибута с данным именем
            errorsInfo.insert( ErrorInfo( ERR_FILE_XML_003, { { xmlFileName, xmlNode->GetLineNum() }, { *std::next(attribsNames.begin(), i) } } ) );
            result = false;
        }
    }

    return result;
}

bool hasVarsXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName, bool areFields) {
    bool result = true;                                                       // Признак успешности проверки
    tinyxml2::XMLNode* currVarNode = (tinyxml2::XMLNode*)xmlNode;             // Текущий узел описания переменной

    // Проверить описания переменных
    std::string varNodeType = ( areFields ? "field" : "variable" ); // Тип узла с описанием переменной (переменная или поле пользовательского типа данных)

    while (currVarNode != nullptr) { // Пока не рассмотрели все описания переменных / полей
        if ( std::string(currVarNode->Value()) == varNodeType ) { // Если текущий узел XML дерева является узлом описания переменной / поля
            bool hasVarNodeMainAttribs; // Признак наличия необходимых аттрибутов у узла переменной / поля

            if (areFields) { // Если происходит рассмотрение переменных
                hasVarNodeMainAttribs = hasXMLNodeGivenAttribs(currVarNode, {"name", "dtype"}, {"static"}, errorsInfo, xmlFileName); // Проверить наличие основных аттрибутов у текущего узла переменной
            }
            else { // Иначе если происходит рассмотрение полей пользовательского типа данных
                hasVarNodeMainAttribs = hasXMLNodeGivenAttribs(currVarNode, {"name", "dtype"}, {}, errorsInfo, xmlFileName); // Проверить наличие основных аттрибутов вместе с признаком статичности у текущего узла поля
            }

            result &= hasVarNodeMainAttribs; // Определить признак успешности проверки структуры XML дерева на основании проверки наличия основных аттрибутов у текущего узла переменной / поля
        }
        else { // Иначе считать, что возникла ошибка, если был обнаружен неизвестный узел среди узлов переменных
            errorsInfo.insert( ErrorInfo( ERR_FILE_XML_001, { { xmlFileName, currVarNode->GetLineNum() }, { currVarNode->Value() } } ) );
            result &= false;
        }

        currVarNode = currVarNode->NextSibling(); // Перейти к следующему узла переменной
    }

    return result;
}

bool hasFuncsXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName, bool areMethods) {
    bool result = true;                                                         // Результат проверки на правильность структуры
    tinyxml2::XMLNode* currFuncNode = (tinyxml2::XMLNode*)xmlNode;                               // Начальный узел XML дерева с описанием функции

    // Проверить описания функций
    std::string funcNodeType = ( areMethods ? "method" : "function" ); // Тип узла с описанием функции (функция или метод)

    while (currFuncNode != nullptr) { // Пока не просмотрели все узлы XML дерева с описанием перечислимых типов данных
        if ( std::string(currFuncNode->Value()) == funcNodeType ) { // Если узел является узлом с описанием функции / метода
            // Проверить наличие необходимых аттрибутов у текущего узла функции / метода
            bool hasFuncNodeMainAttribs; // Признак наличия необходимых аттрибутов у узла функции / метода

            if (!areMethods) { // Если происходит рассмотрение полей пользовательского типа данных
                hasFuncNodeMainAttribs = hasXMLNodeGivenAttribs(currFuncNode, {"name", "return"}, {}, errorsInfo, xmlFileName); // Проверить наличие основных аттрибутов у текущего узла функции
            }
            else { // Иначе если происходит рассмотрение полей пользовательского типа данных
                hasFuncNodeMainAttribs = hasXMLNodeGivenAttribs(currFuncNode, {"name", "return"}, {"static"}, errorsInfo, xmlFileName); // Проверить наличие основных аттрибутов вместе с признаком статичности у текущего узла метода
            }

            result &= hasFuncNodeMainAttribs; // Определить признак успешности проверки структуры XML дерева на основании проверки наличия основных аттрибутов у текущего узла функции / метода

            // Проверить корректность описания формальных параметров функции / метода
            tinyxml2::XMLNode* currFormalParamNode = currFuncNode->FirstChild(); // Начальный узел описания формального параметра текущего узла с описанием функции / метода

            while (currFormalParamNode != nullptr) { // Пока не рассмотрели все формальные параметры текущего узла
                result &= hasXMLNodeGivenAttribs(currFormalParamNode, {"dtype"}, {"predefined"}, errorsInfo, xmlFileName); // Проверить наличие необходимых аттрибутов у описания текущего узла функции / метода

                if ( !currFormalParamNode->NoChildren() ) { // Считать, что возникла ошибка, если у текущего узла формального параметра есть дочерние узлы
                    errorsInfo.insert( ErrorInfo( ERR_FILE_XML_002, { { xmlFileName, currFormalParamNode->GetLineNum() }, { currFormalParamNode->Value() } } ) );
                    result &= false;
                }

                currFormalParamNode = currFormalParamNode->NextSibling(); // Перейти к следующему формальному параметру текущего узла функции / метода
            }
        }
        else { // Иначе считать, что возникла ошибка, если был обнаружен неизвестный узел среди узлов функций / методов
            errorsInfo.insert( ErrorInfo( ERR_FILE_XML_001, { { xmlFileName, currFuncNode->GetLineNum() }, { currFuncNode->Value() } } ) );
            result &= false;
        }

        currFuncNode = currFuncNode->NextSibling(); // Перейти к следующему узла функции / метода
    }

    return result;
}

bool hasCustomDataXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName) {
    bool result = true;                                                         // Результат проверки на правильность структуры
    tinyxml2::XMLNode* customNode = (tinyxml2::XMLNode*)xmlNode;                                 // Начальный узел XML дерева с описанием пользовательских типа данных

    // Проверить описания пользовательских типов данных
    while (customNode != nullptr) {
        if ( std::string(customNode->Value()) == "customData") {
            // Анализ текущего пользовательского типа данных
            result &= hasXMLNodeGivenAttribs(customNode, {"name", "type", "namespaceStr"}, {}, errorsInfo, xmlFileName);

            // Анализ состовляющих текущего пользовательского типа данных
            tinyxml2::XMLNode* customModuleNode = customNode->FirstChild();

            std::vector<std::string> customModuleAnalyzed;

            while (customModuleNode != nullptr) {
                bool isAlreadyAnalyzed = ( std::find( customModuleAnalyzed.begin(), customModuleAnalyzed.end(), customModuleNode->Value() ) != customModuleAnalyzed.end() );

                if (!isAlreadyAnalyzed) {
                    if ( std::string(customModuleNode->Value()) == "fields" ) {
                        result &= hasVarsXMLDocumentRightStruct(customModuleNode->FirstChild(), errorsInfo, xmlFileName, true);
                        customModuleAnalyzed.push_back( customModuleNode->Value() );
                    }
                    else if ( std::string(customModuleNode->Value()) == "methods" ) {
                        result &= hasFuncsXMLDocumentRightStruct(customModuleNode->FirstChild(), errorsInfo, xmlFileName, true);
                        customModuleAnalyzed.push_back( customModuleNode->Value() );
                    }
                    else if ( std::string(customModuleNode->Value()) == "parents" ) {
                        for (tinyxml2::XMLNode* parentNode = customModuleNode->FirstChild(); parentNode != nullptr; parentNode = parentNode->NextSibling()) {
                            result &= hasXMLNodeGivenAttribs(parentNode, {"name"}, {}, errorsInfo, xmlFileName);
                        }

                        customModuleAnalyzed.push_back( customModuleNode->Value() );
                    }
                    else {
                        errorsInfo.insert( ErrorInfo( ERR_FILE_XML_001, { { xmlFileName, customModuleNode->GetLineNum() }, { customModuleNode->Value() } } ) );
                    }
                }
                else {
                    errorsInfo.insert( ErrorInfo( ERR_FILE_XML_005, { { xmlFileName, customModuleNode->GetLineNum() }, { customModuleNode->Value() } } ) );
                }

                customModuleNode = customModuleNode->NextSibling();
            }
        }
        else {
            errorsInfo.insert( ErrorInfo( ERR_FILE_XML_002, { { xmlFileName, customNode->GetLineNum() }, { customNode->Value() } } ) );
            result &= false;
        }

        customNode = customNode->NextSibling();
    }

    return result;
}

bool findParentsCyclesInCustomData(const std::vector<CustomDataInfo*>& customDataInfo, std::set<ErrorInfo>& errorsInfo) {
    std::vector< std::vector<CustomDataInfo*> > foundParentsCycles;                                   // Найденные родительские циклы
    std::vector<CustomDataInfo*> markedCustoms;                                                       // Набор помеченных вершин
    std::vector<CustomDataInfo*> unmarkedCustoms(customDataInfo.begin(), customDataInfo.end());       // Набор непомеченных вершин

    std::string xmlFileName = enumToString(XMLFILE_CUSTOMINFO);

    while (!unmarkedCustoms.empty()) { // Пока есть непомеченные вершины
        // Выбрать первую непоченную вершину, пометив её и добавив её в набор текущих рассматриваемых путей
        markedCustoms.push_back( unmarkedCustoms.back() );

        std::vector< std::vector<CustomDataInfo*> > currCustomPaths;
        currCustomPaths.push_back( { unmarkedCustoms.back() } );
        unmarkedCustoms.pop_back();

        // Пройти по родителям данной вершины в поиске циклов
        while (!currCustomPaths.empty()) { // Пока существуют рассматриваемые пути
            std::vector< std::vector<CustomDataInfo*> > bufferCustomPaths;

            for (const auto& customPath : currCustomPaths) { // Для каждого пути
                std::vector<CustomDataInfo*> currParents = customPath.back()->parents; // Получить родителей последней вершины текущего пути

                for (const auto& currParent : currParents) { // Для каждого родителя последней вершины текущего пути
                    auto unmarkedIter = std::find_if( unmarkedCustoms.begin(), unmarkedCustoms.end(), [&](const auto& unmarkedCustom){ return ( currParent->id == unmarkedCustom->id ); } );
                    auto inCurrPathIter = std::find_if( customPath.begin(), customPath.end(), [&](const auto& customPathElem){ return ( currParent->id == customPathElem->id ); } );

                    if (unmarkedIter != unmarkedCustoms.end()) { // Если вершина-родитель не была помечена
                        // Добавить данную вершину в текущий путь вершин
                        std::vector<CustomDataInfo*> bufferCustomPath( customPath.begin(), customPath.end() );
                        bufferCustomPath.push_back(currParent);
                        bufferCustomPaths.push_back(bufferCustomPath);

                        markedCustoms.push_back(*unmarkedIter);
                        unmarkedCustoms.erase(unmarkedIter);
                    }
                    else {
                        if (inCurrPathIter != customPath.end()) { // Если вершина содержится в данному пути
                            // Записать данный путь в набор найденных циклов
                            std::vector<CustomDataInfo*> foundParentsCycle( inCurrPathIter, customPath.end() );
                            foundParentsCycle.push_back(currParent);
                            foundParentsCycles.push_back(foundParentsCycle);
                        }
                    }
                }
            }

            currCustomPaths = bufferCustomPaths; // Обновить текущие рассматриваемые пути
        }
    }

    for (const auto parentsCycle : foundParentsCycles) {
        std::string parentsCycleStr = parentsCycle.front()->id;

        for (auto iter = parentsCycle.begin() + 1; iter != parentsCycle.end(); iter++) {
            parentsCycleStr += "<-" + (*iter)->id;
        }

        errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_006, {  { xmlFileName }, { parentsCycle.front()->namespaceStr, parentsCycleStr } } ) );
    }

    return ( foundParentsCycles.empty() );
}

bool hasEnumsXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName) {
    bool result = true;                                                         // Результат проверки на правильность структуры
    tinyxml2::XMLNode* enumNode = (tinyxml2::XMLNode*)xmlNode;                  // Начальный узел XML дерева с описанием перечислимого типа данных

    // Проверить описания перечислимых типов данных
    while (enumNode != nullptr) { // Пока не просмотрели все узлы XML дерева с описанием перечислимых типов данных
        if ( std::string(enumNode->Value()) == "enum" ) { // Если текущий узел является описанием перечислимого типа данных
            // Проверить наличие единственного аттрибута узла - имени перечислимого типа данных
            result &= hasXMLNodeGivenAttribs(enumNode, {"name"}, {}, errorsInfo, xmlFileName);

            tinyxml2::XMLNode* enumerNode = enumNode->FirstChild(); // Описание очередного перечислителя текущего перечислимого типа данных

            while (enumerNode != nullptr) { // Пока не просмотрели все перечислители текущего перечислимого типа данных
                if ( std::string(enumerNode->Value()) == "enumerator" ) { // Если текущий узел является описанием перечислителя текущего перечислимого типа данных
                    result &= hasXMLNodeGivenAttribs(enumerNode, {"name"}, {}, errorsInfo, xmlFileName); // Проверить наличие необходимых аттрибутов у описания текущего узла перечислимого типа данных

                    if (enumerNode->FirstChild() != nullptr) { // Считать, что возникла ошибка, если у текущего узла перечислителя есть дочерние узлы
                        errorsInfo.insert( ErrorInfo( ERR_FILE_XML_002, { { xmlFileName, enumerNode->GetLineNum() }, { enumNode->Value(), enumerNode->Value() } } ) );
                        result &= false;
                    }
                }
                else { // Иначе считать, что возникла ошибка, если был обнаружен неизвестный узел среди узлов перечислителей текущего перечислимого типа данных
                    errorsInfo.insert( ErrorInfo( ERR_FILE_XML_002, { { xmlFileName, enumerNode->GetLineNum() }, { enumNode->Value(), enumerNode->Value() } } ) );
                    result = false;
                }

                enumerNode = enumerNode->NextSibling(); // Перейти к следующему перечислителю текущего перечислимого типа данных
            }
        }
        else { // Иначе считать, что возникла ошибка, если был обнаружен неизвестный узел среди узлов перечислимых типов данных
            errorsInfo.insert( ErrorInfo( ERR_FILE_XML_002, { { xmlFileName, enumNode->GetLineNum() }, { enumNode->Value() } } ) );
            result = false;
        }

        enumNode = enumNode->NextSibling(); // Перейти к следующему узлу перечислимого типа данных
    }

    return result;
}

const std::string outputReasonOfWrongNode(const ExpressionNode* wrongNode, const std::string& exprStr) {
    std::string result = "";

    result += "--------------------------------------\n";
    result += "USER\'S MISTAKE: \n";
    result += "--------------------------------------\n";

    result += markStringInPos(exprStr, wrongNode->getPositionInExpression(), '^') + "\n\n";

    result += "User defined data type: " + wrongNode->getUserDefinedDataType()->toString() + "\n";

    if ( wrongNode->getNodeType() == NODE_VALUE ) {
        result += "Real data type of value: " + wrongNode->getRealDataType()->toString() + "\n";
    }
    else if ( wrongNode->getNodeType() == NODE_VAR ) {
        result += "Real data type of var: " + wrongNode->getRealDataType()->toString() + "\n";
    }
    else if ( wrongNode->getNodeType() == NODE_OPER ) {
        result += "Real data type of operation : " + wrongNode->getRealDataType()->toString() + "\n";
        result += "Because operation has " + std::to_string( ((OperExprNode*)wrongNode)->getOperands().size() ) + " operands with data types:\n";

        std::vector<ExpressionNode*>::const_iterator operandIter = ((OperExprNode*)wrongNode)->getOperands().begin();
        for (;operandIter != ((OperExprNode*)wrongNode)->getOperands().end(); operandIter++ ) {
            result += " - "+ std::to_string( operandIter + 1 - ((OperExprNode*)wrongNode)->getOperands().begin() ) + ": " + (*operandIter)->getRealDataType()->toString() + "\n";
        }
    }

    return result;
}
