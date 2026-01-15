/**************************************************************************************************************
 * @file exprNeedInfo.h
 * @brief Собрание информации об узле дерева выражения
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <string>
#include <set>

#include "dataType.h"
#include "programCodes.h"

class ExpressionNeededInfo;

/*!
 * \class ExpressionNode
 * \brief Класс узла дерева выражения
 */
class ExpressionNode {
  private:
      DataType* userDefinedDataType;            ///< тип данных, заданный пользователем
      DataType* realDataType;                   ///< реальный тип данных
      int positionInExpression;							///< позиция узла в выражении, записанном в виде строки

  public:
      /*!
       * \brief Конструктор по умолчанию
       */
      ExpressionNode();

      /*!
       * \brief Деструктор
       */
      virtual ~ExpressionNode() = 0;

      /*!
       * \brief Получение типа данных, заданный пользователем
       * \return тип данных, заданный пользователем
       */
      const DataType* getUserDefinedDataType() const;

      /*!
       * \brief Получение реального типа данных
       * \return реальный тип данных узла дерева выражения
       */
      const DataType* getRealDataType() const;

      /*!
       * \brief Получение позиции узла в выражении, записанном в виде строки
       * \return позиция узла в выражении, записанном в виде строки
       */
      int getPositionInExpression() const;

      /*!
       * \brief Получение типа узла дерева выражения
       * \return тип узла дерева выражения
       */
      virtual NodeType getNodeType() const = 0;

      /*!
       * \brief Установка реального типа данных некоторый тип данных
       * \param [in] dataType - тип данных, который присвоит реальный тип данных
       */
      void setRealDataType(const DataType* dataType);

      /*!
       * \brief Установка типа данных, указанного пользователем, некоторый тип данных
       * \param [in] dataType - тип данных, который присвоит реальный тип данных
       */
      void setUserDataType(const DataType* dataType);

      /*!
       * \brief Установка позиции узла в выражении, записанном в виде строки
       * \param [in] positionInExpression - позиция узла в выражении, записанном в виде строки
       */
      void setPositionInExpression(int positionInExpression);

      /*!
       * \brief Конвертация дерева выражения в строку
       * \param [in] shift - строка для сдвига
       */
      const std::string toString(const std::string& shift = "") const;
};

/*!
 * \class ValueExprNode
 * \brief Класс узла-значения дерева выражения
 */
class ValueExprNode : public ExpressionNode {
  private:
      bool isDataType;                                    ///< признак того, что узел является значением-типом данных
      std::string userTypeId;                             ///< имя пользовательского типа данных
      bool isThisPtr;                                     ///< признак того, что значение является указателем this

  public:
      /*!
       * Деструктор
       */
      ~ValueExprNode();

      /*!
       * \brief Конструктор по умолчанию
       */
      ValueExprNode();

      /*!
       * \brief Конструктор, заполняющий информацию об узле-значении
       * \param [in] isDataType - признак принадлежности узла-значения к типу данных
       * \param [in] userTypeId - имя пользовательского типа данных
       * \param [in] isThisPtr  - признак того, что значение является указателем this
       */
      ValueExprNode(bool isDataType, const std::string& userTypeId, bool isThisPtr);

      /*!
       * \brief Получение типа узла дерева выражения
       * \return Тип узла дерева выражения
       */
      virtual NodeType getNodeType() const;

      /*!
       * \brief Получение признака того, что узел является значением-типом данных
       * \return Признак того, что узел является значением-типом данных
       */
      bool checkIfDataType() const;

      /*!
       * \brief Получение имени пользовательского типа данных
       * \return Имя пользовательского типа данных
       */
      const std::string& getUserTypeId() const;

      /*!
       * \brief Получение признака того, что узел является значением-типом данных
       * \return Признак того, что узел является значением-типом данных
       */
      bool checkIfThisPtr() const;
};

/*!
 * \class VarExprNode
 * \brief Класс узла-переменной дерева выражения
 */
class VarExprNode : public ExpressionNode {
  private:
      std::string id;                                     ///< имя области видимости (используется, если узел является значением-областью видимости)

  public:
      /*!
       * Деструктор
       */
      ~VarExprNode();

      /*!
       * \brief Конструктор с установкой имени переменной
       */
      VarExprNode();

      /*!
       * \brief Конструктор с установкой имени переменной
       */
      VarExprNode(const std::string& id);

      /*!
       * \brief Получение типа узла дерева выражения
       * \return тип узла дерева выражения
       */
      virtual NodeType getNodeType() const;

      /*!
       * \brief Получение имени переменной
       * \return имя переменной
       */
      const std::string& getVarId() const;
};

/*!
 * \class OperExprNode
 * \brief Класс узла-операции дерева выражения
 */
class OperExprNode : public ExpressionNode {
  private:
      std::vector<ExpressionNode*> operands;              ///< операнды заданной операции
      std::string exprNodeStr;                            ///< операция в строковом представлении

  public:
      /*!
       * \brief Конструктор по умолчанию
       */
      OperExprNode();

      /*!
       * Деструктор
       */
      virtual ~OperExprNode();

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      virtual void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo) = 0;

      /*!
       * \brief Получение типа узла дерева выражения
       * \return Тип узла дерева выражения
       */
      virtual NodeType getNodeType() const;

      /*!
       * \brief Получение типа операции
       * \return тип операции
       */
      virtual OperType getOperType() const = 0;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      virtual unsigned int getArity() const = 0;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      virtual bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const = 0;

      /*!
       * \brief Получение набора операндов
       * \return Набор операндов
       */
      const std::vector<ExpressionNode*>& getOperands() const;

      /*! \brief Установка набора операндов
       * param [in] operands - набор операндов-узлов дерева выражения
       */
      void setOperands(const std::vector<ExpressionNode*>& operands);


      /*!
       * \brief Установка имени операции
       * \param [in] exprNodeStr - имя операции
       */
      void setExprNodeStr(const std::string& exprNodeStr);

      /*!
       * \brief Получение имени операции
       * \return имя операции
       */
      const std::string& getExprNodeStr() const;
};

/*!
 * \class BinaryArithmeticOperatorNode
 * \brief Класс узла-операции дерева (бинарная арифметическая операция)
 */
class BinaryArithmeticOperatorNode : public OperExprNode {
  private:
      BinArithmOperation subOperType;                     ///< подтип операции данного узла операции

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      BinaryArithmeticOperatorNode(BinArithmOperation subOperType);

      /*!
       * \brief Получение типа операции
       * \return тип операции
       */
      OperType getOperType() const;

      /*!
       * \brief Получение кода операции
       * \return Код операции
       */
      BinArithmOperation getSubOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class UnaryArithmeticOperatorNode
 * \brief Класс узла-операции дерева (унарная арифметическая операция)
 */
class UnaryArithmeticOperatorNode : public OperExprNode {
  private:
      UnArithmOperation subOperType;                      ///< подтип операции данного узла операции

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      UnaryArithmeticOperatorNode(UnArithmOperation subOperType);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение кода операции
       * \return Код операции
       */
      UnArithmOperation getSubOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class BinaryIntArithmeticOperatorNode
 * \brief Класс узла-операции дерева (бинарная целочисленная арифметическая операция)
 */
class BinaryIntArithmeticOperatorNode : public OperExprNode {
  private:

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      BinaryIntArithmeticOperatorNode();

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class UnaryIntArithmeticOperatorNode
 * \brief Класс узла-операции дерева (унарная целочисленная арифметическая операция)
 */
class UnaryIntArithmeticOperatorNode : public OperExprNode {
  private:
      UnIntArithmOperation subOperType;                   ///< подтип операции данного узла операции

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      UnaryIntArithmeticOperatorNode(UnIntArithmOperation subOperType);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение кода операции
       * \return Код операции
       */
      UnIntArithmOperation getSubOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class AssigningOperatorNode
 * \brief Класс узла-операции дерева (операция присваивания)
 */
class AssigningOperatorNode : public OperExprNode {
  private:
      AssignOperation subOperType;                        ///< подтип операции данного узла операции

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      AssigningOperatorNode(AssignOperation subOperType);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение кода операции
       * \return Код операции
       */
      AssignOperation getSubOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class BinBitwiseOperatorNode
 * \brief Класс узла-операции дерева (бинарная побитовая операция)
 */
class BinBitwiseOperatorNode : public OperExprNode {
  private:
      BinBitwiseOperation subOperType;                    ///< подтип операции данного узла операции

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      BinBitwiseOperatorNode(BinBitwiseOperation subOperType);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение кода операции
       * \return Код операции
       */
      BinBitwiseOperation getSubOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class UnBitwiseOperatorNode
 * \brief Класс узла-операции дерева (унарная побитовая операция)
 */
class UnBitwiseOperatorNode : public OperExprNode {
  private:

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       */
      UnBitwiseOperatorNode();

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class BinaryLogicOperatorNode
 * \brief Класс узла-операции дерева (бинарная логическая операция)
 */
class BinaryLogicOperatorNode : public OperExprNode {
  private:
      BinLogicOperation subOperType;                      ///< подтип операции данного узла операции

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      BinaryLogicOperatorNode(BinLogicOperation subOperType);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение кода операции
       * \return Код операции
       */
      BinLogicOperation getSubOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class UnaryLogicOperatorNode
 * \brief Класс узла-операции дерева (унарная логическая операция)
 */
class UnaryLogicOperatorNode : public OperExprNode {
  private:

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       */
      UnaryLogicOperatorNode();

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class ComparisonOperatorNode
 * \brief Класс узла-операции дерева (операция сравнения)
 */
class ComparisonOperatorNode : public OperExprNode {
  private:
      CompareOperation subOperType;                       ///< подтип операции данного узла операции

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       * \param [in] subOperType - Код операции
       */
      ComparisonOperatorNode(CompareOperation subOperType);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение кода операции
       * \return Код операции
       */
      CompareOperation getSubOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class AccessArrElemOperatorNode
 * \brief Класс узла-операции дерева (операция доступа к элементу массива)
 */
class AccessArrElemOperatorNode : public OperExprNode {
  private:

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       */
      AccessArrElemOperatorNode();

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class DereferPointerOperatorNode
 * \brief Класс узла-операции дерева (операция разыменования указателя)
 */
class DereferPointerOperatorNode : public OperExprNode {
  private:

  public:
      /*!
       * \brief Конструктор с заполнением типа операции
       */
      DereferPointerOperatorNode();

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class AccessFieldOperatorNode
 * \brief Класс узла-операции дерева (операция доступа к полю пользовательского типа данных)
 */
class AccessFieldOperatorNode : public OperExprNode {
  private:
      std::string name;                                   ///< имя поля
      bool isPointerAccess;                               ///< признак обращения к полю по указателю

  public:
      /*!
       * \brief Конструктор с заполнением информации узла
       * \param [in] name                 - имя поля
       * \param [in] isPointerAccess      - признак обращения к полю по указателю
       */
      AccessFieldOperatorNode(const std::string& name, bool isPointerAccess);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);

      /*!
       * \brief Получение имени поля
       * \return имя поля
       */
      const std::string& getName() const;

      /*!
       * \brief Получение признака того, что происходит обращению к полю по указателю
       * \return признак обращения к полю по указателю
       */
      bool checkIfPointerAccess() const;
};

/*!
 * \class TypecastOperatorNode
 * \brief Класс узла-операции дерева (операция приведения типа данных)
 */
class TypecastOperatorNode : public OperExprNode {
  private:

  public:
      /*!
       * \brief Конструктор с заполнением информации узла
       */
      TypecastOperatorNode();

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class SizeofOperatorNode
 * \brief Класс узла-операции дерева (операция получения размера типа данных)
 */
class SizeofOperatorNode : public OperExprNode {
  private:

  public:
      /*!
       * \brief Конструктор с заполнением информации узла
       */
      SizeofOperatorNode();

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);
};

/*!
 * \class FuncCallOperatorNode
 * \brief Класс узла-операции дерева (операция вызова функции)
 */
class FuncCallOperatorNode : public OperExprNode {
  private:
      std::string name;                                   ///< имя вызова функции
      int argsCount;                                      ///< количество входных аргументов

  public:
      /*!
       * \brief Конструктор с заполнением информации узла
       * \param [in] name                 - имя функции
       * \param [in] argsCount            - количество входных агрументов
       */
      FuncCallOperatorNode(const std::string& name, int argsCount);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);

      /*!
       * \brief Получение имени вызова функции
       * \return Имя вызова метода
       */
      const std::string& getName() const;
};

/*!
 * \class MethodCallOperatorNode
 * \brief Класс узла-операции дерева (операция вызова метода пользовательского типа данных)
 */
class MethodCallOperatorNode : public OperExprNode {
  private:
      std::string name;                                   ///< имя вызова метода
      bool isPointerAccess;                               ///< признак обращения к полю по указателю
      int argsCount;                                      ///< количество входных аргументов

  public:
      /*!
       * \brief Конструктор с заполнением информации узла
       * \param [in] name                 - имя вызова функции
       * \param [in] isPointerAccess      - признак обращения к полю по указателю
       * \param [in] argsCount            - количество входных агрументов
       */
      MethodCallOperatorNode(const std::string& name, bool isPointerAccess, int argsCount);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);

      /*!
       * \brief Получение признака того, что происходит обращению к методу по указателю
       * \return признак обращения к методу по указателю
       */
      bool checkIfPointerAccess() const;

      /*!
       * \brief Получение имени вызова метода
       * \return Имя вызова метода
       */
      const std::string& getName() const;
};

/*!
 * \class ScopeFuncCallOperatorNode
 * \brief Класс узла-операции дерева (операция вызова статического метода пользовательского типа данных)
 */
class ScopeFuncCallOperatorNode : public OperExprNode {
  private:
      std::string name;                                   ///< имя вызова функции
      bool isGlobal;                                      ///< признак обращения к глобальной области видимости
      int argsCount;                                      ///< количество входных аргументов

  public:
      /*!
       * \brief Конструктор с заполнением информации узла
       * \param [in] name                 - имя вызова функции
       * \param [in] isGlobal             - признак обращения к внутреннему объекта
       * \param [in] argsCount            - количество входных агрументов
       */
      ScopeFuncCallOperatorNode(const std::string& name, bool isGlobal, int argsCount);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);

      /*!
       * \brief Получение имени вызова метода
       * \return Имя вызова метода
       */
      const std::string& getName() const;

      /*!
       * \brief Получение признака обращения к функции в глобальной области видимости
       * \return Признак обращения к функции в глобальной области видимости
       */
      bool checkIfGlobalScope() const;
};

/*!
 * \class ScopeOperatorNode
 * \brief Класс узла-операции дерева (операция вызова статического метода пользовательского типа данных)
 */
class ScopeOperatorNode : public OperExprNode {
  private:
      std::string innerObjectName;                        ///< имя внутренного объекта области видимости
      CustomDataInfo* namespaceInner;                     ///< область видимости, находящиеся внутри области видимости, к которой происходит обращение
      bool isGlobal;                                      ///< признак обращения из глобальной области видимости

  public:
      /*!
       * \brief Конструктор с заполнением информации узла
       * \param [in] innerObjectName  - имя внутренного объекта области видимости
       * \param [in] isGlobal         - признак обращения к внутреннему объекта
       */
      ScopeOperatorNode(const std::string& innerObjectName, bool isGlobal);

      /*!
       * \brief Получение типа операции
       * \return Тип узла дерева выражения
       */
      OperType getOperType() const;

      /*!
       * \brief Получение арности операции
       * \return Арность операции
       */
      unsigned int getArity() const;

      /*!
       * \brief Проверка совместимости типов данных в контексте заданной операции
       * \param [in] first            - первый тип данных
       * \param [in] second           - второй тип данных
       * \return Результат проверки на совместимость
       */
      bool areDTypesCompatible(const ExpressionNode* first = nullptr, const ExpressionNode* second = nullptr) const;

      /*!
       * \brief Вычисление типа данных операции
       * \param [out] errorsInfo - набор ошибок при вычислении типа данных узла дерева выражения
       */
      void calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo);

      /*!
       * \brief Получение имени внутренного объекта области видимости
       * \return Имя внутренного объекта области видимости
       */
      const std::string& getInnerObjectName() const;

      /*!
       * \brief Получение области видимости, находящиеся внутри области видимости, к которой происходит обращение
       * \return Область видимости, находящиеся внутри области видимости, к которой происходит обращение
       */
      const CustomDataInfo* getNamespaceInner() const;

      /*!
       * \brief Получение признака обращения к функции в глобальной области видимости
       * \return Признак обращения к функции в глобальной области видимости
       */
      bool checkIfGlobalScope() const;

      /*!
       * \brief Установка области видимости, находящиеся внутри области видимости, к которой происходит обращение
       * \param [in] namespaceInner - область видимости, находящиеся внутри области видимости, к которой происходит обращение
       */
      void setNamespaceInner(const CustomDataInfo* namespaceInner);
};
