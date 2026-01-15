#include <iostream>
#include <algorithm>

#include "dataType.h"
#include "errorinfo.h"
#include "programCodes.h"
#include "allDictionaries.h"
#include "additionalFunctions.h"
#include "exprNeedInfo.h"
#include "rules.h"

#include "personalDebugTools.h"

/// \class DataType
DataType::DataType() {
    this->mainDataType = DT_NONE;
    this->arraySize = 0;
    this->basicType = nullptr;
    this->enumId = "";
    this->customData = nullptr;
}

DataType::DataType(const DataType* other) {
    // Создать пустое дерево, описывающее результирующий тип данных, на основе созданного промежуточного типа данных...
    DataType * currNodeOfOtherDataType = (DataType*)other; // текущий узел дерева промежуточного типа данных
    DataType * currNodeOfResultDataType = this; // текущий узел дерева результирующего типа данных

    while ( currNodeOfOtherDataType->getBasicType() != nullptr ) { // Пока текущий узел дерева промежуточного типа данных имеет следующий узел
        currNodeOfResultDataType->setBasicType( new DataType() ); // Создать новый узел дерева результирующего типа данных и связать его с текущем узлом
        currNodeOfResultDataType = (DataType*)currNodeOfResultDataType->getBasicType(); // Принять за текущий узел дерева результирующего типа данных новый созданный узел

        currNodeOfOtherDataType = (DataType*)currNodeOfOtherDataType->getBasicType(); // Принять за текущий узел дерева промежуточного типа данных следующий за ним узел
    }

    // Заполнить дерево результирующего типа данных содержимым промежуточного типа данных
    *this = *other;
}

DataType::~DataType() {
    if ( this->getBasicType() != nullptr ) {
        delete this->basicType;
    }
}

DataType::DataType(const std::string& dataTypeStr, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo, bool isFormalParameter) {
    DataType * other = DataType::stringToDataType(dataTypeStr, expressionNeededInfo, errorsInfo, isFormalParameter); // Создать промежуточный тип данных на основе данной информации о типе данных

    // Создать пустое дерево, описывающее результирующий тип данных, на основе созданного промежуточного типа данных...
    DataType * currNodeOfOtherDataType = other; // текущий узел дерева промежуточного типа данных
    DataType * currNodeOfResultDataType = this; // текущий узел дерева результирующего типа данных

    while ( currNodeOfOtherDataType->getBasicType() != nullptr ) {// Пока текущий узел дерева промежуточного типа данных имеет следующий узел
        currNodeOfResultDataType->setBasicType( new DataType() ); // Создать новый узел дерева результирующего типа данных и связать его с текущем узлом
        currNodeOfResultDataType = (DataType*)currNodeOfResultDataType->getBasicType(); // Принять за текущий узел дерева результирующего типа данных новый созданный узел

        currNodeOfOtherDataType = (DataType*)currNodeOfOtherDataType->getBasicType(); // Принять за текущий узел дерева промежуточного типа данных следующий за ним узел
    }

    *this = *other; // Заполнить дерево результирующего типа данных содержимым промежуточного типа данных

    delete other; // Очистить память, выделенную под промежуточный тип данных
}

DataType::DataType(MainDataType mainDataType, int arraySize, DataType* basicType, const std::string& enumId, const CustomDataInfo* customData) {
    this->setMainDataType( mainDataType );
    this->setArraySize( arraySize );
    this->setBasicType( basicType );
    this->setEnumId( enumId );
    this->setCustomData( customData );
}

DataType& DataType::operator=(const DataType& other) {
    this->mainDataType = other.mainDataType;
    this->enumId = other.enumId;
    this->arraySize = other.arraySize;
    this->customData = other.customData;

    if (other.basicType != nullptr) {
        *(this->basicType) = *(other.basicType);
    }
    else {
        this->basicType = nullptr;
    }

    return (*this);
}

bool DataType::operator==(const DataType& other) const {
    bool result; // результат сравнения

    result = (this->mainDataType == other.mainDataType); // Сравнить типы данных

    if (result) { // Если типы данных равны
        if (this->mainDataType == DT_ARRAY) { // Если тип данных является массивом
            result &= (this->arraySize == other.arraySize); // Сравнить размеры массивов
        }

        if (this->mainDataType == DT_CLASS || this->mainDataType == DT_UNION || this->mainDataType == DT_STRUCT) {
            result &= (this->customData->id == other.customData->id && this->customData->namespaceStr == other.customData->namespaceStr);
        }

        if (this->mainDataType == DT_ENUM) {
            result &= (this->enumId == other.enumId);
        }

        if (this->mainDataType == DT_REFERENCE || this->mainDataType == DT_POINTER || this->mainDataType == DT_ARRAY) { // Если тип данных имеет базовый тип данных
            result &= ( *(this->basicType) == *(other.basicType) ); // Сравнить базовые типы данных
        }
    }

    return result;
}

bool DataType::operator!=(const DataType& other) const {
    return !(*this == other);
}

bool DataType::operator<(const DataType& other) const {
    if ( this->getMainDataType() < other.getMainDataType() ) { // Если основной тип данных левого операнда встречается раньше в наборе кодов типов данных, чем основной тип данных правого операнда
        return true; // Считать, что левый тип данных меньше правого
    }
    else if ( this->getMainDataType() > other.getMainDataType() ) { // ИначеЕсли основной тип данных левого операнда встречается позже в наборе кодов типов данных, чем основной тип данных правого операнда
        return false; // Считать, что левый тип данных не меньше правого
    }
    else {
        if ( this->getMainDataType() == DT_ARRAY && this->getArraySize() != other.getArraySize() ) { // Сравнить размеры массивов типов данных, если основные типы данных являются массивами и их размеры не равны
            return ( this->getArraySize() < other.getArraySize() );
        }

        bool areDataTypesEnums = ( this->getMainDataType() == DT_ENUM );         // Определить, являются ли основные типы данных перечислениями
        bool areDataTypesCustomData = ( this->getMainDataType() == DT_CLASS || this->getMainDataType() == DT_UNION || this->getMainDataType() == DT_STRUCT ); // Определить, являются ли типы данных пользовательскими типами данных

        if ( areDataTypesEnums ) { // Сравнить идентификаторы перечислимых типов данных, если основные типы данных являются перечислимыми типами данных
            return ( this->getEnumId() < other.getEnumId() );
        }

        if ( areDataTypesCustomData ) {
            return ( this->getCustomData() < other.getCustomData() );
        }

        bool HaveDataTypesBasicTypes = ( this->getMainDataType() == DT_POINTER || this->getMainDataType() == DT_ARRAY || this->getMainDataType() == DT_REFERENCE ); // Определить, имеют ли типы данных базовые типы

        if ( HaveDataTypesBasicTypes ) {
            return ( *(this->getBasicType()) < *(other.getBasicType()) ); // Сравнить базовые типа данных
        }
        else {
            return false;
        }
    }
}

DataType * DataType::stringToDataType(const std::string& dataTypeStr, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo, bool isFormalParameter, const CustomDataInfo* beginCustomData) {
    bool isErroneousDataType = false;               // Признак наличия ошибок при конвертации строки в тип данных
    DataType * currentDataType = new DataType();	// Текущий узел типа данных
    DataType * result = currentDataType;            // Результирующий отковентированный тип данных

    std::vector<ErrorCode> dataTypeErrors = { ERR_DTYPE_000, ERR_DTYPE_002, ERR_DTYPE_003 }; // Набор ошибок, на наличие которых проверяется тип данных в строковом представлении

    if (isFormalParameter) { // Если тип данных является типов данных формального параметра функции / метода
        dataTypeErrors.push_back( ERR_DTYPE_005 ); // Дополнить набор проверяемых ошибок ошибкой отсутствия размера у массива у типа данных формального параметра функции / метода
    }
    else {
        dataTypeErrors.push_back( ERR_DTYPE_004 ); // Дополнить набор проверяемых ошибок ошибкой отсутствия размера у массива у обычного типа данных
    }

    for ( auto iter = dataTypeErrors.begin(); iter != dataTypeErrors.end() && !isErroneousDataType; iter++ ) { // Для каждой проверяемой ошибки, и Пока ошибка в записи типа данных не была найдена
        if ( DataType::checkIfDataTypeStrHasError(dataTypeStr, *iter) ) { // Если тип данных в строковом представлении содержит текущую ошибку
            isErroneousDataType = true; // Считать, что возникла ошибка при конвертации строки в тип данных
            errorsInfo.insert( ErrorInfo(*iter, { {*iter, dataTypeStr}} ) ); // Добавить описание найденной ошибки в общий набор ошибок
        }
    }

    // Выделить из строки слова (обозначения ссылок, указателей, массивов и обозначение базового или пользовательского типа данных)
    std::regex dataTypeExtractTemplate("(\\[[0-9]*\\]|\\*|\\&|([_0-9A-Za-z]+(#[_0-9A-Za-z]+)*))");
    std::sregex_token_iterator iter(dataTypeStr.begin(), dataTypeStr.end(), dataTypeExtractTemplate);
    std::sregex_token_iterator end;

    bool isMainDataTypeCustomData = false;

    CustomDataInfo* customData = nullptr; // область видимости типа данных

    for (;iter != end && !isErroneousDataType; iter++) { // Для каждого слова, начиная с конца, и Пока не было обнаружено ошибок
        std::regex nonBasicDataTypeTemplate("(\\*|\\&|\\[[0-9]*\\])");

        if ( !std::regex_match((std::string)(*iter), nonBasicDataTypeTemplate) ) { // Если слово не является обозначением ссылки, указателя или массива
            std::string enumId;

            auto var = iter->str();
            std::vector<std::string> mainDataTypeWords = splitString(*iter, "[^\\#]+");

            MainDataType mainDataTypeFromStr = DataType::stringToMainDataType( mainDataTypeWords, exprNeedInfo, enumId, &customData, beginCustomData );

            if (mainDataTypeFromStr != DT_NONE) { // Если при конвертации основного типа данных в строковом представлении не возникло ошибок
                currentDataType->setMainDataType( mainDataTypeFromStr ); // Записать отконвертированный тип данных в текущий узел
                currentDataType->setBasicType( nullptr ); // Считать пустым базовый тип типа данных
                currentDataType->setArraySize(0); // Считать пустым массив типа данных
                currentDataType->setEnumId( enumId ); // Записать найденное имя пользовательского или перечислимого типа данных в текущий узел
                currentDataType->setCustomData( customData ); // Записать найденное описание пользователького типа данных
            }
            else {
                isErroneousDataType = true; // Считать, что возникла ошибка в соответствии типа данных в строковом представлении шаблону типа данных
                errorsInfo.insert( ErrorInfo(ERR_DTYPE_001, { { ERR_DTYPE_001, dataTypeStr } } ) ); // Добавить описание найденной ошибки в общий набор ошибок
            }
        }
        else {
            // Создать узел типа данных
            if (*iter == "&") { // Если слово является обозначением ссылки
                currentDataType->setMainDataType( DT_REFERENCE ); // Установка типа данных ссылки
            }
            else if (*iter == "*") { // ИначеЕсли слово является обозначением указателя
                currentDataType->setMainDataType( DT_POINTER ); // Установка типа данных указателя
            }
            else { // ИначеЕсли слово является обозначением массива
                std::string arrayName = *iter;
                std::regex arraySizeTempl("[0-9]+");
                std::sregex_token_iterator numberIter(arrayName.begin(), arrayName.end(), arraySizeTempl);

                currentDataType->setMainDataType( DT_ARRAY ); // Установка типа данных массива
                if (numberIter != end) { // Записать размер массива, если размер был задан
                    currentDataType->setArraySize( std::stoi( *numberIter ) );
                }
            }

            DataType * nextDataTypeNode = new DataType(); // Создать следующий узел типа данных
            currentDataType->basicType = nextDataTypeNode; // Привязать следующий узел типа данных к текущему
            currentDataType = nextDataTypeNode; // Считать текущим узлом типа данных следующий узел
        }
    }

    if (isMainDataTypeCustomData) {
        currentDataType->setCustomData( customData );
    }

    if (isErroneousDataType == true) { // Если при конвертации были обнаружены ошибки
        delete result; // Очистить память, выделенную под узлы типа данных
        result = new DataType(); // Считать тип данных ошибочным
    }

    return result;
}

MainDataType DataType::stringToMainDataType(const std::vector<std::string>& mainDataTypeWords, const ExpressionNeededInfo& exprNeedInfo, std::string& enumId, CustomDataInfo** customData, const CustomDataInfo* beginCustomData) {
    MainDataType resultMainDataType = DT_NONE;

    // Считать, что имя пользовательского или перечислимого типа данных не задано
    enumId = "";

    // Провести поиск строки среди строковых обозначений основных типов данных
    std::map<MainDataType, std::string>::const_iterator mainDataTypeIter = findMapKeyByValue(mainDataTypeDict, mainDataTypeWords[0]);

    if (mainDataTypeIter == mainDataTypeDict.end()) { // Если тип данных не является основным типом данных
        const auto enumInfo = exprNeedInfo.findEnumInfo( mainDataTypeWords[0] ); // Найти тип данных среди перечислимых типов данных

        if ( enumInfo != nullptr ) { // Если удалось найти тип данных среди перечислимых типов данных
            // Записать информацию о найденном перечислимом типе данных
            resultMainDataType = DT_ENUM;
            enumId = enumInfo->id;
        }
    }
    else {
        resultMainDataType = mainDataTypeIter->first;
    }

    if ( resultMainDataType == DT_NONE ) { // Если основной тип данных не является базовым типом данных или перечислимым типом данных
        std::vector<CustomDataInfo*> foundCustomInfo = exprNeedInfo.findCustomDataInfo( mainDataTypeWords, beginCustomData ); // Найти тип данных среди пользовательских типов данных

        if (!foundCustomInfo.empty()) {
            resultMainDataType = foundCustomInfo.front()->type;
            *customData = (CustomDataInfo*)foundCustomInfo.front();
        }
        else {
            resultMainDataType = DT_NONE;
        }
    }

    return resultMainDataType;
}

const std::string DataType::dataTypeToString(const DataType& dataType) {
    std::string result = ""; // результат конвертации типа данных в строку

    if (dataType.getMainDataType() == DT_POINTER) { // Если рассматриваемый узел типа данных является указателем
        result += "*"; // Добавить к результату конвертации обозначение указателя
    }
    else if (dataType.getMainDataType() == DT_REFERENCE) {
        result += "&"; // Добавить к результату конвертации обозначение ссылки
    }
    else if (dataType.getMainDataType() == DT_ARRAY) {
        // Добавить к результату конвертации обозначение массива
        result += "[";

        if (dataType.getArraySize() != 0) { // Добавить к результату конвертации размер массива, если размер массива был установлен
            result += std::to_string( dataType.getArraySize() );
        }

        result += "]";
    }
    else if (dataType.getMainDataType() == DT_ENUM) { // Если перечислимый тип данных
        result += "<";
        result += mainDataTypeDict[ dataType.getMainDataType() ];
        result += " with id \"";
        result += dataType.getEnumId() + "\">";
    }
    else if (dataType.getMainDataType() == DT_CLASS || dataType.getMainDataType() == DT_UNION || dataType.getMainDataType() == DT_STRUCT) {
        result += "<";
        result += mainDataTypeDict[ dataType.getMainDataType() ];
        result += " with id \"";
        result += dataType.customData->id + "\">";
    }
    else {
        result += mainDataTypeDict[ dataType.getMainDataType() ];
    }

    if (dataType.getBasicType() != NULL) {
        result += DataType::dataTypeToString( *(dataType.getBasicType()) );
    }

    return result;
}

const std::string DataType::toString() const {
    return DataType::dataTypeToString( *this );
}

bool DataType::checkIfDataTypeStrHasError(const std::string& dataTypeStr, ErrorCode errorCode) {
    std::sregex_token_iterator end; // Фиктивное значение найденного места ошибки

    std::regex refToPtrOrArrOrRefTemplate("&(\\&|\\[[0-9]*\\])"); // Шаблон подстрок, в которых после обозначения ссылки идёт обозначение ссылки или обозначение массива
    std::sregex_token_iterator iterRefFirst(dataTypeStr.begin(), dataTypeStr.end(), refToPtrOrArrOrRefTemplate); // Произвести поиск подстроки с найденной ссылкой на ссылку

    std::regex arrOfRefOrPtrToRefTemplate("(\\*|\\&|\\[[0-9]*\\])&"); // Шаблон подстрок, в которых после массива или указателя идёт обозначение ссылки
    std::sregex_token_iterator iterRefLast(dataTypeStr.begin(), dataTypeStr.end(), arrOfRefOrPtrToRefTemplate); // Произвести поиск подстроки с найденным указателем или массивом из ссылок

    std::regex arrayHasZeroSizeTemplate("\\[[0]*\\]"); // Шаблон подстрок, в которых не указан размер массива
    std::sregex_token_iterator iterZeroSizeArray(dataTypeStr.begin(), dataTypeStr.end(), arrayHasZeroSizeTemplate); // Произвести поиск подстроки с найденным пустым массивом

    std::regex arrayOfFormalParamHasZeroSizeTemplate("\\[[0]*\\]"); // Шаблон подстрок, в которых не указан размер массива у формального параметра функции / метода
    std::sregex_token_iterator iterZeroSizeArrayOfFormalParam(dataTypeStr.begin()+1, dataTypeStr.end(), arrayHasZeroSizeTemplate); // Произвести поиск подстроки с найденным пустым массивом у формального параметра (поиск со второго символа, потому что первый узел типа данных может быть пустым массивом)

    switch(errorCode) { // Выбор проверки на ошибку
        case ERR_DTYPE_000: return !( std::regex_match(dataTypeStr, isCorrectDataTypeStr) );        // Строка не может представляться в виде типа данных
        case ERR_DTYPE_002: return ( iterRefFirst != end );                                         // Тип данных, в которых есть ссылка на ссылку или массив
        case ERR_DTYPE_003: return ( iterRefLast != end );                                          // Тип данных, в которых есть массив ссылок или указатель на ссылку
        case ERR_DTYPE_004: return ( iterZeroSizeArray != end );                                    // Тип данных с не указанным или нулевым размером массива
        case ERR_DTYPE_005: return ( iterZeroSizeArrayOfFormalParam != end );                       // Тип данных формального параметра функции / метода с не указанным или нулевым размером массива

        default: return false; // Игнорируется проверка на наличие ошибки ERR_DTYPE_001 (базовый или пользовательский тип данных не распознан) из-за невозможности проверить её наличие с помощью регулярных выражений
    }
}

FUNCCALL_PARAM_COMPABILITY DataType::areFuncCompatible(const DataType* srcDType, const DataType* dstDType) {
    FUNCCALL_PARAM_COMPABILITY result = FUNC_DTYPES_NULLVALUE;  // Результат проверки на совместимость

    DataType* srcDTypeCopy = (DataType*)srcDType;           // Тип данных источника
    DataType* dstDTypeCopy = (DataType*)dstDType;           // Тип данных приёмника

    if (srcDTypeCopy->getMainDataType() != DT_REFERENCE && dstDTypeCopy->getMainDataType() == DT_REFERENCE) { // Считать, что типы данных не приводимы, если приёмник является ссылкой, а источник не является ссылкой
        return FUNC_DTYPES_INCONVERT;
    }

    if (srcDTypeCopy->getMainDataType() == DT_REFERENCE) { // Считать типом данных источника его базовый тип, если источник является ссылкой
        srcDTypeCopy = (DataType*)srcDTypeCopy->getBasicType();
    }

    if (dstDTypeCopy->getMainDataType() == DT_REFERENCE) { // Считать типом данных приёмника его базовый тип, если приёмник является ссылкой
        dstDTypeCopy = (DataType*)dstDTypeCopy->getBasicType();
    }

    bool isSrcDTypeCustomData = (srcDTypeCopy->getMainDataType() == DT_CLASS || srcDTypeCopy->getMainDataType() == DT_STRUCT || srcDTypeCopy->getMainDataType() == DT_UNION); // Признак принадлежности типа данных источника к пользовательским типам данных
    bool isDstDTypeCustomData = (dstDTypeCopy->getMainDataType() == DT_CLASS || dstDTypeCopy->getMainDataType() == DT_STRUCT || dstDTypeCopy->getMainDataType() == DT_UNION); // Признак принадлежности типа данных приёмника к пользовательским типам данных

    if (*srcDTypeCopy == *dstDTypeCopy) { // Если типы данных равны
        result = FUNC_DTYPES_EQUAL; // Считать, что типы данных совместимы в контексте вызова функции из-за их равенства
    }
    else if ( pred_areFuncConvertable_basicDataTypes( srcDTypeCopy, dstDTypeCopy ) ) { // Если типы данных является конвертируемыми базовыми типами данных
        result = FUNC_DTYPES_CONVERT; // Считать, что типы данных совместимы в контексте вызова функции из-за их приводимости
    }
    else if (isSrcDTypeCustomData || isDstDTypeCustomData) { // Если хотя бы один из двух рассматриваемых типов данных является пользовательским типом данных
        if ( isSrcDTypeCustomData && isDstDTypeCustomData ) { // Если оба рассматриваемых типов данных являются пользовательскими типами данных
            bool isDstDTypeParentForSrcDType = ExpressionNeededInfo::checkIfCustomDataHasGivenParent( srcDTypeCopy->getCustomData(), dstDTypeCopy->getCustomData() ); // Проверить на принадлежность приёмника цепочке родителей источника

            if (isDstDTypeParentForSrcDType) { // Считать, что типы данных конвертируемы, если приёмник принадлежит цепочке родителей источника
                result = FUNC_DTYPES_CONVERT;
            }
        }

        if (result == FUNC_DTYPES_NULLVALUE) { // Если не удалось установить совместимость типов данных
            std::vector< std::vector<FunctionInfo*> > functionsSetsInfo;    // Набор отдельных наборов функций с заданным именем вызова функции
            std::set<ErrorInfo> errorsInfo;
            FunctionInfo* foundTypeCastMethod = nullptr;

            bool manyTypecastMethodWereFound = false;

            if (srcDTypeCopy->getCustomData() != nullptr) {
                std::string conversionMethodName = ( isDstDTypeCustomData ? dstDTypeCopy->getCustomData()->id : dstDTypeCopy->toString() );
                functionsSetsInfo = ExpressionNeededInfo::findAllMethodsInCustomDataArea( srcDTypeCopy->getCustomData(), conversionMethodName );

                if (functionsSetsInfo.size() == 1) {
                    foundTypeCastMethod = (FunctionInfo*)ExpressionNeededInfo::findFuncInfoByFuncCall(*functionsSetsInfo.begin(), std::vector<DataType*>(), errorsInfo);
                }
                else if (functionsSetsInfo.size() > 1) {
                    manyTypecastMethodWereFound = true;
                }
            }

            if (!manyTypecastMethodWereFound && foundTypeCastMethod == nullptr && dstDTypeCopy->getCustomData() != nullptr) {
                functionsSetsInfo = ExpressionNeededInfo::findAllMethodsInCustomDataArea( dstDTypeCopy->getCustomData(), dstDTypeCopy->getCustomData()->id );

                if (functionsSetsInfo.size() == 1) {
                    foundTypeCastMethod = (FunctionInfo*)ExpressionNeededInfo::findFuncInfoByFuncCall(*functionsSetsInfo.begin(), std::vector<DataType*>({srcDTypeCopy}), errorsInfo);
                }
                else if (functionsSetsInfo.size() > 1) {
                    manyTypecastMethodWereFound = true;
                }
            }

            if (foundTypeCastMethod != nullptr) { // Если был найден один метод конвертации
                return FUNC_DTYPES_CONVERT; // Считать, что типы данных приводимы
            }
            else if (manyTypecastMethodWereFound) { // ИначеЕсли были найдены несколько методов конвертации
                return FUNC_DTYPES_AMBIGIOUS; // Считать, что не определен метод конвертации типов данных
            }
            else {
                return FUNC_DTYPES_INCONVERT; // Считать, что не найден метод конвертации типов данных
            }
        }
    }
    else {
        result = FUNC_DTYPES_INCONVERT; // Считать, что типы данных неконвертируемы
    }

    return result;
}

void DataType::setMainDataType(const MainDataType& mainDataType) {
    this->mainDataType = mainDataType;
}


void DataType::setEnumId(const std::string& enumId) {
    this->enumId = enumId;
}

void DataType::setArraySize(int arraySize) {
    this->arraySize = arraySize;
}

void DataType::setBasicType(DataType* basicType) {
    this->basicType = basicType;
}

void DataType::setCustomData(const CustomDataInfo* customData) {
    this->customData = (CustomDataInfo*)customData;
}

MainDataType DataType::getMainDataType() const {
    return this->mainDataType;
}

const std::string& DataType::getEnumId() const {
    return this->enumId;
}

int DataType::getArraySize() const {
    return this->arraySize;
}

const DataType* DataType::getBasicType() const {
    return this->basicType;
}

const CustomDataInfo* DataType::getCustomData() const {
    return this->customData;
}
