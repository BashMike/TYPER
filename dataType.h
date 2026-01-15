/**************************************************************************************************************
 * @file dataType.h
 * @brief Описание класса типа данных
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <string>
#include <vector>
#include <set>

#include "errorinfo.h"
#include "programCodes.h"

class ExpressionNeededInfo;
struct CustomDataInfo;
struct EnumInfo;

/*!
 * \brief Коды совместимости типов данных формального и фактического параметров при вызове функции
 */
enum FUNCCALL_PARAM_COMPABILITY {
    FUNC_DTYPES_NULLVALUE,                  ///< не заданное значение отношение типов данных формального и фактического параметров
    FUNC_DTYPES_EQUAL,                      ///< тип данных фактического параметра равен типу данных формального параметра
    FUNC_DTYPES_CONVERT,                    ///< тип данных фактического параметра приводим к типу данных формального параметра
    FUNC_DTYPES_INCONVERT,                  ///< тип данных фактического параметра не приводим к типу данных формального параметра
    FUNC_DTYPES_AMBIGIOUS                   ///< были найдены несколько различных методов конвертации фактического типа данных к формальному типу данных
};

/*!
 * \class DataType
 * \brief Класс типов данных
 */
class DataType {
    private:
        MainDataType mainDataType; 							///< основной тип данных
        std::string enumId;                                 ///< имя перечислимого типа данных (используется, если тип данных является перечислимым типом данных)
        int arraySize;										///< размер массива (используется, если тип данных массив)
        DataType* basicType;								///< базовый тип данных (используется, если тип данных является указателем, ссылкой или массивом)

        CustomDataInfo* customData;                         ///< область видимости типа данных

    public:
        /*!
         * \brief Конструктор по умолчанию
         */
        DataType();

        /*!
         * \brief Конструктор копирования
         * \param [in] other - указатель на другой тип данных
         */
        DataType(const DataType* other);

        /*!
         * \brief Деструктор
         */
        ~DataType();

        /*!
         * \brief Конструктор, конвертирующий тип данных в строковом представлении в тип данных
         * \param [in] dataTypeStr                  - тип данных в строковом представлении
         * \param [in] expressionNeededInfo         - вспомогательная информация для установления пользовательских и перечислимых типов данных
         * \param [out] errorsInfo                  - набор выходных ошибок при конвертации строки в тип данных
         * \param [in] isFormalParameter            - признак принадлежности типа данных к формальному параметру функции / метода
         */
        DataType(const std::string& dataTypeStr, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo, bool isFormalParameter = false);

        /*!
         * \brief Конструктор, конвертирующий код основного типа данных в тип данных
         * \param [in] mainDataType                 - код основного типа данных
         * \param [in] arraySize                    - размер массива
         * \param [in] basicType                    - базовый тип данных
         * \param [in] enumId                       - имя типа данных, определённого пользователем
         * \param [in] customData                   - описание пользовательского типа данных
         */
        DataType(MainDataType mainDataType, int arraySize = 0, DataType* basicType = nullptr, const std::string& enumId = "", const CustomDataInfo* customData = nullptr);

        /*!
         * \brief Присвоение одного типа данных другому
         * \param [in] other - тип данных, который будет присваиваться
         * \return Тип данных, которому будет присвоено новое значение
         */
        DataType& operator=(const DataType& other);

        /*!
         * \brief Сравнение двух типов данных на равенство
         * \param [in] other - тип данных, с которым производится сравнение
         * \return результат сравнения двух типов данных
         */
        bool operator==(const DataType& other) const;

        /*!
         * \brief Сравнение двух типов данных на неравенство
         * \param [in] other - тип данных, с которым производится сравнение
         * \return результат сравнения двух типов данных
         */
        bool operator!=(const DataType& other) const;

        /*!
         * \brief Сравнение двух типов данных на условие того, что левый операнд меньше правого
         * \param [in] other - тип данных, с которым производится сравнение
         * \return результат сравнения двух типов данных
         */
        bool operator<(const DataType& other) const;

        /*!
         * \brief Конвертация типа данных в строковом представлении в тип данных
         * \param [in] dataTypeStr              - тип данных в строковом представлении
         * \param [in] expressionNeededInfo     - вспомогательная информация для установления пользовательских и перечислимых типов данных
         * \param [out] errorsInfo              - набор выходных ошибок при конвертации строки в тип данных
         * \param [in] isFormalParameter        - признак принадлежности типа данных к формальному параметру функции / метода
         * \param [in] beginCustomData          - пользовательский тип данных, с которого начнется поиск
         * \return отконвертированный тип данных
         */
        static DataType * stringToDataType(const std::string& dataTypeStr, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo, bool isFormalParameter = false, const CustomDataInfo* beginCustomData = nullptr);

        /*!
         * \brief Конвертировать строковое представление основного или пользовательского типа данных в код типа данных
         * \param [in] mainDataTypeWords    - набор основных или пользовательских типов данных в строковых представлениях
         * \param [in] exprNeedInfo         - вспомогательная информация, содержащая информацию о пользовательских и перечислимых типов данных
         * \param [out] enumId              - имя перечислимого типа данных
         * \param [out] customData          - описание пользовательского типа данных
         * \param [in] beginCustomData      - пользовательский тип данных, с которого начнется поиск
         * \return код отконвертированного типа данных
         */
        static MainDataType stringToMainDataType(const std::vector<std::string>& mainDataTypeWords, const ExpressionNeededInfo& exprNeedInfo, std::string& enumId, CustomDataInfo** customData, const CustomDataInfo* beginCustomData = nullptr);

        /*!
         * \brief Конвертация типа данных в строку
         * \param [in] dataType тип данных
         * \return тип данных в строковом представлении
         */
        static const std::string dataTypeToString(const DataType& dataType);

        /*!
         * \brief Конвертация типа данных в строку
         * \return тип данных в строковом представлении
         */
        const std::string toString() const;

        /*!
         * \brief Проверка строки на наличие заданной ошибки
         * \param [in] dataTypeStr      - тип данных в строковом представлении
         * \param [in] errorCode        - код ошибки, на наличие которой будет проверяться заданная строка с типом данных
         */
        static bool checkIfDataTypeStrHasError(const std::string& dataTypeStr, ErrorCode errorCode);

        /*!
         * \brief Проверка совместимости типов данных формального и фактического параметров функции
         * \param [in] srcDType         - тип данных источника
         * \param [in] dstDType         - тип данных приёмника
         * \return Результат проверки на совместимость
         */
        static FUNCCALL_PARAM_COMPABILITY areFuncCompatible(const DataType* srcDType, const DataType* dstDType);

        /*!
         * \brief Установка значения основного типа данных
         * \param[in] mainDataType - значение основного типа данных
         */
        void setMainDataType(const MainDataType& mainDataType);

        /*!
         * \brief Установка значения размера массива
         * \param[in] arraySize - значение размера массива
         */
        void setArraySize(int arraySize);

        /*!
         * \brief Установка значения базового (ссылаемого) типа данных
         * \param[in] basicType - значение базового (ссылаемого) типа данных
         */
        void setBasicType(DataType* basicType);

        /*!
         * \brief Установка значения имени перечислимого типа данных
         * \param[in] enumId - имя перечислимого типа данных
         */
        void setEnumId(const std::string& enumId);

        /*!
         * \brief Установка области видимости типа данных
         * \param [in] customData - область видимости типа данных
         */
        void setCustomData(const CustomDataInfo* customData);

        /*!
         * \brief Получение значения основного типа данных
         * \return Основной тип данных узла типа данных
         */
        MainDataType getMainDataType() const;

        /*!
         * \brief Получение значения размера массива
         * \return Размер массива
         */
        int getArraySize() const;

        /*!
         * \brief Получение значения базового (ссылаемого) типа данных
         * \return тип данных ссылаемого текущего узла типа данных
         */
        const DataType* getBasicType() const;

        /*!
         * \brief Получение имени перечислимого типа данных
         * \return Имя перечислимого типа данных
         */
        const std::string& getEnumId() const;

        /*!
         * \brief Получение области видимости типа данных
         * \return Область видимости типа данных
         */
        const CustomDataInfo* getCustomData() const;
};
