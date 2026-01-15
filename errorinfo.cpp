#include "errorInfo.h"

#include <iostream>
#include <sstream>
#include <typeinfo>

#include "additionalFunctions.h"
#include "allDictionaries.h"

/// \class AddErrorInfo
AddErrorInfo::AddErrorInfo()
{
    this->addErrorCode = ADDERR_NOERROR;
    this->stringInfo = "";
    this->intInfo = 0;
}

AddErrorInfo::AddErrorInfo(AddErrorCode addErrorCode, const std::string& stringInfo, int intInfo, ErrorCode dtypeErrorCode) {
    this->addErrorCode = addErrorCode;
    this->stringInfo = stringInfo;
    this->intInfo = intInfo;
    this->dtypeErrorCode = dtypeErrorCode;
}

AddErrorCode AddErrorInfo::getAddErrorCode() const {
    return this->addErrorCode;
}

const std::string AddErrorInfo::getStringInfo() const {
    return this->stringInfo;
}

int AddErrorInfo::getIntInfo() const {
    return this->intInfo;
}

ErrorCode AddErrorInfo::getErrorCode() const {
  return this->dtypeErrorCode;
}

bool AddErrorInfo::operator==(const AddErrorInfo& other) const
{
    bool areCodesEqual = (this->getAddErrorCode() == other.getAddErrorCode());
    bool areStringsInfoEqual = (this->getStringInfo() == other.getStringInfo());
    bool areIntInfoEqual = (this->getIntInfo() == other.getIntInfo());

    return ( areCodesEqual && areStringsInfoEqual && areIntInfoEqual );
}

bool AddErrorInfo::operator<(const AddErrorInfo& other) const
{
    bool areCodesNotEqual = (this->getAddErrorCode() != other.getAddErrorCode());
    bool areStringsInfoNotEqual = (this->getStringInfo() != other.getStringInfo());
    bool areIntInfoNotEqual = (this->getIntInfo() != other.getIntInfo());

    if ( areCodesNotEqual )
    {
        return (this->getAddErrorCode() < other.getAddErrorCode());
    }
    else if ( areStringsInfoNotEqual )
    {
        return (this->getStringInfo() < other.getStringInfo());
    }
    else
    {
        return (this->getIntInfo() < other.getIntInfo());
    }
}

/// \class ErrorInfo
ErrorInfo::ErrorInfo()
{
    this->errorCode = ERR_NOERROR;
    this->additionalInfo = ExplainErrorInfo();
}

ErrorInfo::ErrorInfo(ErrorCode errorCode, const ExplainErrorInfo& additionalInfo)
{
    this->errorCode = errorCode;

    ExplainErrorInfo addErrorsInfo(additionalInfo.begin(), additionalInfo.end());
    this->additionalInfo = addErrorsInfo;
}

ErrorInfo::~ErrorInfo()
{
}

ErrorCode ErrorInfo::getErrorCode() const
{
    return this->errorCode;
}

const ExplainErrorInfo& ErrorInfo::getAdditionalInfo() const
{
    return this->additionalInfo;
}

bool ErrorInfo::operator<(const ErrorInfo& other) const
{
    if (this->getErrorCode() != other.getErrorCode()) // Если коды ошибки не равны
    {
        return ( this->getErrorCode() < other.getErrorCode() ); // Считать результатом сравнение кодов ошибок
    }
    else
    {
        // Сравнить содержимое вспомогательной информации для описания ошибки...
        if ( this->getAdditionalInfo() != other.getAdditionalInfo() )
        {
            return ( this->getAdditionalInfo() < other.getAdditionalInfo() ); // Считать результатом сравнение наборов дополнительной информаций
        }
    }

    return true;
}

void ErrorInfo::print() const
{
    std::cout << "-------------------------" << std::endl;
    std::cout << "ERROR # " << this->errorCode << std::endl;

    bool isFirstLine = true;
    for (const auto& addErrorInfo : this->additionalInfo)
    {
        if (isFirstLine) {
            isFirstLine = false;
        }
        else {
            std::cout << "," << std::endl;
        }

        bool isFirstElem = true;

        std::cout << "{";
        for (const auto& addErrorElem : addErrorInfo) {
            if (isFirstElem) {
                isFirstElem = false;
            }
            else {
                std::cout << ", ";
            }

            switch(addErrorElem.index()) {
                case 0:   std::cout << "\"" + *std::get_if<std::string>(&addErrorElem) + "\""; break;
                case 1:   std::cout << *std::get_if<int>(&addErrorElem); break;
                case 2:   std::cout << "<" << *std::get_if<ErrorCode>(&addErrorElem) << ">"; break;
                default:  break;
            }
        }
        std::cout << "}";
    }
    std::cout << std::endl;
}

const std::string ErrorInfo::toString(const std::string& exprStr) const {
    // Установка стандартного сообщения об ошибке
    std::string result = "------------------------------------------------------------------------------\n";
    result += "ERROR #" + std::to_string( this->errorCode ) + ": " + errorCodeDict[ this->errorCode ] + "\n";
    std::stringstream ss;

    // Вывод дополнительной информации об ошибке
    switch( this->errorCode ) {
        case ERR_NOERROR:                                                   ///< код ошибки по умолчанию при создании описания ошибки
            break;

        // Коды ошибок связанные с командной строкой
        case ERR_CMD_000:                                                   ///< ошибка неверного числа аргументов
            ss << " - real command line arguments: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) << ", expected: 7 or 8";
            break;

        // Коды ошибок связанные с работой с...
        //... всех файлов
        case ERR_FILE_000:                                                  ///< ошибка открытия файла для чтения
        case ERR_FILE_001:                                                  ///< ошибка открытия файла для записи
            ss << " - unknown file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0));
            break;

        //... отдельно XML файлов
        case ERR_FILE_XML_000:                                              ///< ошибка получения XML дерева из XML файла
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - xml error log: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            break;

        case ERR_FILE_XML_001:                                              ///< ошибка наличия неизвестного узла в XML дереве
        case ERR_FILE_XML_002:                                              ///< ошибка наличия дочерних узлов у узла XML дерева у которого не должно быть дочерних узлов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - xml node name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            break;

        case ERR_FILE_XML_003:                                              ///< ошибка отсутствия необходимого аттрибута узла в XML дереве
        case ERR_FILE_XML_004:                                              ///< ошибка наличия неизвестного аттрибута узла в XML дереве
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - xml attribute name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            break;

        case ERR_FILE_XML_005:                                              ///< ошибка дублирования узла в XML дереве
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - xml node name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            break;

        // Коды ошибок переменных связанные с...
        //... отдельными переменными
        case ERR_VARINFO_ONE_000:                                           ///< ошибка некорректно заданного имени переменной
        case ERR_VARINFO_ONE_002:                                           ///< ошибка принадлежности имени переменной к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - variable\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            break;

        case ERR_VARINFO_ONE_001:                                           ///< ошибка некорректно заданного типа данных переменной
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - variable\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - variable\'s data type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;

            for (const auto& addError : this->getAdditionalInfo().at(2)) {
                ss << " - - data type error: " << errorCodeDict[ *std::get_if<ErrorCode>(&addError) ] << std::endl;
            }
            break;

        //... всеми переменными вместе
        case ERR_VARINFO_ALL_000:                                           ///< ошибка наличия нескольких переменных с одинаковыми именами
        ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;

        for (auto it = this->getAdditionalInfo().begin()+1; it != this->getAdditionalInfo().end(); it++) {
            ss << " - - variable duplicate: " << *std::get_if<ErrorCode>(&it->at(0)) << ", count: " << *std::get_if<ErrorCode>(&it->at(1)) << std::endl;
        }
        break;

        // Коды ошибок функций связанные с...
        //... отдельными функциями
        case ERR_FUNCINFO_ONE_000:                                          ///< ошибка некорректно заданного имени функции
        case ERR_FUNCINFO_ONE_004:                                          ///< ошибка принадлежности имени функции к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - function\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            break;

        case ERR_FUNCINFO_ONE_001:                                          ///< ошибка некорректно заданного типа данных возвращаемого значения функции
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - function\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - function\'s return data type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;

            for (const auto& addError : this->getAdditionalInfo().at(2)) {
                ss << " - - data type error: " << errorCodeDict[ *std::get_if<ErrorCode>(&addError) ] << std::endl;
            }
            break;

        case ERR_FUNCINFO_ONE_002:                                          ///< ошибка некорректно заданного типа данных формального параметра функции
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - function\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - function\'s formal paremeter\'s data type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            ss << " - function\'s formal paremeter\'s position: " << *std::get_if<int>(&this->getAdditionalInfo().at(1).at(2)) << std::endl;

            for (const auto& addError : this->getAdditionalInfo().at(2)) {
                ss << " - - data type error: " << errorCodeDict[ *std::get_if<ErrorCode>(&addError) ] << std::endl;
            }
            break;

        case ERR_FUNCINFO_ONE_003:                                          ///< ошибка наличия формального параметра функции без значения по умолчанию после формального параметра со значением по умолчанию
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - function\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << std::endl;
            ss << " - - predefined formal parameter: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(2).at(0)) << ", position: " << *std::get_if<int>(&this->getAdditionalInfo().at(2).at(1)) << std::endl;
            ss << " - - non-predefined formal parameter: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(2).at(2)) << ", position: " << *std::get_if<int>(&this->getAdditionalInfo().at(2).at(3));
            break;

        //... всеми функциями вместе
        case ERR_FUNCINFO_ALL_000:                                          ///< ошибка наличия нескольких одинаковых функций
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;

            for (auto it = this->getAdditionalInfo().begin()+1; it != this->getAdditionalInfo().end(); it++) {
                ss << " - - function duplicate: " << *std::get_if<ErrorCode>(&it->at(0)) << ", count: " << *std::get_if<ErrorCode>(&it->at(1)) << std::endl;
            }
            break;

        // Коды ошибок пользовательскими типов данных связанные с...
        //... отдельными пользовательскими типов данных...
        //... ... общие ошибки описания
        case ERR_CUSTOMINFO_ONE_000:                                        ///< ошибка некорректности имени пользовательского типа данных
        case ERR_CUSTOMINFO_ONE_003:                                        ///< ошибка принадлежности имени пользовательского типа данных к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            break;

        case ERR_CUSTOMINFO_ONE_001:                                        ///< ошибка некорректности типа пользовательского типа данных
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - custom data\'s type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1));
            break;

        case ERR_CUSTOMINFO_ONE_002:                                        ///< ошибка некорректности наименования области видимости пользовательского типа данных
        case ERR_CUSTOMINFO_ONE_004:                                        ///< ошибка наименования неизвестной области видимости пользовательского типа данных
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - custom data\'s namespace: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1));
            break;

        case ERR_CUSTOMINFO_ALL_000:                                        ///< ошибка наличия нескольких пользовательских типов данных с одинаковыми именами
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - custom data\'s namespace: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;

            for (auto it = this->getAdditionalInfo().begin()+2; it != this->getAdditionalInfo().end(); it++) {
                ss << " - - function duplicate: " << *std::get_if<ErrorCode>(&it->at(0)) << ", count: " << *std::get_if<ErrorCode>(&it->at(1)) << std::endl;
            }
            break;

        //... ... ошибки связанные с полями
        case ERR_CUSTOMINFO_FIELD_ONE_000:                                  ///< ошибка некорректно заданного имени поля пользовательского типа данных
        case ERR_CUSTOMINFO_FIELD_ONE_003:                                  ///< ошибка принадлежности имени поля пользовательского типа данных к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - field\'s namespace: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            ss << " - field\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1));
            break;

        case ERR_CUSTOMINFO_FIELD_ONE_001:                                  ///< ошибка некорректно заданного типа данных поля пользовательского типа данных
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - field\'s namespace: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - field\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            ss << " - field\'s data type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(2)) << std::endl;

            for (const auto& addError : this->getAdditionalInfo().at(2)) {
                ss << " - - data type error: " << errorCodeDict[ *std::get_if<ErrorCode>(&addError) ] << std::endl;
            }
            break;

        case ERR_CUSTOMINFO_FIELD_ONE_002:                                  ///< ошибка равенства типа данных поля пользовательскому типу данных которому принадлежит данное поле
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - field\'s namespace: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - field\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1));
            break;

        case ERR_CUSTOMINFO_FIELD_ALL_000:                                  ///< ошибка наличия нескольких одинаковых полей у пользовательского типа данных
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - custom data: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - custom data\'s namespace: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;

            for (auto it = this->getAdditionalInfo().begin()+2; it != this->getAdditionalInfo().end(); it++) {
                ss << " - - field duplicate: " << *std::get_if<ErrorCode>(&it->at(0)) << ", count: " << *std::get_if<ErrorCode>(&it->at(1)) << std::endl;
            }
            break;

        //... ... ошибки связанные с методами
        case ERR_CUSTOMINFO_METHOD_ONE_000:                                 ///< ошибка некорректно заданного имени метода
        case ERR_CUSTOMINFO_METHOD_ONE_004:                                 ///< ошибка принадлежности имени метода пользовательского типа данных к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - method\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1));
            break;

        case ERR_CUSTOMINFO_METHOD_ONE_001:                                 ///< ошибка некорректно заданного типа данных возвращаемого значения метода
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            ss << " - method\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            ss << " - method\'s return data type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(2)) << std::endl;

            for (const auto& addError : this->getAdditionalInfo().at(2)) {
                ss << " - - data type error: " << errorCodeDict[ *std::get_if<ErrorCode>(&addError) ] << std::endl;
            }
            break;

        case ERR_CUSTOMINFO_METHOD_ONE_002:                                 ///< ошибка некорректно заданного типа данных формального параметра метода
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0));
            ss << " - method\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            ss << " - method\'s formal paremeter\'s data type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(2)) << std::endl;
            ss << " - method\'s formal paremeter\'s position: " << *std::get_if<int>(&this->getAdditionalInfo().at(1).at(3)) << std::endl;

            for (const auto& addError : this->getAdditionalInfo().at(2)) {
                ss << " - - data type error: " << errorCodeDict[ *std::get_if<ErrorCode>(&addError) ] << std::endl;
            }
            break;

        case ERR_CUSTOMINFO_METHOD_ONE_003:                                 ///< ошибка наличия формального параметра метода без значения по умолчанию после формального параметра со значением по умолчанию
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - method\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            ss << std::endl;
            ss << " - - predefined formal parameter: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(2).at(0)) << ", position: " << *std::get_if<int>(&this->getAdditionalInfo().at(2).at(1)) << std::endl;
            ss << " - - non-predefined formal parameter: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(2).at(2)) << ", position: " << *std::get_if<int>(&this->getAdditionalInfo().at(2).at(3));
            break;

        case ERR_CUSTOMINFO_METHOD_ALL_000:                                 ///< ошибка наличия нескольких одинаковых методов у пользовательского типа данных
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - namespace: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;

            for (auto it = this->getAdditionalInfo().begin()+2; it != this->getAdditionalInfo().end(); it++) {
                ss << " - - function duplicate: " << *std::get_if<ErrorCode>(&it->at(0)) << ", count: " << *std::get_if<ErrorCode>(&it->at(1)) << std::endl;
            }
            break;

        //... ... ошибки связанные с родителями
        case ERR_CUSTOMINFO_PARENT_000:                                     ///< ошибка некорректно заданного имени родителя пользовательского типа данных
        case ERR_CUSTOMINFO_PARENT_001:                                     ///< ошибка несуществующего родителя пользовательского типа данных
        case ERR_CUSTOMINFO_PARENT_004:                                     ///< ошибка наличия родителя "объединение" у пользовательского типа данных
        case ERR_CUSTOMINFO_PARENT_007:                                     ///< ошибка принадлежности имени родителя пользовательского типа данных к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - parent\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            break;

        case ERR_CUSTOMINFO_PARENT_002:                                     ///< ошибка дублирования указания родителя
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - parent\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            ss << " - parent\'s count: " << *std::get_if<int>(&this->getAdditionalInfo().at(1).at(2)) << std::endl;
            break;

        case ERR_CUSTOMINFO_PARENT_003:                                     ///< ошибка наличие родителей у пользовательского типа данных "объединение"
        case ERR_CUSTOMINFO_PARENT_005:                                     ///< ошибка указание пользовательского типа данных в качестве своего же родителя
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            break;

        case ERR_CUSTOMINFO_PARENT_006:                                     ///< ошибка наличия циклов в связки родителей
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - cycle of parents: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            break;

        //... всеми пользовательскими типами данных вместе

        // Коды ошибок перечислимых типов данных связанные с...
        //... отдельными перечислимыми типов данных
        case ERR_ENUMINFO_ONE_000:                                          ///< ошибка некорректно заданного имени перечислимого типа данных
        case ERR_ENUMINFO_ONE_002:                                          ///< ошибка принадлежности имени перечислимого типа данных к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - enum\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            break;

        case ERR_ENUMINFO_ONE_001:                                          ///< ошибка некорректно заданного имени перечислителя перечислимого типа данных
        case ERR_ENUMINFO_ONE_003:                                          ///< ошибка принадлежности имени перечислителя перечислимого типа данных к набору зарезервированных ключевых слов
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - line in xml file: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            ss << " - enum\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - enum\'s enumerator\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            break;

        //... всеми перечислимыми типами данных вместе
        case ERR_ENUMINFO_ALL_000:                                          ///< ошибка наличия двух перечислимых типов данных с одинаковыми именами
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - enum\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - enums count: " << *std::get_if<int>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            break;

        case ERR_ENUMINFO_ALL_001:                                          ///< ошибка наличия перечислителя имя которого совпадает с именем перечисления
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - enumerator\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            break;

        case ERR_ENUMINFO_ALL_002:                                          ///< ошибка наличия двух перечислителей с одинаковыми именами
            ss << " - xml file path: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - enumerator\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;

            for (auto it = this->getAdditionalInfo().begin()+2; it != this->getAdditionalInfo().end(); it++) {
                ss << " - - enumerator duplicate: " << *std::get_if<ErrorCode>(&it->at(0)) << ", count: " << *std::get_if<ErrorCode>(&it->at(1)) << std::endl;
            }
            break;

        // Коды ошибок всех описаний вспомогательной информации...
        case ERR_GLOBALINFO_VARS_AND_FUNCS_000:                             ///< ошибка наличия переменной и функции с одинаковым именем
            ss << " - variable\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - variable\'s data type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;

            for (auto it = this->getAdditionalInfo().at(1).begin(); it != this->getAdditionalInfo().at(1).end(); it++) {
                ss << " - - function info: " << *std::get_if<std::string>(&(*it)) << std::endl;
            }
            break;

        case ERR_GLOBALINFO_CUSTOM_AND_ENUMS_000:                           ///< ошибка наличия пользовательского типа данных и перечислимого типа данных с одинаковыми именами
            ss << " - custom data\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - custom data\'s type: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            break;

        // Коды ошибок области видимости выражения
        case ERR_EXPRSCOPEINFO_000:                                         ///< ошибка наличия неизвестной области видимости выражения
            ss << " - expression scope: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            break;

        // Коды ошибок связанные со строковым представлением заданного выражения...
        //... общие ошибки
        case ERR_EXPR_STR_001:                                              ///< ошибка наличия в выражении неизвестной последовательности символов
        case ERR_EXPR_STR_005:                                              ///< ошибка отсутсвия указания типа данных у узла у которого должен быть указан тип данных
        case ERR_EXPR_STR_006:                                              ///< ошибка указания типа данных у узла у которого не должен быть указан тип данных
            ss << " - expression node\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            break;

        case ERR_EXPR_STR_002:                                              ///< ошибка наличия двух несвязанных операцией операндов
            ss << " - first operand\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            ss << " - second operand\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) ) << std::endl;
            break;

        case ERR_EXPR_STR_003:                                              ///< ошибка отсутствия необходимого количества операндов для операции
            ss << " - operator\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            ss << " - expected operands count: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) << std::endl;
            ss << " - real operands count: " << *std::get_if<int>(&this->getAdditionalInfo().at(0).at(1)) << std::endl;
            break;

        case ERR_EXPR_STR_004:                                              ///< ошибка несуществующего или некорректно указанного пользователем типа данных узла-значения узла-переменной или узла-операции внутри выражения
            ss << " - operator\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            for (const auto& addError : this->getAdditionalInfo().at(1)) {
                ss << " - - data type error: " << errorCodeDict[ *std::get_if<ErrorCode>(&addError) ] << std::endl;
            }
            break;

        // Коды ошибок связанные с вычислением типа данных выражения состоящего из базовой операции
        case ERR_EXPR_CALC_BASE_000:                                        ///< ошибка несовместимости типов данных операндов в контексте заданной операции
            ss << " - operator\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            for (auto it = this->getAdditionalInfo().begin()+1; it != this->getAdditionalInfo().end(); it++) {
                ss << " - - function duplicate: " << *std::get_if<std::string>(&it->at(0)) << ", is data type: " << *std::get_if<int>(&it->at(1)) << std::endl;
            }
            break;

        // Коды ошибок связанные с вычислением типа данных выражения состоящего из пользовательской операции
        //... ошибки с функциями
        case ERR_EXPR_CALC_FUNC_000:                                        ///< ошибка вызова несуществующей функции
            ss << " - operator\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            for (auto it = this->getAdditionalInfo().begin()+1; it != this->getAdditionalInfo().end(); it++) {
                ss << " - - function duplicate: " << *std::get_if<std::string>(&it->at(0)) << ", is data type: " << *std::get_if<int>(&it->at(1)) << std::endl;
            }
            break;

        case ERR_EXPR_CALC_FUNC_001:                                        ///< ошибка вызова функции с неравным количеством входных аргументов
            ss << " - operator\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            ss << " - function call name: " << *std::get_if<int>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - expression scope name: " << *std::get_if<int>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;
            break;

        case ERR_EXPR_CALC_FUNC_002:                                        ///< ошибка вызова функции с неконвертируемыми входными аргументами
        case ERR_EXPR_CALC_FUNC_003:                                        ///< ошибка неопределенного вызова перегруженной функции
            for (auto it = this->getAdditionalInfo().at(0).begin(); it != this->getAdditionalInfo().at(0).end(); it++) {
                ss << " - function duplicate: " << *std::get_if<std::string>(&(*it)) << std::endl;
            }
            break;

        //... ошибки с методами и ошибки со статическими методами
        case ERR_EXPR_CALC_METHOD_000:                                      ///< ошибка неопределенного вызова метода которая находится у разных родителей пользовательского типа данных
            ss << " - operator\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            ss << " - method\'s name: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            ss << " - expression scope name: " << *std::get_if<int>(&this->getAdditionalInfo().at(1).at(1)) << std::endl;

            for (auto it = this->getAdditionalInfo().at(2).begin()+2; it != this->getAdditionalInfo().at(2).end(); it++) {
                ss << " - - namespace: " << *std::get_if<std::string>(&(*it)) << std::endl;
            }
            break;

        //... ошибки с полями пользовательских типов данных
        case ERR_EXPR_CALC_FDACCS_000:                                      ///< ошибка обращения к полю (сущность не является объектом некоторого пользовательского типа данных)
        case ERR_EXPR_CALC_FDACCS_001:                                      ///< ошибка обращения к полю (несуществующее поле пользовательского типа данных)
        case ERR_EXPR_CALC_FDACCS_002:                                      ///< ошибка обращения к полю (неопределенное обращение к полю)
            ss << " - expression node\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            break;

        //... ошибки с областями видимости
        case ERR_EXPR_CALC_SCOPE_000:                                       ///< ошибка обращения к неизвестной области видимости
            ss << " - expression node\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            break;

        case ERR_EXPR_CALC_SCOPE_001:                                       ///< ошибка отсутствия некоторого элемента внутри области видимости
            ss << " - expression node\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            ss << " - inner object of custmo data: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;
            break;

        case ERR_EXPR_CALC_SCOPE_002:                                       ///< ошибка неопределенного обращения к элементу области видимости
            ss << " - expression node\'s position: " << std::endl << markStringInPos( exprStr, *std::get_if<int>(&this->getAdditionalInfo().at(0).at(0)) ) << std::endl;
            ss << " - inner object of custmo data: " << *std::get_if<std::string>(&this->getAdditionalInfo().at(1).at(0)) << std::endl;

            for (auto it = this->getAdditionalInfo().at(2).begin()+2; it != this->getAdditionalInfo().at(2).end(); it++) {
                ss << " - - namespace: " << *std::get_if<std::string>(&(*it)) << std::endl;
            }
            break;
    }

    ss << std::endl;
    result += ss.str();

    return result;
}

void ErrorInfo::operator=(const ErrorInfo& other) {
    this->errorCode = other.getErrorCode();
    this->additionalInfo = other.getAdditionalInfo();
}

void ErrorInfo::setErrorCode(const ErrorCode& errorCode) {
    this->errorCode = errorCode;
}

void ErrorInfo::setAdditionalInfo(const ExplainErrorInfo& additionalInfo) {
    this->additionalInfo = additionalInfo;
}
