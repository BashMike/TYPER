#include <iostream>
#include <algorithm>
#include <vector>

#include "exprNeedInfo.h"
#include "additionalFunctions.h"
#include "allDictionaries.h"

/// \class ExpressionNeededInfo
ExpressionNeededInfo::ExpressionNeededInfo()
{
    this->variablesInfo = std::vector<VariableInfo*>();
    this->functionsInfo = std::vector<FunctionInfo*>();
    this->customDataInfo = std::vector<CustomDataInfo*>();
    this->enumsInfo = std::vector<EnumInfo*>();
    this->exprScope = nullptr;
}

ExpressionNeededInfo::ExpressionNeededInfo( const std::vector<VariableInfo*>& variablesInfo,
                                            const std::vector<FunctionInfo*>& functionsInfo,
                                            const std::vector<CustomDataInfo*>& customDataInfo,
                                            const std::vector<EnumInfo*>& enumsInfo,
                                            const CustomDataInfo* exprScope) {
    this->variablesInfo = variablesInfo;
    this->functionsInfo = functionsInfo;
    this->customDataInfo = customDataInfo;
    this->enumsInfo = enumsInfo;
    this->exprScope = (CustomDataInfo*)exprScope;
}

ExpressionNeededInfo& ExpressionNeededInfo::operator=(const ExpressionNeededInfo& other) {
    this->variablesInfo = other.getVariablesInfo();
    this->enumsInfo = other.getEnumsInfo();

    return *this;
}

void ExpressionNeededInfo::analyze(std::set<ErrorInfo>& errorsInfo) const {
    std::set<ErrorInfo> analyzeErrorsInfo; // Набор описаний ошибок анализа вспомогательной информации

    // Анализ отдельных групп описаний вспомогательной информации...
    this->analyzeVarsInfo(analyzeErrorsInfo);         //... анализ описаний переменных
    this->analyzeFuncsInfo(analyzeErrorsInfo);        //... анализ описаний функций
    this->analyzeCustomDataInfo(analyzeErrorsInfo);   //... анализ описаний пользовательских типов данных
    this->analyzeEnumsInfo(analyzeErrorsInfo);        //... анализ описаний перечислимых типов данных

    // Анализ взаимодествия всех отдельных групп вспомогательной информации вместе
    if (analyzeErrorsInfo.empty()) { // Провести глобальный анализ вспомогательной информации, если не возникло ошибок при анализе отдельных групп описаний вспомогательной информации
        this->globalAnalyze(analyzeErrorsInfo);
    }

    errorsInfo.insert( analyzeErrorsInfo.begin(), analyzeErrorsInfo.end() ); // Добавить ошибки анализа в общий набор описаний ошибок
}

void ExpressionNeededInfo::analyzeVarsInfo(std::set<ErrorInfo>& errorsInfo) const {
    std::string xmlFileName = enumToString( XMLFILE_VARSINFO );
    auto uniqueVarsWithCount = getAllElemsWithCountInVec<VariableInfo*, std::string>(this->getVariablesInfo(), [](const auto& varInfo){ return varInfo->id; });

    ExplainErrorInfo varDuplicatesErrorInfo = { { xmlFileName } };
    bool foundVarDuplicate = false;
    for (const auto& varDuplicate : uniqueVarsWithCount) {
        if (varDuplicate.second > 1) {
            foundVarDuplicate = true;
            varDuplicatesErrorInfo.push_back( { varDuplicate.first->id, varDuplicate.second } );
        }
    }

    if (foundVarDuplicate) {
        errorsInfo.insert( ErrorInfo( ERR_VARINFO_ALL_000, varDuplicatesErrorInfo ) );
    }
}

void ExpressionNeededInfo::analyzeFuncsInfo(std::set<ErrorInfo>& errorsInfo) const {
    auto equalFormalParameters = [&](const auto& firstParams, const auto& secondParams){  bool result = ( firstParams.size() == secondParams.size() );
                                                                                          for (int i=0; i<firstParams.size() && result; i++)
                                                                                              result &= ( (*firstParams[i]->dataType) == (*secondParams[i]->dataType) );
                                                                                          return result; };
    auto equalFuncs_pred = [&](const auto& firstFuncInfo, const auto& secondFuncInfo){ return ( firstFuncInfo->id == secondFuncInfo->id && equalFormalParameters(firstFuncInfo->formalParameters, secondFuncInfo->formalParameters) ); };

    std::string xmlFileName = enumToString( XMLFILE_FUNCSINFO );
    auto uniqueFuncsWithCount = getAllElemsWithCountInVec<FunctionInfo*>(this->getFunctionsInfo(), equalFuncs_pred);

    ExplainErrorInfo funcsDuplicatesErrorInfo = { {xmlFileName} };
    bool foundFuncDuplicate = false;
    for (const auto& funcDuplicate : uniqueFuncsWithCount) {
        if (funcDuplicate.second > 1) {
            foundFuncDuplicate = true;

            std::vector< std::variant<std::string, int, ErrorCode> > funcDuplicateInfo = { funcDuplicate.first->id };

            for (const auto& funcParamDTypeStr : funcDuplicate.first->formalParametersStr) {
                funcDuplicateInfo.push_back( funcParamDTypeStr.first );
            }

            funcDuplicateInfo.push_back(funcDuplicate.second);

            funcsDuplicatesErrorInfo.push_back( funcDuplicateInfo );
        }
    }

    if (foundFuncDuplicate) {
        errorsInfo.insert( ErrorInfo( ERR_FUNCINFO_ALL_000, funcsDuplicatesErrorInfo ) );
    }
}

void ExpressionNeededInfo::analyzeCustomDataInfo(std::set<ErrorInfo>& errorsInfo) const {
    std::string xmlFileName = enumToString( XMLFILE_CUSTOMINFO );
    std::vector< std::pair<std::string, std::vector<CustomDataInfo*>> > customDataNamespaceGroups;

    for (const auto& customData : this->getCustomDataInfo()) {
        auto namespaceIter = std::find_if( customDataNamespaceGroups.begin(), customDataNamespaceGroups.end(), [&](const auto& namespaceGroup){ return ( customData->namespaceStr == namespaceGroup.first ); } );

        if (namespaceIter == customDataNamespaceGroups.end()) {
            customDataNamespaceGroups.push_back( { customData->namespaceStr, {customData} } );
        }
        else {
            (*namespaceIter).second.push_back(customData);
        }
    }

    for (const auto& namespaceGroup : customDataNamespaceGroups) {
        auto uniqueVarsWithCount = getAllElemsWithCountInVec<CustomDataInfo*, std::string>(namespaceGroup.second, [](const auto& customDataInfo){ return customDataInfo->id; });
        bool foundCustomDataDuplicate = false;
        ExplainErrorInfo customDataErrorsInfo = { {xmlFileName}, {namespaceGroup.first} };

        for (const auto& customDataDuplicate : uniqueVarsWithCount) {
            if (customDataDuplicate.second > 1) {
                foundCustomDataDuplicate = true;
                customDataErrorsInfo.push_back( { customDataDuplicate.first->id, customDataDuplicate.second } );
            }
            else {
                auto uniqueFieldsWithCount = getAllElemsWithCountInVec<VariableInfo*, std::string>(customDataDuplicate.first->fields, [](const auto& fieldInfo){ return fieldInfo->id; });

                ExplainErrorInfo fieldDuplicatesErrorInfo = { { xmlFileName }, { customDataDuplicate.first->id, namespaceGroup.first } };
                bool foundFieldDuplicate = false;
                for (const auto& fieldDuplicate : uniqueFieldsWithCount) {
                    if (fieldDuplicate.second > 1) {
                        foundFieldDuplicate = true;
                        fieldDuplicatesErrorInfo.push_back( { fieldDuplicate.first->id, fieldDuplicate.second } );
                    }
                }

                if (foundFieldDuplicate) {
                    errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_FIELD_ALL_000, fieldDuplicatesErrorInfo ) );
                }

                auto equalFormalParameters = [&](const auto& firstParams, const auto& secondParams){  bool result = ( firstParams.size() == secondParams.size() );
                                                                                                      for (int i=0; i<firstParams.size() && result; i++)
                                                                                                          result &= ( (*firstParams[i]->dataType) == (*secondParams[i]->dataType) );
                                                                                                      return result; };
                auto equalFuncs_pred = [&](const auto& firstFuncInfo, const auto& secondFuncInfo){ return ( firstFuncInfo->id == secondFuncInfo->id && equalFormalParameters(firstFuncInfo->formalParameters, secondFuncInfo->formalParameters) ); };
                auto uniqueMethodsWithCount = getAllElemsWithCountInVec<FunctionInfo*>(customDataDuplicate.first->methods, equalFuncs_pred);

                ExplainErrorInfo methodsDuplicatesErrorInfo = { { xmlFileName }, { customDataDuplicate.first->id, namespaceGroup.first } };
                bool foundMethodDuplicate = false;
                for (const auto& methodDuplicate : uniqueMethodsWithCount) {
                    if (methodDuplicate.second > 1) {
                        foundMethodDuplicate = true;

                        std::vector< std::variant<std::string, int, ErrorCode> > methodDuplicateInfo = { methodDuplicate.first->id };

                        for (const auto& methodParamDTypeStr : methodDuplicate.first->formalParametersStr) {
                            methodDuplicateInfo.push_back( methodParamDTypeStr.first );
                        }

                        methodDuplicateInfo.push_back(methodDuplicate.second);

                        methodsDuplicatesErrorInfo.push_back( methodDuplicateInfo );
                    }
                }

                if (foundMethodDuplicate) {
                    errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_METHOD_ALL_000, methodsDuplicatesErrorInfo ) );
                }
            }
        }

        if (foundCustomDataDuplicate) {
            errorsInfo.insert( ErrorInfo( ERR_CUSTOMINFO_ALL_000, customDataErrorsInfo ) );
        }
    }
}

void ExpressionNeededInfo::analyzeEnumsInfo(std::set<ErrorInfo>& errorsInfo) const {
    std::string xmlFileName = enumToString( XMLFILE_ENUMSINFO );
    auto uniqueEnumsWithCount = getAllElemsWithCountInVec<EnumInfo*, std::string>(this->getEnumsInfo(), [](const auto& enumInfo){ return enumInfo->id; });
    std::vector<EnumInfo*> allUniqueEnums;

    for (const auto& enumDuplicate : uniqueEnumsWithCount) {
        if (enumDuplicate.second > 1) {
            errorsInfo.insert( ErrorInfo( ERR_ENUMINFO_ALL_000, { { xmlFileName }, { enumDuplicate.first->id, enumDuplicate.second } } ) );
        }
        else {
            allUniqueEnums.push_back( enumDuplicate.first );
        }
    }

    std::vector<std::string> allEnumers;

    for (const auto& enumInfo : allUniqueEnums) {
        for (const auto& enumerInfo : enumInfo->values) {
            allEnumers.push_back(enumerInfo);
        }
    }
    auto allUniqueEnumers = getAllElemsWithCountInVec< std::string, std::string >(allEnumers, [](const auto& enumerName){ return enumerName; });

    for (const auto& enumerInfo : allUniqueEnumers) {
        std::vector< std::pair<std::string, int> > allEnumsWhereEnumerWasFound;
        unsigned int totalEnumerMatches = 0;

        ExplainErrorInfo currEnumerAddError = { { enumToString(XMLFILE_ENUMSINFO) }, { enumerInfo.first } };

        for (const auto& enumInfo : allUniqueEnums) {
            unsigned int currEnumerMatches = 0;

            std::for_each( enumInfo->values.begin(), enumInfo->values.end(), [&](const auto& currEnumerName){ if (enumerInfo.first == currEnumerName) currEnumerMatches++;} );
            totalEnumerMatches += currEnumerMatches;

            if (currEnumerMatches > 0) {
                currEnumerAddError.push_back({ enumInfo->id, currEnumerMatches });
            }
        }

        if (totalEnumerMatches > 1) {
            errorsInfo.insert( ErrorInfo(ERR_ENUMINFO_ALL_002, currEnumerAddError) );
        }
    }

    for (const auto& enumInfo : allUniqueEnums) {
        for (const auto& enumerInfo : enumInfo->values) {
            for (const auto& otherEnumInfo : allUniqueEnums) {
                if (enumerInfo == otherEnumInfo->id) {
                    errorsInfo.insert( ErrorInfo(ERR_ENUMINFO_ALL_001, { { enumToString(XMLFILE_ENUMSINFO) }, { enumerInfo } }) );
                }
            }
        }
    }
}

void ExpressionNeededInfo::globalAnalyze(std::set<ErrorInfo>& errorsInfo) const {
    // Сравнить отдельные группы вспмогательной информации между собой...
    //... Сравнить переменные...
    for (const auto& varInfo : this->getVariablesInfo()) {
        //... ... с функциями
        ExplainErrorInfo varAndFuncAddErrorInfo = { { varInfo->id, varInfo->dataType->toString() }, {} };

        for (const auto& funcInfo : this->getFunctionsInfo()) {
            if (varInfo->id == funcInfo->id) {
                std::string funcInfoStr = ExpressionNeededInfo::funcInfoToString(funcInfo);

                varAndFuncAddErrorInfo.at(1).push_back(funcInfoStr);
            }
        }

        if (varAndFuncAddErrorInfo.at(1).size() > 0) {
            errorsInfo.insert( ErrorInfo( ERR_GLOBALINFO_VARS_AND_FUNCS_000, varAndFuncAddErrorInfo ) );
        }
    }

    //... Сравнить пользовательские типы данных и перечислимые типы данных
    for (const auto& customDataInfo : this->getCustomDataInfo()) {
        for (const auto& enumInfo : this->getEnumsInfo()) {
            if (customDataInfo->id == enumInfo->id) {
                errorsInfo.insert( ErrorInfo( ERR_GLOBALINFO_CUSTOM_AND_ENUMS_000, { { customDataInfo->id, customDataInfo->type } } ) );
            }
        }
    }
}

const VariableInfo* ExpressionNeededInfo::findVarInfoByVarName(const std::string& varName) const {
    VariableInfo* result = nullptr;
    std::for_each( this->getVariablesInfo().begin(), this->getVariablesInfo().end(), [&](const auto& currVarInfo){ if (currVarInfo->id == varName && result == nullptr) result = currVarInfo; } );

    return result;
}

const std::vector<CustomDataInfo*> ExpressionNeededInfo::findCustomDataInfo(const std::vector<std::string>& customDataFullPathStr, const CustomDataInfo* beginCustomData) const {
    std::vector<CustomDataInfo*> result = {}; // Результат поиск пользотельского типа данных

    if (customDataFullPathStr.size() > 1 && customDataFullPathStr.at( customDataFullPathStr.size()-1 ) == customDataFullPathStr.at( customDataFullPathStr.size()-2 )) // Считать, что возникла ошибка, если последние два наименования не совпадают
    {
        return {};
    }

    // Найти по имени пользовательский тип данных, который указан первым в пути к искомому пользовательскому типу данных, если выражение имеет область видимости глобальной функции
    std::string currCustomDataName = customDataFullPathStr.front(); // Текущее наименование пользовательского типа данных
    auto customDataSameId_pred = [&](const auto& customDataInfo){ return ( customDataInfo->id == currCustomDataName ); };

    if (beginCustomData != nullptr) {
        result.push_back( (CustomDataInfo*)beginCustomData ); // Считать текущим результатом поиска область видимости выражения
    }
    else if (this->getExprScope() != nullptr) // Если выражение имеет область видимости глобальной функции
    {
        result.push_back( (CustomDataInfo*)this->getExprScope() ); // Считать текущим результатом поиска область видимости выражения
    }
    else
    {
        // Найти описание пользовательского типа данных, которое не является внутренним объектом другого пользовательского типа данных, по наименованию первого объекта заданного пути
        std::for_each( this->getCustomDataInfo().begin(), this->getCustomDataInfo().end(), [&](const auto& currCustomData){ if ( customDataSameId_pred(currCustomData) && !currCustomData->isInnerObj ) result.push_back(currCustomData); } );
    }

    std::vector<CustomDataInfo*>::const_iterator currIter; // Текущее найденное описание пользовательского типа данных
    int customDataIndex = ( result.empty() ? 0 : 1 ); // Начальная позиция наименования пользовательского типа данных, с которой будет проводится рассмотрение
    for (int i=customDataIndex; i<customDataFullPathStr.size() && !result.empty(); i++) // Для всех наименований заданного пути, начиная со второго, и Пока заданный путь корректен
    {
        if ( i > 0 && customDataFullPathStr.at(i) == customDataFullPathStr.at(i-1) )
        {
            continue;
        }

        currCustomDataName = customDataFullPathStr.at(i);
        currIter = std::find_if( result.front()->innerObjects.begin(), result.front()->innerObjects.end(), [&](const auto& customDataInfo){ return customDataSameId_pred(customDataInfo); } ); // Провести поиск текущего пользовательского типа данных среди внутренних пользовательских типов данных

        if (currIter == result.front()->innerObjects.end()) // Провести поиск текущего пользовательского типа данных среди родительских пользовательских типов данных, если не удалось найти среди внутренних пользовательских типов данных
        {
            currIter = std::find_if( result.front()->parents.begin(), result.front()->parents.end(), [&](const auto& customDataInfo){ return customDataSameId_pred(customDataInfo); } );
        }

        if (currIter != result.front()->innerObjects.end() && currIter != result.front()->parents.end())
        {
            result.front() = (CustomDataInfo*)( *currIter );
        }
        else
        {
            result.clear();
        }
    }

    return result;
}

const VariableInfo* ExpressionNeededInfo::findFieldInCustomData(const CustomDataInfo* customDataInfo, const std::string& fieldName, bool isStatic) const
{
    VariableInfo* result = nullptr;
    std::for_each( customDataInfo->fields.begin(), customDataInfo->fields.end(), [&](const auto& currField){ if (currField->id == fieldName && result == nullptr && (!isStatic || currField->isStatic) ) result = currField; } );

    return result;
}

const CustomDataInfo* ExpressionNeededInfo::findParentInCustomData(const CustomDataInfo* customDataInfo, const std::string& parentName) const {
    CustomDataInfo* result = nullptr;
    std::for_each( customDataInfo->parents.begin(), customDataInfo->parents.end(), [&](const auto& currParent){ if (currParent->id == parentName) result = currParent; });

    return result;
}

const CustomDataInfo* ExpressionNeededInfo::findInnerInCustomData(const CustomDataInfo* customDataInfo, const std::string& parentName) const {
    CustomDataInfo* result = nullptr;
    std::for_each( customDataInfo->innerObjects.begin(), customDataInfo->innerObjects.end(), [&](const auto& currInner){ if (currInner->id == parentName) result = currInner; });

    return result;
}

const std::vector< std::vector<FunctionInfo*> > ExpressionNeededInfo::findAllMethodsInCustomDataArea(const CustomDataInfo* customDataInfo, const std::string& methodName, bool isStatic) {
    std::vector< std::vector<FunctionInfo*> > foundMethods;                                                // Набор найденных методов
    std::set<CustomDataInfo*> currCustomData;      // Набор рассматриваемых пользовательских типов данных

    if (customDataInfo != nullptr) {
        currCustomData.insert((CustomDataInfo*)customDataInfo);
    }

    // Считать отправной точкой для поиска методов область видимости заданного пользовательского типа данных
    auto customWithMethodWithName = [&](const auto& custom, const std::string& funcName){   std::vector<FunctionInfo*> result; // Выражение для выделение всех методов с данным именем из пользовательского типа данных
                                                                                            std::for_each(  custom->methods.begin(),
                                                                                                            custom->methods.end(),
                                                                                                            [&](const auto& methodInfo) { if (methodInfo->id == funcName && ( !isStatic || methodInfo->isStatic) )
                                                                                                                                            result.push_back( (FunctionInfo*)methodInfo );
                                                                                                                                        } );
                                                                                            return result; };

    while (!currCustomData.empty() && foundMethods.empty()) { // Пока не рассмотрели все родительские пользовательские типы данных
        // Найти методы, имеющих заданной имя, среди рассматриваемых пользовательских типов данных
        std::for_each(currCustomData.begin(), currCustomData.end(), [&](const auto& curr){  std::vector<FunctionInfo*> currFoundMethods = customWithMethodWithName(curr, methodName);

                                                                                            if ( !currFoundMethods.empty() )
                                                                                                foundMethods.push_back( currFoundMethods ); });

        // Считать набор рассматриваемых пользовательских типов данных как набор родителей пользовательских типов данных, не имеющих поле с заданным именем
        std::set<CustomDataInfo*> bufferCurrent;
        std::for_each(currCustomData.begin(), currCustomData.end(), [&](const auto& curr){ if ( customWithMethodWithName(curr, customDataInfo->id).empty() ) bufferCurrent.insert(curr->parents.begin(), curr->parents.end()); });
        currCustomData = bufferCurrent;
    }

    return foundMethods;
}

const EnumInfo* ExpressionNeededInfo::findEnumInfo(const std::string& enumName) const {
    EnumInfo* result = nullptr;
    std::for_each( this->getEnumsInfo().begin(), this->getEnumsInfo().end(), [&](const auto& currEnum){ if (currEnum->id == enumName && result == nullptr) result = currEnum; } );
    return result;
}

const std::vector<EnumInfo*> ExpressionNeededInfo::findEnumInfoByEnumerName(const std::string& enumeratorName) const {
    std::vector<EnumInfo*> result = {};
    auto hasEnumAnEnumerator_pred = [&](const auto& currEnumInfo){ return std::count(currEnumInfo->values.begin(), currEnumInfo->values.end(), enumeratorName); };

    std::for_each( this->getEnumsInfo().begin(), this->getEnumsInfo().end(), [&](const auto& currEnum){ if ( hasEnumAnEnumerator_pred(currEnum) ) result.push_back(currEnum); } );
    return result;
}

const FunctionInfo* ExpressionNeededInfo::findFuncInfoByFuncCall(const std::vector<FunctionInfo*>& funcsInfo, const std::vector<DataType*> argumentsDTypes, std::set<ErrorInfo>& errorsInfo) {
    FunctionInfo* result = nullptr;                             // Найденное описание функции

    std::vector<FunctionInfo*> funcsWithEqualArgs;              // Набор функций, у которых все входные аргументы совпадают с соответствующими формальными параметрами (набор "равных" функций)
    std::vector<FunctionInfo*> funcsWithConvertArgs;            // Набор функций, у которых все входные аргументы приводимы (набор "приводимых" функций)
    std::vector<FunctionInfo*> funcsWithInconvertArgs;          // Набор функций, у которых есть неприводимые входные аргументы (набор "неприводимых" функций)
    std::vector<FunctionInfo*> funcsWithMismatchArgsCount;      // Набор функций, у которых не совпадает количество входных аргументов (набор "несовпадающих" функций)

    for (const auto& funcInfo : funcsInfo) { // Для каждого описания функции из общего набора функций
        std::vector<DataType*> formalParamsDTypes;      // Типы данных формальных параметров
        unsigned int nonPredefinedParamsCount = 0;      // Количество формальных параметров без значения по умолчанию

        // Получить типы данных формальных параметров и количество формальных параметров без значения по умолчанию
        std::for_each( funcInfo->formalParameters.begin(), funcInfo->formalParameters.end(), [&](const auto& formalParam){ formalParamsDTypes.push_back(formalParam->dataType); if (!formalParam->isPredefined) nonPredefinedParamsCount++; } );

        if (argumentsDTypes.size() >= nonPredefinedParamsCount && argumentsDTypes.size() <= funcInfo->formalParameters.size()) { // Если для вызова данной функции хватает данное количество входных параметров
            FUNCCALL_PARAM_COMPABILITY currFunctionType = FUNC_DTYPES_EQUAL; // Тип функции в контексте данного вызова функции

            for (int i=0; i<argumentsDTypes.size(); i++) { // Для каждого входного аргумента
                FUNCCALL_PARAM_COMPABILITY paramCompability = DataType::areFuncCompatible( argumentsDTypes.at(i), formalParamsDTypes.at(i) ); // Проверить на совместимость тип данных

                if (paramCompability == FUNC_DTYPES_EQUAL) {
                    if (currFunctionType != FUNC_DTYPES_CONVERT && currFunctionType != FUNC_DTYPES_INCONVERT && currFunctionType != FUNC_DTYPES_AMBIGIOUS) {
                        currFunctionType = FUNC_DTYPES_EQUAL;
                    }
                }
                else if (paramCompability == FUNC_DTYPES_CONVERT) {
                    if (currFunctionType != FUNC_DTYPES_INCONVERT && currFunctionType != FUNC_DTYPES_AMBIGIOUS) {
                        currFunctionType = FUNC_DTYPES_CONVERT;
                    }
                }
                else if (paramCompability == FUNC_DTYPES_INCONVERT) {
                    currFunctionType = FUNC_DTYPES_INCONVERT;
                }
                else if (paramCompability == FUNC_DTYPES_AMBIGIOUS) {
                    currFunctionType = FUNC_DTYPES_AMBIGIOUS;
                }
            }

            switch(currFunctionType) { // На основе типа текущей функции определить в какой набор добавить данную функцию
                case FUNC_DTYPES_EQUAL:     funcsWithEqualArgs.push_back(funcInfo); break;          // Добавить функцию в набор "равных" функций, если функция является "равной"
                case FUNC_DTYPES_CONVERT:   funcsWithConvertArgs.push_back(funcInfo); break;        // Добавить функцию в набор "приводимых" функций, если функция является "приводимой"
                case FUNC_DTYPES_AMBIGIOUS:                                                         // Добивать функцию в набор "неприводмых" функций, если функция является "неприводимой", или обнаружен аргумент, который не может однозначно привестись
                case FUNC_DTYPES_INCONVERT: funcsWithInconvertArgs.push_back(funcInfo); break;
            }
        }
        else {
            funcsWithMismatchArgsCount.push_back( funcInfo ); // Добавить данную функцию в набор функций, у которых не совпадает количество входных аргументов
        }
    }

    if (funcsWithEqualArgs.size() == 1) {
        result = funcsWithEqualArgs.front();
    }
    else if (funcsWithEqualArgs.size() > 1) {
        ExplainErrorInfo funcsAddErrorInfo = { {} };

        for (const auto& funcInfo : funcsWithEqualArgs) {
            std::string funcInfoStr = ExpressionNeededInfo::funcInfoToString(funcInfo);
            funcsAddErrorInfo.front().push_back(funcInfoStr);
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_003, funcsAddErrorInfo ) );
    }
    else if (funcsWithConvertArgs.size() == 1) {
        result = funcsWithConvertArgs.front();
    }
    else if (funcsWithConvertArgs.size() > 1) {
        ExplainErrorInfo funcsAddErrorInfo = { {} };

        for (const auto& funcInfo : funcsWithConvertArgs) {
            std::string funcInfoStr = ExpressionNeededInfo::funcInfoToString(funcInfo);
            funcsAddErrorInfo.front().push_back(funcInfoStr);
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_003, funcsAddErrorInfo ) );
    }
    else if (!funcsWithInconvertArgs.empty()) {
        ExplainErrorInfo funcsAddErrorInfo = { {} };

        for (const auto& funcInfo : funcsWithInconvertArgs) {
            std::string funcInfoStr = ExpressionNeededInfo::funcInfoToString(funcInfo);
            funcsAddErrorInfo.front().push_back(funcInfoStr);
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_002, funcsAddErrorInfo ) );
    }
    else if (!funcsWithMismatchArgsCount.empty()) {
        ExplainErrorInfo funcsAddErrorInfo = { {} };

        for (const auto& funcInfo : funcsWithMismatchArgsCount) {
            std::string funcInfoStr = ExpressionNeededInfo::funcInfoToString(funcInfo);
            funcsAddErrorInfo.front().push_back(funcInfoStr);
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_001, funcsAddErrorInfo ) );
    }

    return result;
}

bool ExpressionNeededInfo::checkIfCustomDataHasGivenParent(const CustomDataInfo* customData, const CustomDataInfo* possibleParent) {
    bool foundParent = false;
    std::vector<CustomDataInfo*> currCustomData = { (CustomDataInfo*)customData };                        // Набор рассматриваемых пользовательских типов данных

    auto parentWithNameOfCustom = [&](const auto& custom){ CustomDataInfo* result = nullptr;
                                                            std::for_each(custom->parents.begin(), custom->parents.end(), [&](const auto& parent){ if (parent->id == possibleParent->id) result = (CustomDataInfo*)parent; } );
                                                            return result; }; //
    while (!currCustomData.empty() && !foundParent) { // Пока не рассмотрели все родительские пользовательские типы данных, и Пока не нашли пользовательский тип данных, которой является родителем с искомым именем
        // Найти поля, имеющих заданной имя, среди рассматриваемых пользовательских типов данных
        std::for_each(currCustomData.begin(), currCustomData.end(), [&](const auto& curr){ if ( parentWithNameOfCustom(curr) != nullptr ) foundParent = true; });

        // Считать набор рассматриваемых пользовательских типов данных как набор родителей пользовательских типов данных, не имеющих поле с заданным именем
        std::vector<CustomDataInfo*> bufferCurrent;
        std::for_each(currCustomData.begin(), currCustomData.end(), [&](const auto& curr){ if ( parentWithNameOfCustom(curr) == nullptr ) bufferCurrent.insert(bufferCurrent.begin(), curr->parents.begin(), curr->parents.end()); });
        currCustomData = bufferCurrent;
    }

    return foundParent;
}

const std::vector<VariableInfo*>& ExpressionNeededInfo::getVariablesInfo() const
{
    return this->variablesInfo;
}

const std::vector<FunctionInfo*>& ExpressionNeededInfo::getFunctionsInfo() const
{
    return this->functionsInfo;
}

const std::vector<CustomDataInfo*>& ExpressionNeededInfo::getCustomDataInfo() const
{
    return this->customDataInfo;
}

const std::vector<EnumInfo*>& ExpressionNeededInfo::getEnumsInfo() const
{
    return this->enumsInfo;
}

const CustomDataInfo* ExpressionNeededInfo::getExprScope() const
{
    return this->exprScope;
}

void ExpressionNeededInfo::setVariablesInfo(const std::vector<VariableInfo*>& variablesInfo)
{
    this->variablesInfo = variablesInfo;
}

void ExpressionNeededInfo::setFunctionsInfo(const std::vector<FunctionInfo*>& functionsInfo)
{
    this->functionsInfo = functionsInfo;
}

void ExpressionNeededInfo::setCustomDataInfo(const std::vector<CustomDataInfo*>& customDataInfo)
{
    this->customDataInfo = customDataInfo;
}

void ExpressionNeededInfo::setEnumsInfo(const std::vector<EnumInfo*>& enumsInfo)
{
    this->enumsInfo = enumsInfo;
}

void ExpressionNeededInfo::setExprScope(const CustomDataInfo* exprScope)
{
    this->exprScope = (CustomDataInfo*)exprScope;
}

void ExpressionNeededInfo::setInfo( const std::vector<VariableInfo*>& variablesInfo,
                                    const std::vector<FunctionInfo*>& functionsInfo,
                                    const std::vector<CustomDataInfo*>& customDataInfo,
                                    const std::vector<EnumInfo*>& enumsInfo,
                                    const CustomDataInfo* exprScope)
{
    this->variablesInfo = variablesInfo;
    this->functionsInfo = functionsInfo;
    this->customDataInfo = customDataInfo;
    this->enumsInfo = enumsInfo;
    this->exprScope = (CustomDataInfo*)exprScope;
}

void ExpressionNeededInfo::clear() {
    for (auto& varInfo : this->variablesInfo) {
        if (varInfo != nullptr) {
            if (varInfo->dataType != nullptr) {
                delete varInfo->dataType;
                varInfo->dataType = nullptr;
            }

            delete varInfo;
            varInfo = nullptr;
        }
    }
    this->variablesInfo.clear();

    for (auto& funcInfo : this->functionsInfo) {
        if (funcInfo != nullptr) {
            if (funcInfo->returnType != nullptr) {
                delete funcInfo->returnType;
            }

            for (auto& paramInfo : funcInfo->formalParameters) {
                if (paramInfo != nullptr) {
                    if (paramInfo->dataType != nullptr) {
                        delete paramInfo->dataType;
                    }

                    delete paramInfo;
                    paramInfo = nullptr;
                }
            }

            delete funcInfo;
            funcInfo = nullptr;
        }
    }
    this->functionsInfo.clear();

    for (auto& customInfo : this->customDataInfo) {
        if (customInfo != nullptr) {
            for (auto& fieldInfo : customInfo->fields) {
                if (fieldInfo != nullptr) {
                    if (fieldInfo->dataType != nullptr) {
                        delete fieldInfo->dataType;
                    }

                    delete fieldInfo;
                    fieldInfo = nullptr;
                }
            }

            for (auto& methodInfo : customInfo->methods) {
                if (methodInfo != nullptr) {
                    if (methodInfo->returnType != nullptr) {
                        delete methodInfo->returnType;
                    }

                    for (auto& paramInfo : methodInfo->formalParameters) {
                        if (paramInfo != nullptr) {
                            if (paramInfo->dataType != nullptr) {
                                delete paramInfo->dataType;
                            }

                            delete paramInfo;
                            paramInfo = nullptr;
                        }
                    }

                    delete methodInfo;
                    methodInfo = nullptr;
                }
            }

            delete customInfo;
            customInfo = nullptr;
        }
    }
    this->customDataInfo.clear();

    for (auto& enumInfo : this->enumsInfo) {
        if (enumInfo != nullptr) {
            delete enumInfo;
            enumInfo = nullptr;
        }
    }
    this->enumsInfo.clear();
}

const std::string ExpressionNeededInfo::varInfoToString(int varIndex) const
{
    std::string result;
    VariableInfo* varInfo = this->getVariablesInfo().at(varIndex);

    result = ExpressionNeededInfo::varInfoToString(varInfo);

    return result;
}

const std::string ExpressionNeededInfo::funcInfoToString(int funcIndex) const
{
    std::string result;
    FunctionInfo* funcInfo = this->getFunctionsInfo().at(funcIndex);

    result = ExpressionNeededInfo::funcInfoToString(funcInfo);

    return result;
}

const std::string ExpressionNeededInfo::customDataInfoToString(int customDataIndex) const
{
    std::string result;
    CustomDataInfo* customDataInfo = this->getCustomDataInfo().at(customDataIndex);

    result = ExpressionNeededInfo::customDataInfoToString(customDataInfo);

    return result;
}

const std::string ExpressionNeededInfo::enumInfoToString(int enumIndex) const
{
    std::string result;
    EnumInfo* enumInfo = this->getEnumsInfo().at(enumIndex);

    result = ExpressionNeededInfo::enumInfoToString(enumInfo);

    return result;
}

const std::string ExpressionNeededInfo::varInfoToString(const VariableInfo* varInfo)
{
    std::string result;

    if (!varInfo->isCorrect)
        result += "!";

    if (varInfo->isStatic)
        result += "static ";

    result += varInfo->dataType->toString();
    if (varInfo->id != "") {
        result += " " + varInfo->id;
    }

    if (varInfo->isPredefined)
        result += "=<value>";

    return result;
}

const std::string ExpressionNeededInfo::funcInfoToString(const FunctionInfo* funcInfo)
{
    std::string result;

    if (!funcInfo->isCorrect)
        result += "!";

    if (funcInfo->isStatic)
        result += "static ";

    result += funcInfo->returnType->toString() + " ";
    if (funcInfo->namespaceStr != "") {
        result += funcInfo->namespaceStr + "#";
    }
    result += funcInfo->id + "( ";

    for (const auto& formalParam : funcInfo->formalParameters)
    {
        result += ExpressionNeededInfo::varInfoToString((VariableInfo*)formalParam) + " ";
    }

    result += ")";

    return result;
}

const std::string ExpressionNeededInfo::customDataInfoToString(const CustomDataInfo* customDataInfo)
{
    std::string result;

    if (!customDataInfo->isCorrect)
        result += "!";

    result += mainDataTypeDict[ customDataInfo->type ] + " " + customDataInfo->id;

    if (!customDataInfo->parents.empty())
        result += " : ";

    for (const auto& parent : customDataInfo->parents)
    {
        result += "(" + parent->id + ") ";
    }

    result += "\n";
    result += "{\n";

    if (!customDataInfo->innerObjects.empty())
        result += "   Inner custom data info:\n";

    for (const auto& innerObject : customDataInfo->innerObjects)
    {
        result += "    - "+ innerObject->id + "\n";
    }

    if (!customDataInfo->fields.empty())
        result += "   Fields:\n";

    for (const auto& fieldInfo : customDataInfo->fields)
    {
        result += "    - " + ExpressionNeededInfo::varInfoToString(fieldInfo) + "\n";
    }

    if (!customDataInfo->methods.empty())
        result += "   methods:\n";

    for (const auto& methodInfo : customDataInfo->methods)
    {
        result += "    - " + ExpressionNeededInfo::funcInfoToString(methodInfo) + "\n";
    }

    result += "}";

    return result;
}

const std::string ExpressionNeededInfo::enumInfoToString(const EnumInfo* enumInfo)
{


    std::string result = enumInfo->id + " { ";

    for (const auto& value : enumInfo->values)
    {
        result += value + " ";
    }

    result += "}";

    return result;
}
