#include "fileHandlerModule.h"

#include <iostream>
#include <fstream>
#include <regex>

#include "analyzerModule.h"
#include "additionalFunctions.h"
#include "allDictionaries.h"

void readFileContent(const std::string& filePath, std::string& fileContent, std::set<ErrorInfo>& errorsInfo) {
    std::ifstream file(filePath); // Попробовать открыть файл для чтения

    if (file.is_open()) { // Если файл доступен
        fileContent.clear(); // Очистить место для загрузки содержимого файла

        std::string temp = ""; // Содержимое строки файла
        while ( std::getline(file, temp) ) { // Пока не считали все строки файла
            fileContent += temp + "\n"; // Считать очередную строку содержимого файла
        }
    }
    else { // Иначе считать, что возникла ошибка при чтении файла
        errorsInfo.insert( ErrorInfo( ERR_FILE_000, { {filePath} } ) );
    }
}

bool writeToFile(const std::string& filePath, const std::string& fileContent, std::set<ErrorInfo>& errorsInfo, bool overwrite) {
    bool isOpen = true; // Признак успешности открытия файла

    std::ofstream file(filePath); // Попробовать открыть файл для записи

    if (file.is_open()) { // Если файл доступен
        if (overwrite) { // Очистить файл, если идёт перезапись файла
            file.clear();
        }

        file << fileContent; // Провести запись в файл заданного содержимого

        file.close(); // Закрыть файл
    }
    else { // Иначе считать, что возникла ошибка при записи в файл
        errorsInfo.insert( ErrorInfo( ERR_FILE_001, { {filePath} } ) );
        isOpen = false;
    }

    return isOpen;
}

void readXMLTreeFromFile(const std::string& xmlFilePath, tinyxml2::XMLDocument& xmlDoc, std::set<ErrorInfo>& errorsInfo) {
    std::set<ErrorInfo> currErrorsInfo;         // Набор ошибок чтения XML дерева из файла
    std::string xmlFileContent;                 // Содержимое XML файла

    readFileContent(xmlFilePath, xmlFileContent, currErrorsInfo); // Чтение содержимого XML файла

    if (currErrorsInfo.empty() && !xmlFileContent.empty()) { // Если не было ошибок при чтении XML файла и XML файл не пустой
        xmlDoc.Parse(xmlFileContent.c_str()); // Получение XML дерева из содержимого XML файла

        if ( xmlDoc.Error() ) { // Считать, что возникла ошибка, если были ошибки при получении XML дерева
            currErrorsInfo.insert( ErrorInfo( ERR_FILE_XML_000, { { xmlFilePath }, { xmlDoc.ErrorStr() } } ) );
        }
    }

    errorsInfo.insert( currErrorsInfo.begin(), currErrorsInfo.end() ); // Добавить полученные ошибки в общий набор ошибок работы программы
}

const std::vector<VariableInfo*> readVarsInfoFromXML(const tinyxml2::XMLNode* xmlNode, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo, const std::string& fieldNamespace, const std::string& customName ) {
    std::vector<VariableInfo*> varsInfo;  // Результирующий набор описаний переменных
    bool areCorrectVars = true;           // Признак корректности всех описаний переменных

    bool areFields = (customName != "");

    std::string xmlFileName = ( areFields ? enumToString( XMLFILE_CUSTOMINFO ) : enumToString( XMLFILE_VARSINFO ) ); // Имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)

    if ( hasVarsXMLDocumentRightStruct(xmlNode, errorsInfo, xmlFileName, areFields) ) { // Если XML дерево содержит правильную структуру описания переменных
        std::string varNodeType = ( areFields ? "field" : "variable" ); // Тип узла с описанием переменной (переменная или поле)
        tinyxml2::XMLElement* varNode = (tinyxml2::XMLElement*)xmlNode->ToElement(); // Получить описание первой переменной

        while (varNode != nullptr) { // Пока не просмотрели все переменные
            bool isCorrectVar = true;                                             // Признак корректности текущего описания переменной

            std::string varName( varNode->Attribute("name") );                    // Имя переменной
            std::string varDTypeStr( varNode->Attribute("dtype") );               // Тип данных переменной в строковом представлении
            DataType* varDType = nullptr;                                         // Тип данных переменной

            bool isStaticField = ( varNode->Attribute("static") != nullptr );     // Признак статичности поля пользовательского типа данных

            if (varDTypeStr[0] != '&' && varDTypeStr[0] != '[') {
                varDTypeStr.insert(varDTypeStr.begin(), '&');
            }

            // Проверить корректность имени переменной или поля пользовательского типа данных
            if ( !std::regex_match(varName, isCorrectID) ) { // Если имя текущей переменной или поля некорректно
                // Считать, что возникла ошибка в некорректности имени переменной или поля пользовательского типа данных
                ErrorCode incorrectIDError = ( areFields ? ERR_CUSTOMINFO_FIELD_ONE_000 : ERR_VARINFO_ONE_000 ); // Выбор вида ошибки некорректности имени взависимости от рассмотрения переменных или полей

                if (areFields) {
                    errorsInfo.insert( ErrorInfo( incorrectIDError, { { xmlFileName, varNode->GetLineNum() }, { customName, varName } } ) );
                }
                else {
                    errorsInfo.insert( ErrorInfo( incorrectIDError, { { xmlFileName, varNode->GetLineNum() }, { varName } } ) );
                }

                isCorrectVar = false;
            }

            if ( isCPPkeyword(varName) ) { // Если имя текущей переменной или поля является зарезервированным ключевым словом
                // Считать, что возникла ошибка в некорректности имени переменной или поля пользовательского типа данных
                ErrorCode keywordIDError = ( areFields ? ERR_CUSTOMINFO_FIELD_ONE_003 : ERR_VARINFO_ONE_002 ); // Выбор вида ошибки некорректности имени взависимости от рассмотрения переменных или полей

                if (areFields) {
                    errorsInfo.insert( ErrorInfo( keywordIDError, { { xmlFileName, varNode->GetLineNum() }, { customName, varName } } ) );
                }
                else {
                    errorsInfo.insert( ErrorInfo( keywordIDError, { { xmlFileName, varNode->GetLineNum() }, { varName } } ) );
                }

                isCorrectVar = false;
            }

            // Проверить корректность типа данных переменной / поля
            if (!areFields) { // Если считываются описания переменных
                std::set<ErrorInfo> dtypeErrorsInfo; // Набор ошибок типа данных переменной
                varDType = DataType::stringToDataType( varDTypeStr, exprNeedInfo, dtypeErrorsInfo ); // Отконвертировать тип данных переменной в строковом представлении в тип данных

                if (!dtypeErrorsInfo.empty()) { // Считать, что возникла ошибка в некорректности типа данных, если возникли ошибки при конвертации типа данных переменной
                    isCorrectVar = false;

                    // Выделить дополнительную информацию об ошибках конвертации типа данных текущей переменной
                    ExplainErrorInfo dtypeAddErrors; // Набор дополнительная информация об ошибках типа данных переменной

                    if (areFields) {
                        dtypeAddErrors = { { xmlFileName, varNode->GetLineNum() }, { customName, varName, varDTypeStr }, {} };
                    }
                    else {
                        dtypeAddErrors = { { xmlFileName, varNode->GetLineNum() }, { varName, varDTypeStr }, {} };
                    }

                    for (const auto& dtypeError : dtypeErrorsInfo) { // Для каждой найденной ошибки типа данных переменной
                        dtypeAddErrors.at(2).push_back( dtypeError.getErrorCode() ); // Добавить код ошибки типа данных переменной в набор дополнительной информации об ошибке
                    }

                    errorsInfo.insert( ErrorInfo( ERR_VARINFO_ONE_001, dtypeAddErrors ) ); // Добавить ошибку конвертации типа данных текущей переменной в общий набор ошибок работы программы
                }
            }

            if (isCorrectVar) { // Добавить описание текущей переменной к результирующему набору описаний переменных, если оно корректно
                varsInfo.push_back( new VariableInfo{ true, varName, varDType, varDTypeStr, isStaticField, isStaticField, fieldNamespace } );
            }

            areCorrectVars &= isCorrectVar; // Переопределить корректность всех переменных / полей на основании корректности текущей переменной / поля
            varNode = varNode->NextSiblingElement(); // Перейти к следующему описанию переменной / поля
        }
    }

    if (!areCorrectVars) { // Если хотя бы одно описание переменной / поля некорректно
        // Очистить память, выделенную под переменные / поля
        for (const auto& varInfo : varsInfo) {
            if (!areFields) {
                delete varInfo->dataType;
            }
            delete varInfo;
        }
        varsInfo.clear(); // Удалить описания переменных / полей из результирующего набора переменных / полей
    }

    return varsInfo;
}

const std::vector<FunctionInfo*> readFuncsInfoFromXML(const tinyxml2::XMLNode* xmlNode, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo, const std::string& namespaceStr, const std::string& customName) {
    std::vector<FunctionInfo*> funcsInfo;   // Результирующий набор описаний функций
    bool areCorrectFuncs = true;            // Признак корректности всех функций

    bool areMethods = (customName != "");

    std::string xmlFileName = ( areMethods ? enumToString( XMLFILE_CUSTOMINFO ) : enumToString( XMLFILE_FUNCSINFO ) ); // Имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)

    if ( hasFuncsXMLDocumentRightStruct(xmlNode, errorsInfo, xmlFileName, areMethods) ) { // Если XML дерево содержит правильную структуру описания функций
        tinyxml2::XMLElement* funcNode = (tinyxml2::XMLElement*)xmlNode->ToElement(); // Получить описание первой функции / метода

        while (funcNode != nullptr) { // Пока не просмотрели все функции / метода
            bool isCorrectFunc = true;                                            // Признак корректности текущего описания функции / метода
            std::string funcName(funcNode->Attribute("name"));                    // Имя функции / метода

            DataType* funcReturn = nullptr;                                       // Тип данных возвращаемого значения функции / метода
            std::string funcReturnStr = funcNode->Attribute("return");            // Тип данных возвращаемого значения функции / метода в строковом представлении

            std::vector<VariableInfo*> formalParams;                              // Набор формальных параметров функции / метода
            std::vector< std::pair<std::string, bool> > formalParamsStr;          // Набор формальных параметров функции / метода в виде строк с типами данных и признаков наличия значения по умолчанию

            bool isStaticMethod = ( funcNode->Attribute("static") != nullptr );   // Признак статичности метода пользовательского типа данных

            // Проверить корректность имени функции / метода
            if ( !std::regex_match(funcName, isCorrectID) ) { // Запомнить ошибку некорректности имени текущей функции / метода, если оно некорректно
                ErrorCode incorrectIDError = ( areMethods ? ERR_CUSTOMINFO_METHOD_ONE_000 : ERR_FUNCINFO_ONE_000 ); // Выбор вида ошибки некорректности имени взависимости от рассмотрения функции или методов

                if (areMethods) {
                    errorsInfo.insert( ErrorInfo( incorrectIDError, { { xmlFileName, funcNode->GetLineNum() }, { customName, funcName } } ) );
                }
                else {
                    errorsInfo.insert( ErrorInfo( incorrectIDError, { { xmlFileName, funcNode->GetLineNum() }, { funcName } } ) );
                }
                isCorrectFunc = false;
            }

            if ( isCPPkeyword(funcName) ) { // Запомнить ошибку некорректности имени текущей функции / метода, если оно некорректно
                ErrorCode keywordIDError = ( areMethods ? ERR_CUSTOMINFO_METHOD_ONE_004 : ERR_FUNCINFO_ONE_004 ); // Выбор вида ошибки некорректности имени взависимости от рассмотрения функции или методов

                if (areMethods) {
                    errorsInfo.insert( ErrorInfo( keywordIDError, { { xmlFileName, funcNode->GetLineNum() }, { customName, funcName } } ) );
                }
                else {
                    errorsInfo.insert( ErrorInfo( keywordIDError, { { xmlFileName, funcNode->GetLineNum() }, { funcName } } ) );
                }
                isCorrectFunc = false;
            }

            // Проверить корректность типа данных возвращаемого значения функции / метода
            if (!areMethods) { // Если считываются описания функций
                ErrorCode returnTypeError = ( areMethods ? ERR_CUSTOMINFO_METHOD_ONE_001 : ERR_FUNCINFO_ONE_001 );
                std::set<ErrorInfo> returnErrorsInfo; // Набор ошибок типа данных возвращаемого значения функции
                funcReturn = DataType::stringToDataType( funcReturnStr, exprNeedInfo, returnErrorsInfo ); // Отконвертировать тип данных возвращаемого значения функции в строковом представлении в тип данных

                if (!returnErrorsInfo.empty()) { // Считать, что возникла ошибка в некорректности типа данных, если возникли ошибки при конвертации типа данных возвращаемого значения функции
                    isCorrectFunc = false;

                    // Выделить дополнительную информацию об ошибках конвертации типа данных возвращаемого значения текущей функции
                    ExplainErrorInfo returnAddErrors; // Набор дополнительная информация об ошибке типа данных возвращаемого значения функции

                    if (areMethods) {
                        returnAddErrors = { { xmlFileName, funcNode->GetLineNum() }, { customName, funcName, funcReturnStr }, {} };
                    }
                    else {
                        returnAddErrors = { { xmlFileName, funcNode->GetLineNum() }, { funcName, funcReturnStr }, {} };
                    }

                    for (const auto& returnError : returnErrorsInfo) { // Для каждой найденной ошибки типа данных переменной
                        returnAddErrors.at(2).push_back(returnError.getErrorCode()); // Добавить код ошибки типа данных возвращаемого значения функции в набор дополнительной информации об ошибке
                    }

                    errorsInfo.insert( ErrorInfo( returnTypeError, returnAddErrors ) ); // Добавить ошибку конвертации типа данных возвращаемого значения текущей функции в общий набор ошибок работы программы
                }
            }

            // Проверить корректность типов данных формальных параметров
            tinyxml2::XMLElement* formalParamNode = funcNode->FirstChildElement("parameter"); // Получить описание формального параметра текущего узла функции / метода

            bool isPredefineParamOrderError = false;
            while (formalParamNode != nullptr) { // Пока не просмотрели все формальные параметры текущей функции / метода
                bool isPredefined = ( formalParamNode->Attribute("predefined") != nullptr ); // Признак наличия значения по умолчанию

                formalParamsStr.push_back( { formalParamNode->Attribute("dtype"), formalParamNode->Attribute("predefined") != nullptr } ); // Получить наименование типа данных формального параметра и признак наличия значения по умолчанию

                if (formalParamsStr.size() > 1) {
                    bool isCurrPredefined = ( (formalParamsStr.end()-1)->second );
                    bool isPrevPredefined = ( (formalParamsStr.end()-2)->second );

                    if (!isCurrPredefined && isPrevPredefined) {
                        isPredefineParamOrderError = true;

                        ErrorCode incorrectFormalTypeError = ( areMethods ? ERR_CUSTOMINFO_METHOD_ONE_003 : ERR_FUNCINFO_ONE_003 ); // Выбор вида ошибки некорректности типа данных формального параметра взависимости от рассмотрения функции или методов

                        std::string prevParamName = (formalParamsStr.end()-2)->first;
                        int prevParamPos = std::distance(formalParamsStr.begin(), (formalParamsStr.end()-1));

                        std::string currParamName = (formalParamsStr.end()-1)->first;
                        int currParamPos = std::distance(formalParamsStr.begin(), (formalParamsStr.end()));

                        if (areMethods) {
                            errorsInfo.insert( ErrorInfo( incorrectFormalTypeError, { { xmlFileName, funcNode->GetLineNum() }, { customName, funcName }, { prevParamName, prevParamPos, currParamName, currParamPos } } ) );
                        }
                        else {
                            errorsInfo.insert( ErrorInfo( incorrectFormalTypeError, { { xmlFileName, funcNode->GetLineNum() }, { funcName }, { prevParamName, prevParamPos, currParamName, currParamPos } } ) );
                        }
                    }
                }

                if (!isPredefineParamOrderError) {
                    DataType* funcFormalType = nullptr; // Отконвертировать тип данных возвращаемого значения функции в строковом представлении в тип данных)

                    if (!areMethods) {
                        std::set<ErrorInfo> formalErrorsInfo; // Набор ошибок типа данных возвращаемого значения функции
                        funcFormalType = DataType::stringToDataType( formalParamsStr.back().first, exprNeedInfo, formalErrorsInfo, true );

                        if (!formalErrorsInfo.empty()) { // Считать, что возникла ошибка в некорректности типа данных, если возникли ошибки при конвертации типа данных возвращаемого значения функции
                            isCorrectFunc = false;

                            delete funcFormalType;

                            // Выделить дополнительную информацию об ошибках конвертации типа данных возвращаемого значения текущей функции
                            ExplainErrorInfo formalAddErrors; // Набор дополнительная информация об ошибке типа данных возвращаемого значения функции

                            formalAddErrors = { { xmlFileName, funcNode->GetLineNum() }, { funcName, formalParamsStr.back().first, std::distance(formalParamsStr.begin(), formalParamsStr.end()) }, {} };

                            for (const auto& formalError : formalErrorsInfo) { // Для каждой найденной ошибки типа данных переменной
                                formalAddErrors.at(2).push_back( formalError.getErrorCode() ); // Добавить код ошибки типа данных возвращаемого значения функции в набор дополнительной информации об ошибке
                            }

                            errorsInfo.insert( ErrorInfo( ERR_FUNCINFO_ONE_002, formalAddErrors ) ); // Добавить ошибку конвертации типа данных возвращаемого значения текущей функции в общий набор ошибок работы программы
                        }
                    }

                    if (isCorrectFunc) {
                        formalParams.push_back( new VariableInfo{ true, "", funcFormalType, formalParamsStr.back().first, false, formalParamsStr.back().second, "" } );
                    }
                }

                formalParamNode = formalParamNode->NextSiblingElement();
            }
            isCorrectFunc &= !isPredefineParamOrderError;

            if (isCorrectFunc) { // Добавить описание текущего перечислимого типа данных к результирующему набору описаний перечислимых типов данных, если оно корректно
                funcsInfo.push_back( new FunctionInfo{ true, funcName, funcReturn, funcReturnStr, formalParams, formalParamsStr, isStaticMethod, namespaceStr } );
            }

            areCorrectFuncs &= isCorrectFunc; // Переопределить корректность всех функций / методов на основании корректности текущей функции / метода
            funcNode = funcNode->NextSiblingElement(); // Перейти к следующему описанию функции
        }
    }

    if (!areCorrectFuncs) { // Если хотя бы одно описание функции / метода некорректно
        // Очистить память, выделенную под функции / методы
        for (const auto& funcInfo : funcsInfo) {
            if (!areMethods) {
                delete funcInfo->returnType;

                for (const auto& formalParam : funcInfo->formalParameters) {
                    delete formalParam;
                }
            }
            delete funcInfo;
        }
        funcsInfo.clear(); // Удалить описания функций / методов из результирующего набора функций / методов
    }

    return funcsInfo;
}

const std::vector<CustomDataInfo*> readCustomInfoFromXML(const tinyxml2::XMLNode* xmlNode, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo) {
    std::vector<CustomDataInfo*> customDataInfo;                  // Результирующий набор описаний пользовательских типов данных
    std::vector<int> customDataXmlPos;          // Набор позиций описаний пользовательских типов данных, приведенных в XML файле
    bool areCorrectCustomData = true;                             // Признак корректности всех пользовательских типов данных

    std::string xmlFileName = enumToString( XMLFILE_CUSTOMINFO );  // Имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)

    // Считать все пользовательские типы данных
    if ( hasCustomDataXMLDocumentRightStruct(xmlNode, errorsInfo, xmlFileName) ) {
        tinyxml2::XMLElement* currCustomNode = (tinyxml2::XMLElement*)xmlNode->ToElement();

        while (currCustomNode != nullptr) {
            bool isCorrectCustomData = true;

            std::string customDataName = currCustomNode->Attribute("name");
            MainDataType customDataType;
            std::string customDataTypeStr = currCustomNode->Attribute("type");
            std::string customDataNamespace = currCustomNode->Attribute("namespaceStr");
            bool isInnerObject = ( customDataNamespace != "" );

            std::vector<VariableInfo*> customDataFields;
            std::vector<FunctionInfo*> customDataMethods;
            std::vector<std::string> customParents;

            if ( !std::regex_match(customDataName, isCorrectID) ) {
                errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_ONE_000, { { xmlFileName, currCustomNode->GetLineNum() }, { customDataName } } ) );
                isCorrectCustomData = false;
            }

            if ( isCPPkeyword(customDataName) ) {
                errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_ONE_003, { { xmlFileName, currCustomNode->GetLineNum() }, { customDataName } } ) );
                isCorrectCustomData = false;
            }

            if ( customDataTypeStr != "class" && customDataTypeStr != "struct" && customDataTypeStr != "union" ) {
                errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_ONE_001, { { xmlFileName, currCustomNode->GetLineNum() }, { customDataName, customDataTypeStr } } ) );
                isCorrectCustomData = false;
            }
            else {
                customDataType = findMapKeyByValue(mainDataTypeDict, customDataTypeStr)->first;
            }

            if ( !std::regex_match(customDataNamespace, isCorrectNamespaceStr) ) {
                errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_ONE_002, { { xmlFileName, currCustomNode->GetLineNum() }, { customDataName, customDataNamespace } } ) );
                isCorrectCustomData = false;
            }

            tinyxml2::XMLNode* customModuleNode = currCustomNode->FirstChild();
            while (customModuleNode != nullptr) {
                std::set<ErrorInfo> moduleErrorsInfo;

                if ( std::string(customModuleNode->Value()) == "fields" ) {
                    if (!customModuleNode->NoChildren()) {
                        customDataFields = readVarsInfoFromXML(customModuleNode->FirstChild(), ExpressionNeededInfo(), moduleErrorsInfo, customDataNamespace + "#" + customDataName, customDataName);
                    }
                }
                else if ( std::string(customModuleNode->Value()) == "methods" ) {
                    if (!customModuleNode->NoChildren()) {
                        customDataMethods = readFuncsInfoFromXML(customModuleNode->FirstChild(), ExpressionNeededInfo(), moduleErrorsInfo, customDataNamespace + "#" + customDataName, customDataName);
                    }
                }
                else if ( std::string(customModuleNode->Value()) == "parents" ) {
                    for ( auto parentNode = customModuleNode->FirstChildElement(); parentNode != nullptr; parentNode = parentNode->NextSiblingElement() ) {
                        std::string parentName = parentNode->Attribute("name");

                        if ( !std::regex_match(parentName, isCorrectID) ) {
                            errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_000, { { xmlFileName, parentNode->GetLineNum() }, { customDataName, parentName } } ) );
                            isCorrectCustomData = false;
                        }
                        else if ( isCPPkeyword(parentName) ) {
                            errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_007, { { xmlFileName, parentNode->GetLineNum() }, { customDataName, parentName } } ) );
                            isCorrectCustomData = false;
                        }
                        else {
                            customParents.push_back( parentName );
                        }
                    }
                }

                if (!moduleErrorsInfo.empty()) {
                    isCorrectCustomData = false;
                    errorsInfo.insert( moduleErrorsInfo.begin(), moduleErrorsInfo.end() );
                }

                customModuleNode = customModuleNode->NextSibling();
            }

            if (isCorrectCustomData) {
                customDataInfo.push_back( new CustomDataInfo{ true, customDataName, customDataType, customDataFields, customDataMethods, {}, isInnerObject, {}, customParents, customDataNamespace } );
                customDataXmlPos.push_back( currCustomNode->GetLineNum() );
            }

            areCorrectCustomData &= isCorrectCustomData;
            currCustomNode = currCustomNode->NextSiblingElement();
        }
    }
    else {
        areCorrectCustomData &= false;
    }

    // Определить родителей и внутренние объекты пользовательских типов данных
    if (areCorrectCustomData) {
        areCorrectCustomData &= linkCustomDataInfo(customDataInfo, customDataXmlPos, xmlFileName, errorsInfo);
    }

    // Определить типы данных полей, возвращаемых значений и формальных параметров методов
    if (areCorrectCustomData) {
        ExpressionNeededInfo exprNeedInfoCopy = exprNeedInfo;
        exprNeedInfoCopy.setCustomDataInfo( customDataInfo );

        tinyxml2::XMLElement* customNode = (tinyxml2::XMLElement*)xmlNode->ToElement();
        for (const auto& customData : customDataInfo) {
            tinyxml2::XMLElement* fieldNode;

            if (customNode->FirstChildElement("fields") != nullptr) {
                fieldNode = (tinyxml2::XMLElement*)customNode->FirstChildElement("fields")->FirstChildElement();
            }

            for (const auto& customField : customData->fields) {
                if (customField->dataTypeStr.substr(1, customField->dataTypeStr.length()-1) != customData->id) {
                    std::set<ErrorInfo> dtypeErrorsInfo; // Набор ошибок типа данных переменной

                    customField->dataType = DataType::stringToDataType( customField->dataTypeStr, exprNeedInfoCopy, dtypeErrorsInfo ); // Отконвертировать тип данных переменной в строковом представлении в тип данных

                    if (!dtypeErrorsInfo.empty()) { // Считать, что возникла ошибка в некорректности типа данных, если возникли ошибки при конвертации типа данных переменной
                        areCorrectCustomData &= false;

                        // Выделить дополнительную информацию об ошибках конвертации типа данных текущей переменной
                        ExplainErrorInfo dtypeAddErrors = { { xmlFileName, fieldNode->GetLineNum() }, { customNode->Attribute("name"), customField->id, customField->dataTypeStr }, {} }; // Набор дополнительная информация об ошибках типа данных переменной
                        for (const auto& dtypeError : dtypeErrorsInfo) { // Для каждой найденной ошибки типа данных переменной
                            dtypeAddErrors.at(2).push_back( dtypeError.getErrorCode() ); // Добавить код ошибки типа данных переменной в набор дополнительной информации об ошибке
                        }

                        errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_FIELD_ONE_001, dtypeAddErrors ) ); // Добавить ошибку конвертации типа данных текущей переменной в общий набор ошибок работы программы
                    }
                }
                else {
                    areCorrectCustomData &= false;
                    errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_FIELD_ONE_002, { { xmlFileName, fieldNode->GetLineNum() }, { customNode->Attribute("name"), customField->id } } ) );
                }

                fieldNode = fieldNode->NextSiblingElement();
            }

            tinyxml2::XMLElement* methodNode;

            if (customNode->FirstChildElement("methods") != nullptr) {
                methodNode = (tinyxml2::XMLElement*)customNode->FirstChildElement("methods")->FirstChildElement();
            }

            for (const auto& customMethod : customData->methods) {
                std::set<ErrorInfo> returnTypeErrorsInfo; // Набор ошибок типа данных переменной
                customMethod->returnType = DataType::stringToDataType( customMethod->returnTypeStr, exprNeedInfoCopy, returnTypeErrorsInfo ); // Отконвертировать тип данных переменной в строковом представлении в тип данных

                if (!returnTypeErrorsInfo.empty()) { // Считать, что возникла ошибка в некорректности типа данных, если возникли ошибки при конвертации типа данных переменной
                    areCorrectCustomData &= false;

                    // Выделить дополнительную информацию об ошибках конвертации типа данных текущей переменной
                    ExplainErrorInfo dtypeAddErrors = { { xmlFileName, methodNode->GetLineNum() }, { customNode->Attribute("name"), customMethod->id, customMethod->returnTypeStr }, {} }; // Набор дополнительная информация об ошибках типа данных переменной
                    for (const auto& returnError : returnTypeErrorsInfo) { // Для каждой найденной ошибки типа данных переменной
                        dtypeAddErrors.at(2).push_back( returnError.getErrorCode() ); // Добавить код ошибки типа данных переменной в набор дополнительной информации об ошибке
                    }

                    errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_METHOD_ONE_001, dtypeAddErrors ) ); // Добавить ошибку конвертации типа данных текущей переменной в общий набор ошибок работы программы
                }

                for ( auto formalIter=customMethod->formalParameters.begin(); formalIter != customMethod->formalParameters.end(); formalIter++ ) {
                    std::set<ErrorInfo> formalDTypeErrorsInfo; // Набор ошибок типа данных переменной
                    (*formalIter)->dataType = DataType::stringToDataType( (*formalIter)->dataTypeStr, exprNeedInfoCopy, formalDTypeErrorsInfo, true ); // Отконвертировать тип данных переменной в строковом представлении в тип данных

                    if (!formalDTypeErrorsInfo.empty()) { // Считать, что возникла ошибка в некорректности типа данных, если возникли ошибки при конвертации типа данных переменной
                        areCorrectCustomData &= false;

                        // Выделить дополнительную информацию об ошибках конвертации типа данных текущей переменной
                        int currFormalIndex = std::distance( customMethod->formalParameters.begin(), formalIter );
                        ExplainErrorInfo dtypeAddErrors = { { xmlFileName, methodNode->GetLineNum() }, { customNode->Attribute("name"), customMethod->id, (*formalIter)->dataTypeStr,  currFormalIndex }, {} }; // Набор дополнительная информация об ошибках типа данных переменной
                        for (const auto& dtypeError : formalDTypeErrorsInfo) { // Для каждой найденной ошибки типа данных переменной
                            dtypeAddErrors.at(2).push_back( dtypeError.getErrorCode() ); // Добавить код ошибки типа данных переменной в набор дополнительной информации об ошибке
                        }

                        errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_METHOD_ONE_002, dtypeAddErrors ) ); // Добавить ошибку конвертации типа данных текущей переменной в общий набор ошибок работы программы
                    }
                }
                methodNode = methodNode->NextSiblingElement();
            }

            customNode = customNode->NextSiblingElement();
        }
    }

    if (!areCorrectCustomData) {
        for (auto& customData : customDataInfo) {
            if (customData != nullptr) {
                delete customData;
            }
        }

        customDataInfo.clear();
    }

    return customDataInfo;
}

bool linkCustomDataInfo(std::vector<CustomDataInfo*> customDataInfo, const std::vector<int>& customDataXmlPos, const std::string& xmlFileName, std::set<ErrorInfo>& errorsInfo) {
    bool result = true;

    // Выстроить пользовательские типы данных по отдельным группам на основе их наименования области видимости
    std::vector< std::pair<CustomDataInfo*, std::vector<CustomDataInfo*>> > customDataBlocksByNamespace;
    std::vector< std::vector<int> > customDataBlocksXmlPos;

    for (int i=0; i<customDataInfo.size(); i++) {
        auto foundIter = std::find_if( customDataBlocksByNamespace.begin(), customDataBlocksByNamespace.end(), [&](const auto& customPair){ return ( customDataInfo[i]->namespaceStr == customPair.first->namespaceStr ); } );

        if (foundIter == customDataBlocksByNamespace.end()) {
            customDataBlocksByNamespace.push_back( { customDataInfo[i], {customDataInfo[i]} } );
            customDataBlocksXmlPos.push_back( { customDataXmlPos[i] } );
        }
        else {
            foundIter->second.push_back( customDataInfo[i] );
            customDataBlocksXmlPos[ foundIter - customDataBlocksByNamespace.begin() ].push_back( customDataXmlPos[i] );
        }
    }

    // Определить внутренние объекты пользовательских типов данных
    result &= linkCustomDataInnerObjs(customDataBlocksByNamespace, customDataBlocksXmlPos, xmlFileName, errorsInfo);

    // Определить в каждом наборе родителей
    if (result) {
        for (int i=0; i<customDataBlocksByNamespace.size(); i++) {
            result &= linkCustomDataParents(customDataBlocksByNamespace[i].second, customDataBlocksXmlPos[i], xmlFileName, errorsInfo);
        }
    }

    return result;
}

bool linkCustomDataInnerObjs(std::vector< std::pair<CustomDataInfo*, std::vector<CustomDataInfo*>> > customDataBlocksByNamespace, const std::vector< std::vector<int> >& customDataXmlPos, const std::string& xmlFileName, std::set<ErrorInfo>& errorsInfo) {
    bool result = true;
    std::vector<CustomDataInfo*> allCustomData;
    std::vector< std::pair<int, int> > allCustomDataXmlPos;

    for (int i=0; i<customDataBlocksByNamespace.size(); i++) {
        allCustomData.insert( allCustomData.begin(), customDataBlocksByNamespace[i].second.begin(), customDataBlocksByNamespace[i].second.end() );
    }

    for (int i=0; i<customDataBlocksByNamespace.size(); i++) {
        if (customDataBlocksByNamespace[i].first->namespaceStr == "") {
            continue;
        }

        auto namespaceOfCustom = [&](const auto& customData){   std::string namespaceStr = customData->namespaceStr;
                                                                if (namespaceStr != "") {
                                                                    namespaceStr += "#";
                                                                }

                                                                return namespaceStr + customData->id; };

        auto foundCustom = std::find_if( allCustomData.begin(), allCustomData.end(), [&](const auto& customData){ return ( customDataBlocksByNamespace[i].first->namespaceStr == namespaceOfCustom(customData) ); } );

        if (foundCustom != allCustomData.end()) {
            (*foundCustom)->innerObjects = customDataBlocksByNamespace[i].second;
        }
        else {
            result = false;
            errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_ONE_004, { { xmlFileName, customDataXmlPos[i][0] }, { customDataBlocksByNamespace[i].first->id, customDataBlocksByNamespace[i].first->namespaceStr } } ) );
        }
    }

    return result;
}

bool linkCustomDataParents(std::vector<CustomDataInfo*> customDataInfo, const std::vector<int>& customDataXmlPos, const std::string& xmlFileName, std::set<ErrorInfo>& errorsInfo) {
    bool successful = true;

    // Проверка на наличие одинаковых родителей пользовательских типов данных и родителей у объединений
    for (int i=0; i<customDataInfo.size(); i++) { // Для каждого пользовательского типа данных
        if (customDataInfo[i]->type == DT_UNION && !customDataInfo[i]->parentsStr.empty() ) { // Если у объединения есть родители
            // Считать, что возникла ошибка наличия родителей у текущего объединения
            errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_003, { { xmlFileName, customDataXmlPos[i] }, { customDataInfo[i]->id } } ) );
            successful &= false;
        }
        else {
            auto parentsDuplicates = getAllElemsWithCountInVec<std::string, std::string>(customDataInfo[i]->parentsStr, [](const std::string& parentName){ return parentName; }); // Найти наименования и количество всех повторяющихся родителей текущего пользовательского типа данных

            for (const auto& parentDuplicate : parentsDuplicates) { // Для каждого дубликата родителя текущего пользовательского типа данных
                if (parentDuplicate.second > 1) { // Считать, что возникла ошибка дублирования родителя у текущего пользовательского типа данных, если родитель указан больше одного раза
                    errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_002, { { xmlFileName, customDataXmlPos[i] }, { customDataInfo[i]->id, parentDuplicate.first, parentDuplicate.second } } ) );
                    successful &= false;
                }
            }
        }
    }

    // Нахождение и присоединение родителей к пользовательским типам данных
    if (successful) { // Если ошибок не появилось после проверки
        for (int i=0; i<customDataInfo.size(); i++) { // Для каждого пользовательского типа данных
            for (const auto& parentName : customDataInfo[i]->parentsStr) { // Для каждого родителя текущего пользовательского типа данных
                auto foundParent = std::find_if( customDataInfo.begin(), customDataInfo.end(), [&](const auto& customData){ return ( customData->id == parentName ); } ); // Найти текущего родителя среди данных пользовательского типа данных

                if (foundParent != customDataInfo.end()) { // Если родитель был найден
                    if ( i == std::distance(customDataInfo.begin(), foundParent) ) { // Если родитель является текущим пользовательским типом данных
                        // Считать, что возникла ошибка наличия родителя пользовательского типа данных, который является своим же ребёнком
                        errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_005, { { xmlFileName, customDataXmlPos[i] }, { customDataInfo[i]->id } } ) );
                        successful &= false;
                    }
                    else if ((*foundParent)->type == DT_UNION) { // ИначеЕсли родитель является объединением
                        // Считать, что возникла ошибка наличия родителя-объединения у текущего пользовательского типа данных
                        errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_004, { { xmlFileName, customDataXmlPos[i] }, { customDataInfo[i]->id, parentName } } ) );
                        successful &= false;
                    }
                    else { // Иначе дабавить найденное описание родителя в набор родителей текущего пользовательского типа данных
                        customDataInfo[i]->parents.push_back(*foundParent);
                    }
                }
                else { // Иначе считать, что возникла ошибка, если родитель не был найден у текущего пользовательского типа данных
                    errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_PARENT_001, { { xmlFileName, customDataXmlPos[i] }, { customDataInfo[i]->id, parentName } } ) );
                    successful &= false;
                }
            }
        }
    }

    // Проверить на наличие циклов в указании родителей у пользовательских типов данных
    if (successful) {
        successful &= findParentsCyclesInCustomData(customDataInfo, errorsInfo);
    }

    return successful;
}

const std::vector<EnumInfo*> readEnumsInfoFromXML(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo) {
    std::vector<EnumInfo*> enumsInfo;                             // Результирующий набор перечислимых типов данных
    bool areCorrectEnums = true;                                  // Признак корректности всех перечислимых типов данных

    std::string xmlFileName = enumToString( XMLFILE_ENUMSINFO );  // Имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)

    // Считать перечислимые типы данных из содержимого XML файла
    if ( hasEnumsXMLDocumentRightStruct(xmlNode, errorsInfo, xmlFileName) ) { // Если XML дерево содержит правильную структуру описания перечислимых типов данных
        tinyxml2::XMLElement* enumNode = (tinyxml2::XMLElement*)xmlNode->ToElement(); // Получить описание первого перечислимого типа данных

        while (enumNode != nullptr) { // Пока не просмотрели все перечислимые типы данных
            bool isCorrectEnum = true;                              // Признак корректности текущего описания перечислимого типа данных
            std::string enumName(enumNode->Attribute("name"));      // Имя перечислимого типа данных
            std::vector<std::string> enumersNames;                  // Набор перечислителей

            // Проверить корректность имени текущего перечислимого типа данных
            if ( !std::regex_match(enumName, isCorrectID) ) { // Запомнить ошибку некорректности имени текущего перечислимого типа данных, если оно некорректно
                errorsInfo.insert( ErrorInfo(ERR_ENUMINFO_ONE_000, { { xmlFileName, enumNode->GetLineNum() }, { enumName } }) );
                isCorrectEnum &= false;
            }

            if ( isCPPkeyword(enumName) ) { // Запомнить ошибку некорректности имени текущего перечислимого типа данных, если оно некорректно
                errorsInfo.insert( ErrorInfo(ERR_ENUMINFO_ONE_002, { { xmlFileName, enumNode->GetLineNum() }, { enumName } }) );
                isCorrectEnum &= false;
            }

            // Проверить корректность перечислителей текущего перечислимого типа данных
            tinyxml2::XMLElement* enumerNode = enumNode->FirstChildElement("enumerator"); // Получить описание перечислителя текущего перечислимого типа данных

            while (enumerNode != nullptr) { // Пока не просмотрели все перечислители текущего перечислимого типа данных
                std::string enumerName = enumerNode->Attribute("name"); // Имя текущего перечислителя

                if (std::regex_match(enumerName, isCorrectID)) { // Если имя текущего перечислителя текущего перечислимого типа данных корректно
                    enumersNames.push_back(enumerName); // Добавить имя текущего перечислителия в набор перечислителей текущего перечислимого типа данных
                }
                else { // Иначе считать, что возникла ошибка в некорректности имени данного перечислителя
                    errorsInfo.insert( ErrorInfo(ERR_ENUMINFO_ONE_001, { { xmlFileName, enumerNode->GetLineNum() }, { enumName, enumerName } } ) );
                    isCorrectEnum &= false;
                }

                if ( isCPPkeyword(enumerName) ) {
                    errorsInfo.insert( ErrorInfo(ERR_ENUMINFO_ONE_003, { { xmlFileName, enumerNode->GetLineNum() }, { enumName, enumerName } }) );
                    isCorrectEnum &= false;
                }

                enumerNode = enumerNode->NextSiblingElement(); // Перейти к следующему описанию перечислимого типа данных
            }

            if (isCorrectEnum) { // Добавить описание текущего перечислимого типа данных к результирующему набору описаний перечислимых типов данных, если оно корректно
                enumsInfo.push_back( new EnumInfo{ true, enumName, enumersNames, "" } );
            }

            areCorrectEnums &= isCorrectEnum; // Переопределить корректность всех перечислимых типов данных на основании корректности текущего перечислимого типа данных
            enumNode = enumNode->NextSiblingElement(); // Перейти к следующему описанию перечислимого типа данных
        }
    }

    // Обработка ошибок в процессе считывания перечислимых типов данных
    if (!areCorrectEnums) { // Если хотя бы одно описание перечислимого типа данных некорректно
        // Очистить память, выделенную под перечислимые типы данных
        for (const auto& enumInfo : enumsInfo) {
            delete enumInfo;
        }
        enumsInfo.clear(); // Удалить описания перечислимых типов данных из результирующего набора перечислимых типов данных
    }

    return enumsInfo;
}
