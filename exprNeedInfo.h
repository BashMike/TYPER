/**************************************************************************************************************
 * @file exprNeedInfo.h
 * @brief Описание вспомогательной информации, необходимой для вычисления выражения
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <string>
#include <vector>

#include "dataType.h"
#include "programCodes.h"

/*!
 * \class VariableInfo
 * \brief Информация о переменной
 */
struct VariableInfo {
    bool isCorrect;                                         ///< признак корректности описания
    std::string id;                                         ///< идентификатор переменной
    DataType* dataType;                                     ///< тип данных переменной
    std::string dataTypeStr;                                ///< тип данных переменной в строковом представлении

    bool isStatic;                                          ///< признак статичности (используется у полей классов)
    bool isPredefined;                                      ///< признак наличия значения по умолчанию (используется у формальных параметров функции)

    std::string namespaceStr;                               ///< область видимости в строковом представлении
};

/*!
 * \class FunctionInfo
 * \brief Информация о функции
 */
struct FunctionInfo {
    bool isCorrect;                                                             ///< признак корректности описания
    std::string id;                                                             ///< идентификатор функции

    DataType* returnType;                                                       ///< тип данных возвращаемого значения
    std::string returnTypeStr;                                                  ///< тип данных возвращаемого значения в строковом представлении

    std::vector<VariableInfo*> formalParameters;                                ///< набор формальных параметров функции
    std::vector< std::pair<std::string, bool> > formalParametersStr;            ///< набор формальных параметров функции в строковом представлении

    bool isStatic;                                                              ///< признак статичности метода (используется, если описание является описанием метода пользовательского типа данных)

    std::string namespaceStr;                                                   ///< область видимости в строковом представлении
};

/*!
 * \class CustomDataInfo
 * \brief Информация о пользовательском типе данных
 */
struct CustomDataInfo {
    bool isCorrect;                                         ///< признак корректности описания
    std::string id;                                         ///< идентификатор переменной
    MainDataType type;                                      ///< тип пользовательского типа данных (может быть равен только CLASS, UNION или STRUCT)
    std::vector<VariableInfo*> fields;                      ///< набор полей пользовательского типа данных
    std::vector<FunctionInfo*> methods;                     ///< набор методов пользовательского типа данных

    std::vector<CustomDataInfo*> innerObjects;              ///< внутренние пользовательские типы данных
    bool isInnerObj;                                        ///< признак того, что пользовательский тип данных является внутренним объектом

    std::vector<CustomDataInfo*> parents;                   ///< родительские пользовательские типы данных (пустой набор, если описание является описанием пользовательского типа данных UNION)
    std::vector<std::string> parentsStr;                    ///< родительские пользовательские типы данных в строквом представлении (пустой набор, если описание является описанием пользовательского типа данных UNION)

    std::string namespaceStr;                               ///< область видимости в строковом представлении
};

/*!
 * \class EnumInfo
 * \brief Информация о перечислимом типе данных
 */
struct EnumInfo {
    bool isCorrect;                                         ///< признак корректности описания
    std::string id;                                         ///< идентификатор перечисления
    std::vector<std::string> values;                        ///< набор перечислителей

    std::string namespaceStr;                               ///< область видимости в строковом представлении
};

/*!
 * \class DataType
 * \brief Класс вспомогательной информации для конвертации выражения
 */
class ExpressionNeededInfo {
  private:
      std::vector<VariableInfo*> variablesInfo;             ///< набор описаний переменных
      std::vector<FunctionInfo*> functionsInfo;             ///< набор описаний функций
      std::vector<CustomDataInfo*> customDataInfo;          ///< набор описаний пользовательских типов данных
      std::vector<EnumInfo*> enumsInfo;                     ///< набор описаний перечислимых типов данных
      CustomDataInfo* exprScope;                            ///< имя область видимости выражения

  public:
      /*!
       * \brief Конструктор по умолчанию
       */
      ExpressionNeededInfo();

      /*!
       * \brief Конструктор, заполняющий информацию о всех используемых наборов описаний
       * \param [in] variablesInfo                - набор описаний переменных
       * \param [in] functionsInfo                - набор описаний функций
       * \param [in] customDataInfo               - набор описаний пользовательских типов данных
       * \param [in] enumsInfo                    - набор описаний перечислимых типов данных
       * \param [in] exprScope                    - описание области видимости выражения
       */
      ExpressionNeededInfo(const std::vector<VariableInfo*>& variablesInfo,
                           const std::vector<FunctionInfo*>& functionsInfo,
                           const std::vector<CustomDataInfo*>& customDataInfo,
                           const std::vector<EnumInfo*>& enumsInfo,
                           const CustomDataInfo* exprScope);
      /*!
       * \brief Операция присвоения
       * \param [in] other - набор вспомогательной для конвертации выражения
       */
      ExpressionNeededInfo& operator=(const ExpressionNeededInfo& other);

      /*!
       * \brief Функция анализа вспомогательной информации
       * \param [out] errorsInfo - набор описаний ошибок при анализе вспомогательной информации
       */
      void analyze(std::set<ErrorInfo>& errorsInfo) const;

      /*!
       * \brief Функция анализа всех описаний переменных
       * \param [out] errorsInfo - набор описаний ошибок при анализе вспомогательной информации
       */
      void analyzeVarsInfo(std::set<ErrorInfo>& errorsInfo) const;

      /*!
       * \brief Функция анализа всех описаний функций
       * \param [out] errorsInfo - набор описаний ошибок при анализе вспомогательной информации
       */
      void analyzeFuncsInfo(std::set<ErrorInfo>& errorsInfo) const;

      /*!
       * \brief Функция анализа всех описаний пользовательских типов данных
       * \param [out] errorsInfo - набор описаний ошибок при анализе вспомогательной информации
       */
      void analyzeCustomDataInfo(std::set<ErrorInfo>& errorsInfo) const;

      /*!
       * \brief Функция анализа всех описаний перечислимых типов данных
       * \param [out] errorsInfo - набор описаний ошибок при анализе вспомогательной информации
       */
      void analyzeEnumsInfo(std::set<ErrorInfo>& errorsInfo) const;

      /*!
       * \brief Функция анализа всех описаний вспомогательной информации между собой
       * \param [out] errorsInfo - набор описаний ошибок при анализе вспомогательной информации
       */
      void globalAnalyze(std::set<ErrorInfo>& errorsInfo) const;

      /*!
       * \brief Функция поиска переменной по её имени
       * \param [in] varName - имя искомой переменной
       * \return Описание найденной переменной
       */
      const VariableInfo* findVarInfoByVarName(const std::string& varName) const;

      /*!
       * \brief Поиск описания пользовательского типа данных по имени среди набора пользовательских типов данных
       * \param [in] customDataFullPathStr            - пользовательский тип данных в виде набора слов
       * \param [in] beginCustomData                  - пользовательский тип данных, с которого начнется поиск
       * \return Набор описанний пользовательских типов данных
       */
      const std::vector<CustomDataInfo*> findCustomDataInfo(const std::vector<std::string>& customDataFullPathStr, const CustomDataInfo* beginCustomData = nullptr) const;

      /*!
       * \brief Поиск поля пользовательского типа данных по имени
       * \param [in] customDataInfo                   - описание пользовательского типа данных
       * \param [in] fieldName                        - имя поля
       * \param [in] isStatic                         - признак статичности поля
       * \return Описание найденного поля
       */
      const VariableInfo* findFieldInCustomData(const CustomDataInfo* customDataInfo, const std::string& fieldName, bool isStatic = false) const;

      /*!
       * \brief Поиск родителя пользовательского типа данных по его имени
       * \param [in] customDataInfo                   - описание пользовательского типа данных
       * \param [in] parentName                       - имя родителя пользовательского типа данных
       * \return Описание найденнеого родителя пользовательского типа данных
       */
      const CustomDataInfo* findParentInCustomData(const CustomDataInfo* customDataInfo, const std::string& parentName) const;

      /*!
       * \brief Поиск внутреннего пользовательского типа данных внутри заданного пользовательского типа данных по его имени
       * \param [in] customDataInfo                   - описание пользовательского типа данных
       * \param [in] parentName                       - имя внутреннего пользовательского типа данных
       * \return Описание найденнеого внутреннего пользовательского типа данных
       */
      const CustomDataInfo* findInnerInCustomData(const CustomDataInfo* customDataInfo, const std::string& parentName) const;

      /*!
       * \brief Поиск метода в области видимости пользовательского типа данных по имени
       * \param [in] customDataInfo                   - описание пользовательского типа данных
       * \param [in] methodName                       - имя метода
       * \param [in] isStatic                         - признак получения только статических методов
       * \return Набор найденных описаний методов
       */
      static const std::vector< std::vector<FunctionInfo*> > findAllMethodsInCustomDataArea(const CustomDataInfo* customDataInfo, const std::string& methodName, bool isStatic = false);

      /*!
       * \brief Поиск описания перечислимого типа данных по имени среди набора перечислимых типов данных
       * \param [in] enumName - имя перечислимого типа данных
       * \return Набор найденных описаний перечислимых типов данных
       */
      const EnumInfo* findEnumInfo(const std::string& enumName) const;

      /*!
       * \brief Функция поиска перечислимого типа данных по заданному имени перечислителя
       * \param [in] enumeratorName                   - имя перечислителя
       * \return Набор найденных описаний перечислимых типов данных
       */
      const std::vector<EnumInfo*> findEnumInfoByEnumerName(const std::string& enumeratorName) const;

      /*!
       * \brief Функция поиска описания функции среди данного набора функций
       * \param [in] funcsInfo                        - набор функций
       * \param [in] argumentsDTypes                  - типы данных входных аргументов
       * \param [out] errorsInfo                      - набор найденных описаний ошибок
       * \return Найденное описание функции
       */
      static const FunctionInfo* findFuncInfoByFuncCall(const std::vector<FunctionInfo*>& funcsInfo, const std::vector<DataType*> argumentsDTypes, std::set<ErrorInfo>& errorsInfo);

      /*!
       * \brief Функция проверки принадлежности пользовательского типа данных цепочке родителей другого пользовательского типа данных
       * \param [in] customData                       - пользовательский тип данных
       * \param [in] possibleParent                   - возможный родительский пользовательский тип данных
       * \return Результат проверки
       */
      static bool checkIfCustomDataHasGivenParent(const CustomDataInfo* customData, const CustomDataInfo* possibleParent);

      /*!
       * \brief Получение набора описаний переменных
       * \return Набор описаний переменных
       */
      const std::vector<VariableInfo*>& getVariablesInfo() const;

      /*!
       * \brief Получение набора описаний функций
       * \return Набор описаний функций
       */
      const std::vector<FunctionInfo*>& getFunctionsInfo() const;

      /*!
       * \brief Получение набора описаний пользовательских типов данных
       * \return Набор описаний пользовательских типов данных
       */
      const std::vector<CustomDataInfo*>& getCustomDataInfo() const;

      /*!
       * \brief Получение набора описаний перечислимых типов данных
       * \return Набор описаний перечислимых типов данных
       */
      const std::vector<EnumInfo*>& getEnumsInfo() const;

      /*!
       * \brief Получение имени области видимости выражения
       * \return Описание области видимости выражения
       */
      const CustomDataInfo* getExprScope() const;

      /*!
       * \brief Установка набора описаний переменных
       * \param [in] varsInfo - описания переменных
       */
      void setVariablesInfo(const std::vector<VariableInfo*>& variablesInfo);

      /*!
       * \brief Установка набора описаний функций
       * \param [in] funcsInfo - описания функций
       */
      void setFunctionsInfo(const std::vector<FunctionInfo*>& functionsInfo);

      /*!
       * \brief Установка набора описаний пользовательских типов данных
       * \param [in] customDataInfo - описания пользовательских типов данных
       */
      void setCustomDataInfo(const std::vector<CustomDataInfo*>& customDataInfo);

      /*!
       * \brief Установка набора описаний перечислимых типов данных
       * \param [in] enumsInfo - описания перечислимых типов данных
       */
      void setEnumsInfo(const std::vector<EnumInfo*>& enumsInfo);

      /*!
       * \brief Установка имени области видимости выражения
       * \param [in] exprScope - описание области видимости выражения
       */
      void setExprScope(const CustomDataInfo* exprScope);

      /*!
       * \brief Функция установки вспомогательной информации
       * \param [in] variablesInfo                - набор описаний переменных
       * \param [in] functionsInfo                - набор описаний функций
       * \param [in] customDataInfo               - набор описаний пользовательских типов данных
       * \param [in] enumsInfo                    - набор описаний перечислимых типов данных
       * \param [in] exprScope                    - описание области видимости выражения
       */
      void setInfo(   const std::vector<VariableInfo*>& variablesInfo,
                      const std::vector<FunctionInfo*>& functionsInfo,
                      const std::vector<CustomDataInfo*>& customDataInfo,
                      const std::vector<EnumInfo*>& enumsInfo,
                      const CustomDataInfo* exprScope);

      /*!
       * \brief Функция очистки памяти, выделенной под вспомогательную информацию
       */
      void clear();

      /*!
       * \brief Функция конвертации описания переменной в строку
       * \param [in] varIndex - индекс переменной
       * \return Описание переменной в виде строки
       */
      const std::string varInfoToString(int varIndex) const;

      /*!
       * \brief Функция конвертации описания функции в строку
       * \param [in] funcIndex - индекс функции
       * \return Описание функции в виде строки
       */
      const std::string funcInfoToString(int funcIndex) const;

      /*!
       * \brief Функция конвертации описания пользовательского типа данных в строку
       * \param [in] customDataIndex - индекс пользовательского типа данных
       * \return Описание пользовательского типа данных в виде строки
       */
      const std::string customDataInfoToString(int customDataIndex) const;

      /*!
       * \brief Функция конвертации описания перечисления в строку
       * \param [in] enumIndex - индекс перечисления
       * \return Описание перечисления в виде строки
       */
      const std::string enumInfoToString(int enumIndex) const;

      /*!
       * \brief Функция конвертации описания переменной в строку
       * \param [in] varInfo - описание переменной
       * \return Описание переменной в виде строки
       */
      static const std::string varInfoToString(const VariableInfo* varInfo);

      /*!
       * \brief Функция конвертации описания функции в строку
       * \param [in] funcInfo - описание функции
       * \return Описание функции в виде строки
       */
      static const std::string funcInfoToString(const FunctionInfo* funcInfo);

      /*!
       * \brief Функция конвертации описания пользовательского типа данных в строку
       * \param [in] customDataInfo - описание пользовательского типа данных
       * \return Описание пользовательского типа данных в виде строки
       */
      static const std::string customDataInfoToString(const CustomDataInfo* customDataInfo);

      /*!
       * \brief Функция конвертации описания перечисления в строку
       * \param [in] enumInfo - описание перечисления
       * \return Описание перечисления в виде строки
       */
      static const std::string enumInfoToString(const EnumInfo* enumInfo);
};
