#include "exprNode.h"
#include "additionalFunctions.h"
#include "personalDebugTools.h"
#include "exprNeedInfo.h"

#include <typeinfo>

/// \class ExpressionNode
ExpressionNode::ExpressionNode()
{
    this->realDataType = nullptr;
    this->userDefinedDataType = nullptr;
    this->positionInExpression = 0;
}

ExpressionNode::~ExpressionNode()
{
}

const DataType* ExpressionNode::getUserDefinedDataType() const {
    return this->userDefinedDataType;
}

const DataType* ExpressionNode::getRealDataType() const
{
    return this->realDataType;
}

int ExpressionNode::getPositionInExpression() const
{
    return this->positionInExpression;
}

void ExpressionNode::setRealDataType(const DataType* dataType)
{
    this->realDataType = (DataType*)dataType;
}

void ExpressionNode::setUserDataType(const DataType* dataType)
{
    this->userDefinedDataType = (DataType*)dataType;
}

void ExpressionNode::setPositionInExpression(int positionInExpression)
{
    this->positionInExpression = positionInExpression;
}

const std::string ExpressionNode::toString(const std::string& shift) const
{
    std::string result = "";
    std::string realDataType = "";
    std::string userDefDataType = "";

    if ( this->getRealDataType() != nullptr )
    {
        realDataType = this->getRealDataType()->toString();
    }

    if ( this->getUserDefinedDataType() != nullptr )
    {
        userDefDataType = this->getUserDefinedDataType()->toString();
    }

    if ( this->getNodeType() == NODE_VALUE )
    {
        result += "<" + enumToString( this->getNodeType() ) + ": REAL-(" + realDataType + "), USER-(" + userDefDataType + "), POS: " + std::to_string( this->getPositionInExpression() ) + ">\n";
    }
    else if ( this->getNodeType() == NODE_VAR )
    {
        result += "<" + enumToString( this->getNodeType() ) + ", ID - "+ ((VarExprNode*)this)->getVarId() + ": REAL-(" + realDataType + "), USER-(" + userDefDataType + "), POS: " + std::to_string( this->getPositionInExpression() ) + ">\n";
    }
    else if ( this->getNodeType() == NODE_OPER )
    {
        result += "<" + enumToString( this->getNodeType() ) + ",  - " + std::to_string( ((OperExprNode*)this)->getArity() ) + ": TYPE-(" + enumToString( ((OperExprNode*)this)->getOperType() ) + ", REAL-(" + realDataType + "), USER-(" + userDefDataType + "), POS: " + std::to_string( this->getPositionInExpression() ) + ")>\n";

        for ( const auto& operand : ((OperExprNode*)this)->getOperands() )
        {
            result += shift + " - " + operand->toString(shift + " - ");
        }
    }

    return result;
}

/// \class ValueExprNode
ValueExprNode::ValueExprNode() : ExpressionNode()
{
    this->isDataType = false;
    this->userTypeId = "";
    this->isThisPtr = false;
}

ValueExprNode::ValueExprNode(bool isDataType, const std::string& userTypeId, bool isThisPtr) : ExpressionNode()
{
    this->isDataType = isDataType;
    this->userTypeId = userTypeId;
    this->isThisPtr = isThisPtr;
}

ValueExprNode::~ValueExprNode()
{
    if ( this->getRealDataType() != nullptr )
    {
        delete this->getRealDataType();
    }

    if ( this->getUserDefinedDataType() != nullptr )
    {
        delete this->getUserDefinedDataType();
    }
}

NodeType ValueExprNode::getNodeType() const
{
    return NODE_VALUE;
}

bool ValueExprNode::checkIfDataType() const
{
    return this->isDataType;
}

const std::string& ValueExprNode::getUserTypeId() const
{
    return this->userTypeId;
}

bool ValueExprNode::checkIfThisPtr() const
{
    return this->isThisPtr;
}

/// \class VarExprNode
VarExprNode::VarExprNode() : ExpressionNode()
{
    this->id = "";
}

VarExprNode::VarExprNode(const std::string& id) : ExpressionNode()
{
    this->id = id;
}

VarExprNode::~VarExprNode()
{
    if ( this->getRealDataType() != nullptr )
    {
        delete this->getRealDataType();
    }

    if ( this->getUserDefinedDataType() != nullptr )
    {
        delete this->getUserDefinedDataType();
    }
}

NodeType VarExprNode::getNodeType() const
{
    return NODE_VAR;
}

const std::string& VarExprNode::getVarId() const
{
    return this->id;
}

/// \class OperExprNode
OperExprNode::OperExprNode() : ExpressionNode()
{
    this->operands = std::vector<ExpressionNode*>();
}

OperExprNode::~OperExprNode()
{
    for (int i=0; i<this->getOperands().size(); i++)
    {
        delete this->getOperands()[i];
    }

    if ( this->getRealDataType() != nullptr )
    {
        delete this->getRealDataType();
    }

    if ( this->getUserDefinedDataType() != nullptr )
    {
        delete this->getUserDefinedDataType();
    }
}

NodeType OperExprNode::getNodeType() const
{
    return NODE_OPER;
}

bool OperExprNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    return true;
}

const std::vector<ExpressionNode*>& OperExprNode::getOperands() const
{
    return this->operands;
}

void OperExprNode::setOperands(const std::vector<ExpressionNode*>& operands)
{
    this->operands = operands;
}

void OperExprNode::setExprNodeStr(const std::string& exprNodeStr) {
    this->exprNodeStr = exprNodeStr;
}

const std::string& OperExprNode::getExprNodeStr() const {
    return this->exprNodeStr;
}

/// \class BinaryArithmeticOperatorNode
BinaryArithmeticOperatorNode::BinaryArithmeticOperatorNode(BinArithmOperation subOperType) : OperExprNode()
{
    this->subOperType = subOperType;
}

OperType BinaryArithmeticOperatorNode::getOperType() const
{
    return OPTYPE_BINARITHM;
}

BinArithmOperation BinaryArithmeticOperatorNode::getSubOperType() const
{
    return this->subOperType;
}

unsigned int BinaryArithmeticOperatorNode::getArity() const
{
    return 2;
}

bool BinaryArithmeticOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    return true;
}

void BinaryArithmeticOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    DataType * firstDType = new DataType( firstOper->getRealDataType() );
    DataType * secondDType = new DataType( secondOper->getRealDataType() );

    DataType * resultDType = nullptr;

    bool areOperandsCorrectForOperation = true;

    if ( (firstDType->getMainDataType() == DT_VOID) || (( firstOper->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)firstOper)->checkIfDataType() )) ) // Типы данных не совместимы, если первый тип данных является значением типа данных или void
    {
        delete firstDType;
        delete secondDType;

        areOperandsCorrectForOperation = false;
    }
    else if ( (secondDType->getMainDataType() == DT_VOID) || (( secondOper->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)secondOper)->checkIfDataType() )) ) // Типы данных не совместимы, если второй тип данных является значением типа данных или void
    {
        delete firstDType;
        delete secondDType;

        areOperandsCorrectForOperation = false;
    }

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если первый тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать первый тип данных типом данных, на который ссылается ссылка
    }

    if (secondDType->getMainDataType() == DT_REFERENCE) // Если второй тип данных является ссылкой
    {
        secondDType = (DataType*)secondDType->getBasicType(); // Считать второй тип данных типом данных, на который ссылается ссылка
    }

    if ( (firstDType->getMainDataType() == DT_POINTER || firstDType->getMainDataType() == DT_ARRAY) && (secondDType->getMainDataType() == DT_POINTER || secondDType->getMainDataType() == DT_ARRAY) ) // Сравнить базовые типы операндов, если операнды - указатели или массивы
    {
        areOperandsCorrectForOperation &= (*firstDType->getBasicType() == *secondDType->getBasicType());
    }

    if ( areOperandsCorrectForOperation && ( firstDType->getMainDataType() == DT_ENUM || firstDType->getMainDataType() == DT_BOOL ) ) // Привести первый тип данных к int, если первый тип данных является bool или enum
    {
        delete firstDType;
        firstDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    if ( areOperandsCorrectForOperation && ( secondDType->getMainDataType() == DT_ENUM || secondDType->getMainDataType() == DT_BOOL ) ) // Привести второй тип данных к int, если второй тип данных является bool или enum
    {
        delete secondDType;
        secondDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    if (areOperandsCorrectForOperation)
    {
        // Типы данных совместимы, если...
        if(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_INT) { resultDType = new DataType( DT_INT, 0, nullptr, "", nullptr ); }                                   //... int (* или /) int -> int
        else if(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_FLOAT) { resultDType = new DataType( DT_FLOAT, 0, nullptr, "", nullptr ); }                          //... int (* или /) bool -> float
        else if(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_INT) { resultDType = new DataType( DT_FLOAT, 0, nullptr, "", nullptr ); }                          //... float (* или /) bool -> float
        else if(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_FLOAT) { resultDType = new DataType( DT_FLOAT, 0, nullptr, "", nullptr ); }                        //... float (* или /) bool -> float

        if (resultDType == nullptr)
        {
            DataType* basicType = nullptr;
            if (firstDType->getMainDataType() == DT_POINTER || firstDType->getMainDataType() == DT_ARRAY)
            {
                basicType = new DataType( firstDType->getBasicType() );
            }
            else if (secondDType->getMainDataType() == DT_POINTER || secondDType->getMainDataType() == DT_ARRAY)
            {
                basicType = new DataType( secondDType->getBasicType() );
            }

            switch(this->getSubOperType())
            {
                case OP_PLUS:
                    // Типы данных совместимы, если...
                    if(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_INT) { resultDType = new DataType( firstDType ); }                               //... ptr(T) + int -> ptr(T)
                    else if(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_POINTER) { resultDType = new DataType( secondDType ); }                         //... int + ptr(T) -> ptr(T)
                    else if(firstDType->getMainDataType() == DT_ARRAY && secondDType->getMainDataType() == DT_INT) { resultDType = new DataType( DT_POINTER, 0, basicType, "", nullptr ); }          //... arr(T) + int -> ptr(T)
                    else if(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_ARRAY) { resultDType = new DataType( DT_POINTER, 0, basicType, "", nullptr ); }          //... int + arr(T) -> ptr(T)

                    break;

                case OP_MINUS:
                    // Типы данных совместимы, если...
                    if(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_INT) { resultDType = new DataType( firstDType );}                                //... ptr(T) - int -> ptr(T)
                    else if(firstDType->getMainDataType() == DT_ARRAY && secondDType->getMainDataType() == DT_INT) { resultDType = new DataType( DT_POINTER, 0, basicType, "", nullptr ); }          //... arr(T) - int -> ptr(T)
                    else if(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_POINTER) { resultDType = new DataType( DT_INT, 0, nullptr, "", nullptr ); }          //... ptr(T) - ptr(T) -> int
                    else if(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_ARRAY) { resultDType = new DataType( DT_INT, 0, nullptr, "", nullptr ); }            //... ptr(T) - arr(T) -> int
                    else if(firstDType->getMainDataType() == DT_ARRAY && secondDType->getMainDataType() == DT_POINTER) { resultDType = new DataType( DT_INT, 0, nullptr, "", nullptr ); }            //... arr(T) - ptr(T) -> int
                    else if(firstDType->getMainDataType() == DT_ARRAY && secondDType->getMainDataType() == DT_ARRAY) { resultDType = new DataType( DT_INT, 0, nullptr, "", nullptr ); }              //... arr(T) - arr(T) -> int

                    break;
            }

            if (resultDType != nullptr) {
                if (resultDType->getMainDataType() == DT_POINTER || resultDType->getMainDataType() == DT_ARRAY)
                {
                    if (*resultDType->getBasicType() != *basicType)
                    {
                        delete basicType;
                    }
                }
                else
                {
                    delete basicType;
                }
            }
        }
    }

    if ( resultDType != nullptr ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( resultDType ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class UnaryArithmeticOperatorNode
UnaryArithmeticOperatorNode::UnaryArithmeticOperatorNode(UnArithmOperation subOperType) : OperExprNode()
{
    this->subOperType = subOperType;
}

OperType UnaryArithmeticOperatorNode::getOperType() const
{
    return OPTYPE_UNARITHM;
}

UnArithmOperation UnaryArithmeticOperatorNode::getSubOperType() const
{
    return this->subOperType;
}

unsigned int UnaryArithmeticOperatorNode::getArity() const
{
    return 1;
}

bool UnaryArithmeticOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    return true;
}

void UnaryArithmeticOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];

    DataType * firstDType = new DataType( firstOper->getRealDataType() );
    DataType * resultDType = nullptr;

    bool areOperandsCorrectForOperation = true;

    if ( (firstDType->getMainDataType() == DT_VOID) || (( firstOper->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)firstOper)->checkIfDataType() )) ) // Типы данных не совместимы, если первый тип данных является значением типа данных или void
    {
        delete firstDType;

        areOperandsCorrectForOperation = false;
    }

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если первый тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать первый тип данных типом данных, на который ссылается ссылка
    }

    if ( areOperandsCorrectForOperation && ( firstDType->getMainDataType() == DT_ENUM || firstDType->getMainDataType() == DT_BOOL ) ) // Привести первый тип данных к int, если первый тип данных является bool или enum
    {
        delete firstDType;
        firstDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    if (areOperandsCorrectForOperation)
    {
        // Типы данных совместимы, если...
        if(firstDType->getMainDataType() == DT_INT) { resultDType = new DataType( DT_INT, 0, nullptr, "", nullptr ); }                                   //... int (* или /) int -> int
        else if(firstDType->getMainDataType() == DT_FLOAT) { resultDType = new DataType( DT_FLOAT, 0, nullptr, "", nullptr ); }                        //... float (* или /) bool -> float

        if (resultDType == nullptr)
        {
            DataType* basicType = nullptr;
            if (firstDType->getMainDataType() == DT_POINTER || firstDType->getMainDataType() == DT_ARRAY)
            {
                basicType = new DataType( firstDType->getBasicType() );
            }

            switch(this->getSubOperType())
            {
                case OP_UPLUS:
                    // Типы данных совместимы, если...
                    if(firstDType->getMainDataType() == DT_POINTER) { resultDType = new DataType( firstDType ); }                               //... ptr(T) + int -> ptr(T)
                    else if(firstDType->getMainDataType() == DT_ARRAY) { resultDType = new DataType( DT_POINTER, 0, basicType, "", nullptr ); }          //... arr(T) + int -> ptr(T)

                    break;
            }

            if (resultDType != nullptr) {
                if (resultDType->getMainDataType() == DT_POINTER || resultDType->getMainDataType() == DT_ARRAY)
                {
                    if (*resultDType->getBasicType() != *basicType)
                    {
                        delete basicType;
                    }
                }
                else
                {
                    delete basicType;
                }
            }
        }
    }

    if ( resultDType != nullptr ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( resultDType ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType } } ) );
    }
}

/// \class BinaryIntArithmeticOperatorNode
BinaryIntArithmeticOperatorNode::BinaryIntArithmeticOperatorNode() : OperExprNode()
{
}

OperType BinaryIntArithmeticOperatorNode::getOperType() const
{
    return OPTYPE_INT_BINARITHM;
}

unsigned int BinaryIntArithmeticOperatorNode::getArity() const
{
    return 2;
}

bool BinaryIntArithmeticOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = new DataType( (DataType*)first->getRealDataType() );
    DataType* secondDType = new DataType( (DataType*)second->getRealDataType() );

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если первый тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать первый тип данных типом данных, на который ссылается ссылка
    }

    if (firstDType->getMainDataType() == DT_ENUM || firstDType->getMainDataType() == DT_BOOL) // Привести первый тип данных к int, если первый тип данных является bool или enum
    {
        delete firstDType;
        firstDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    if (secondDType->getMainDataType() == DT_REFERENCE) // Если второй тип данных является ссылкой
    {
        secondDType = (DataType*)secondDType->getBasicType(); // Считать второй тип данных типом данных, на который ссылается ссылка
    }

    if (secondDType->getMainDataType() == DT_ENUM || secondDType->getMainDataType() == DT_BOOL) // Привести второй тип данных к int, если второй тип данных является bool или enum
    {
        delete secondDType;
        secondDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    bool isFirstDTypeInt = ( firstDType->getMainDataType() == DT_INT ); // Признак того, что первый тип данных является int
    bool isFirstDTypeNotValueDType = !( first->getNodeType() == NODE_VALUE && ((ValueExprNode*)first)->checkIfDataType() ); // Тип данных не совместим с операцией, если тип данных является значением типом данных

    bool isSecondDTypeInt = ( secondDType->getMainDataType() == DT_INT ); // Признак того, что первый тип данных является int
    bool isSecondDTypeNotValueDType = !( second->getNodeType() == NODE_VALUE && ((ValueExprNode*)second)->checkIfDataType() ); // Тип данных не совместим с операцией, если тип данных является значением типом данных

    bool areDTypesInt = ( isFirstDTypeInt && isSecondDTypeInt ); // Типы данных совместимы, если они оба являются int
    bool areDTypesNotValueDType = ( isFirstDTypeNotValueDType && isSecondDTypeNotValueDType ); // Типы данных совместимы, если они не являются значением типов данных

    delete firstDType;
    delete secondDType;

    return ( areDTypesInt && areDTypesNotValueDType );
}

void BinaryIntArithmeticOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    if ( BinaryIntArithmeticOperatorNode().areDTypesCompatible( firstOper, secondOper ) ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( DT_INT, 0, nullptr, "", nullptr ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class UnaryIntArithmeticOperatorNode
UnaryIntArithmeticOperatorNode::UnaryIntArithmeticOperatorNode(UnIntArithmOperation subOperType) : OperExprNode()
{
    this->subOperType = subOperType;
}

OperType UnaryIntArithmeticOperatorNode::getOperType() const
{
    return OPTYPE_INT_UNARITHM;
}

UnIntArithmOperation UnaryIntArithmeticOperatorNode::getSubOperType() const
{
    return this->subOperType;
}

unsigned int UnaryIntArithmeticOperatorNode::getArity() const
{
    return 1;
}

bool UnaryIntArithmeticOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const {
    DataType* firstDType = new DataType( (DataType*)first->getRealDataType() );

    if (firstDType->getMainDataType() == DT_REFERENCE) { // Тип данных не совместим с данной операцией, если тип данных не является ссылкой
        firstDType = (DataType*)firstDType->getBasicType(); // Считать тип данных типом данных, на который ссылается ссылка

        bool isDTypeInt = ( firstDType->getMainDataType() == DT_INT ); // Тип данных совместим с операцией, если тип данных является int
        bool isDTypePtr = ( firstDType->getMainDataType() == DT_POINTER ); // Тип данных совместим с операцией, если тип данных является указателем

        bool isNotDTypeVoidPtr = true;
        if (isDTypePtr) {
            isNotDTypeVoidPtr = ( firstDType->getBasicType()->getMainDataType() != DT_VOID );
        }

        bool isDTypeNotValueDType = !( first->getNodeType() == NODE_VALUE && ((ValueExprNode*)first)->checkIfDataType() ); // Тип данных не совместим с операцией, если тип данных является значением типом данных

        delete firstDType;

        return ( ( isDTypeInt || isDTypePtr ) && isDTypeNotValueDType && isNotDTypeVoidPtr );
    }
    else {
        delete firstDType;

        return false;
    }
}

void UnaryIntArithmeticOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];

    if ( UnaryIntArithmeticOperatorNode(this->getSubOperType()).areDTypesCompatible( firstOper ) ) // Если тип данных операндов совместим в контексте заданной операции
    {
        DataType* resultDType = new DataType( firstOper->getRealDataType() ); // Скопировать тип данных операнда

        if ( this->getSubOperType() == OP_INC_POST || this->getSubOperType() == OP_DEC_POST ) // Принять скопированный тип данных за его базовый, если операция является постфиксной
        {
            resultDType = (DataType*)resultDType->getBasicType();
        }

        this->setRealDataType( resultDType ); // Считать результатом скопированный тип данных
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr = firstOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType } } ) );
    }
}

/// \class AssigningOperatorNode
AssigningOperatorNode::AssigningOperatorNode(AssignOperation subOperType) : OperExprNode()
{
    this->subOperType = subOperType;
}

OperType AssigningOperatorNode::getOperType() const
{
    return OPTYPE_ASSIGN;
}

AssignOperation AssigningOperatorNode::getSubOperType() const
{
    return this->subOperType;
}

unsigned int AssigningOperatorNode::getArity() const
{
    return 2;
}

bool AssigningOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = (DataType*)first->getRealDataType();
    DataType* secondDType = (DataType*)second->getRealDataType();

    if (firstDType->getMainDataType() != DT_REFERENCE)
    {
        return false;
    }

    firstDType = (DataType*)firstDType->getBasicType();

    if (secondDType->getMainDataType() == DT_REFERENCE)
    {
        secondDType = (DataType*)secondDType->getBasicType();
    }

    bool isFirstDType = ( first->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)first)->checkIfDataType() );
    bool isSecondDType = ( second->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)second)->checkIfDataType() );

    if ( isFirstDType || isSecondDType ) // Типы данных не совместимы, если первый тип данных или второй тип данных является значением типа данных
    {
        return false;
    }

    std::vector<bool> signsOfCompability; // Признаки совместимости типов данных

    // Проверить, являются ли первый тип данных указателем, второй тип данных указателем или массивом и имеют ли они одинаковые базовые типы данных
    bool isFirstPointer = (firstDType->getMainDataType() == DT_POINTER);
    bool isSecondPointerOrArray = (secondDType->getMainDataType() == DT_POINTER) || (secondDType->getMainDataType() == DT_ARRAY);
    bool haveDTypesSameBasicTypes = false;
    bool isAssignPtrOrArrayToVoidPtr = false;

    if (isFirstPointer && isSecondPointerOrArray) {
        haveDTypesSameBasicTypes = ( *firstDType->getBasicType() == *secondDType->getBasicType() );

        if (firstDType->getBasicType()->getMainDataType() == DT_VOID) {
            isAssignPtrOrArrayToVoidPtr = true;
        }
    }

    // Проверить, являются ли первый тип данных и второй тип данных одинаковым перечислительным типом данных
    bool areSameEnums = ( (firstDType->getMainDataType() == DT_ENUM && (*firstDType == *secondDType)) );

    switch( this->getSubOperType() ) // Составление признаков совместимости взависимости от конкретно операции
    {
        case OP_ASSIGN:
            // Типы данных совместимы, если...
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_BOOL);            //... первый - bool, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_INT);             //... первый - bool, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_ENUM);            //... первый - bool, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_FLOAT);           //... первый - bool, второй - float

            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_BOOL);             //... первый - int, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_INT);              //... первый - int, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_ENUM);             //... первый - int, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_FLOAT);            //... первый - int, второй - float

            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_BOOL);           //... первый - float, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_INT);            //... первый - float, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_ENUM);           //... первый - float, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_FLOAT);          //... первый - float, второй - float

            signsOfCompability.push_back( haveDTypesSameBasicTypes ); //... первый - указатель, второй - указатель или массив, причём базовые типы первого и второго совпадают
            signsOfCompability.push_back( isAssignPtrOrArrayToVoidPtr ); //... первый и второй - одинаковые перечислительные типы данных
            signsOfCompability.push_back( areSameEnums ); //... первый и второй - одинаковые перечислительные типы данных

            break;

        case OP_ASGNPLUS:
        case OP_ASGNMINUS:
            // Типы данных совместимы, если...
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_BOOL);            //... первый - bool, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_INT);             //... первый - bool, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_ENUM);            //... первый - bool, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_FLOAT);           //... первый - bool, второй - float

            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_BOOL);             //... первый - int, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_INT);              //... первый - int, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_ENUM);             //... первый - int, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_FLOAT);            //... первый - int, второй - float

            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_BOOL);           //... первый - float, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_INT);            //... первый - float, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_ENUM);           //... первый - float, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_FLOAT);          //... первый - float, второй - float

            signsOfCompability.push_back(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_BOOL);         //... первый - pointer, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_INT);          //... первый - pointer, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_ENUM);         //... первый - pointer, второй - enum

            break;

        case OP_ASGNMULT:
        case OP_ASGNDIV:
            // Типы данных совместимы, если...
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_BOOL);            //... первый - bool, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_INT);             //... первый - bool, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_ENUM);            //... первый - bool, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_FLOAT);           //... первый - bool, второй - float

            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_BOOL);             //... первый - int, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_INT);              //... первый - int, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_ENUM);             //... первый - int, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_FLOAT);            //... первый - int, второй - float

            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_BOOL);           //... первый - float, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_INT);            //... первый - float, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_ENUM);           //... первый - float, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_FLOAT);          //... первый - float, второй - float

            break;

        case OP_ASGNMOD:
        case OP_ASGNBITAND:
        case OP_ASGNBITOR:
        case OP_ASGNBITXOR:
        case OP_ASGNBITSHL:
        case OP_ASGNBITSHR:
            // Типы данных совместимы, если...
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_BOOL);            //... первый - bool, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_INT);             //... первый - bool, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() == DT_ENUM);            //... первый - bool, второй - enum
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_BOOL);             //... первый - int, второй - bool
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_INT);              //... первый - int, второй - int
            signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_ENUM);             //... первый - int, второй - enum

            break;
    }

    bool areTwoDTypesCompatible = false;

    for (const auto& signOfCompability : signsOfCompability)
    {
        areTwoDTypesCompatible |= signOfCompability;
    }

    return ( areTwoDTypesCompatible );
}

void AssigningOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    if ( AssigningOperatorNode(this->getSubOperType()).areDTypesCompatible( firstOper, secondOper ) ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( firstOper->getRealDataType() ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class BinBitwiseOperatorNode
BinBitwiseOperatorNode::BinBitwiseOperatorNode(BinBitwiseOperation subOperType) : OperExprNode()
{
    this->subOperType = subOperType;
}

OperType BinBitwiseOperatorNode::getOperType() const
{
    return OPTYPE_BINBITWISE;
}

BinBitwiseOperation BinBitwiseOperatorNode::getSubOperType() const
{
    return this->subOperType;
}

unsigned int BinBitwiseOperatorNode::getArity() const
{
    return 2;
}

bool BinBitwiseOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = new DataType( (DataType*)first->getRealDataType() );
    DataType* secondDType = new DataType( (DataType*)second->getRealDataType() );

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если первый тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать первый тип данных типом данных, на который ссылается ссылка
    }

    if (firstDType->getMainDataType() == DT_ENUM || firstDType->getMainDataType() == DT_BOOL) // Привести первый тип данных к int, если первый тип данных является bool или enum
    {
        delete firstDType;
        firstDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    if (secondDType->getMainDataType() == DT_REFERENCE) // Если второй тип данных является ссылкой
    {
        secondDType = (DataType*)secondDType->getBasicType(); // Считать второй тип данных типом данных, на который ссылается ссылка
    }

    if (secondDType->getMainDataType() == DT_ENUM || secondDType->getMainDataType() == DT_BOOL) // Привести второй тип данных к int, если второй тип данных является bool или enum
    {
        delete secondDType;
        secondDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    bool isFirstDTypeInt = ( firstDType->getMainDataType() == DT_INT ); // Признак того, что первый тип данных является int
    bool isFirstDTypeNotValueDType = !( first->getNodeType() == NODE_VALUE && ((ValueExprNode*)first)->checkIfDataType() ); // Тип данных не совместим с операцией, если тип данных является значением типом данных

    bool isSecondDTypeInt = ( secondDType->getMainDataType() == DT_INT ); // Признак того, что первый тип данных является int
    bool isSecondDTypeNotValueDType = !( second->getNodeType() == NODE_VALUE && ((ValueExprNode*)second)->checkIfDataType() ); // Тип данных не совместим с операцией, если тип данных является значением типом данных

    bool areDTypesInt = ( isFirstDTypeInt && isSecondDTypeInt ); // Типы данных совместимы, если они оба являются int
    bool areDTypesNotValueDType = ( isFirstDTypeNotValueDType && isSecondDTypeNotValueDType ); // Типы данных совместимы, если они не являются значением типов данных

    delete firstDType;
    delete secondDType;

    return ( areDTypesInt && areDTypesNotValueDType );
}

void BinBitwiseOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    if ( BinBitwiseOperatorNode(OP_BITAND).areDTypesCompatible( firstOper, secondOper ) ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( DT_INT, 0, nullptr, "", nullptr ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class UnBitwiseOperatorNode
UnBitwiseOperatorNode::UnBitwiseOperatorNode() : OperExprNode()
{
}

OperType UnBitwiseOperatorNode::getOperType() const
{
    return OPTYPE_UNBITWISE;
}

unsigned int UnBitwiseOperatorNode::getArity() const
{
    return 1;
}

bool UnBitwiseOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = new DataType( (DataType*)first->getRealDataType() );

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать тип данных типом данных, на который ссылается ссылка
    }

    if (firstDType->getMainDataType() == DT_ENUM || firstDType->getMainDataType() == DT_BOOL) // Привести тип данных к int, если тип данных является bool или enum
    {
        delete firstDType;
        firstDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    bool isDTypeInt = ( firstDType->getMainDataType() == DT_INT ); // Тип данных совместим с операцией, если тип данных является int
    bool isDTypeNotValueDType = !( first->getNodeType() == NODE_VALUE && ((ValueExprNode*)first)->checkIfDataType() ); // Тип данных не совместим с операцией, если тип данных является значением типом данных

    delete firstDType;

    return ( isDTypeInt && isDTypeNotValueDType );
}

void UnBitwiseOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];

    if ( UnBitwiseOperatorNode().areDTypesCompatible( firstOper ) ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( DT_INT, 0, nullptr, "", nullptr ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr = firstOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType } } ) );
    }
}

/// \class BinaryLogicOperatorNode
BinaryLogicOperatorNode::BinaryLogicOperatorNode(BinLogicOperation subOperType) : OperExprNode()
{
    this->subOperType = subOperType;
}

OperType BinaryLogicOperatorNode::getOperType() const
{
    return OPTYPE_BINLOGIC;
}

BinLogicOperation BinaryLogicOperatorNode::getSubOperType() const
{
    return this->subOperType;
}

unsigned int BinaryLogicOperatorNode::getArity() const
{
    return 2;
}

bool BinaryLogicOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    bool isFirstDTypeNotVoid = ( first->getRealDataType()->getMainDataType() != DT_VOID ); // Признак того, что первый тип данных не является void
    bool isFirstDTypeNotValueDType = !( first->getNodeType() == NODE_VALUE && ((ValueExprNode*)first)->checkIfDataType() ); // Признак того, что первый тип данных не является значением типа данных

    bool isSecondDTypeNotVoid = ( second->getRealDataType()->getMainDataType() != DT_VOID ); // Признак того, что второй тип данных не является void
    bool isSecondDTypeNotValueDType = !( second->getNodeType() == NODE_VALUE && ((ValueExprNode*)second)->checkIfDataType() ); // Признак того, что второй тип данных не является значением типа данных

    bool areDTypesNotVoid = ( isFirstDTypeNotVoid && isSecondDTypeNotVoid ); // Типы данных совместимы, если они оба не являются void
    bool areDTypesNotValuesDType = ( isFirstDTypeNotValueDType && isSecondDTypeNotValueDType ); // Типы данных совместимы, если они оба не являются значениями типа данных

    return ( areDTypesNotVoid && areDTypesNotValuesDType );
}

void BinaryLogicOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    if ( BinaryLogicOperatorNode(OP_LOGAND).areDTypesCompatible( firstOper, secondOper ) ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( DT_BOOL, 0, nullptr, "", nullptr ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class UnaryLogicOperatorNode
UnaryLogicOperatorNode::UnaryLogicOperatorNode() : OperExprNode()
{
}

OperType UnaryLogicOperatorNode::getOperType() const
{
    return OPTYPE_UNLOGIC;
}

unsigned int UnaryLogicOperatorNode::getArity() const
{
    return 1;
}

bool UnaryLogicOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = (DataType*)first->getRealDataType();

    bool isDTypeNotVoid = ( firstDType->getMainDataType() != DT_VOID ); // Тип данных совместим с операцией, если тип данных не является void
    bool isDTypeNotValueDType = !( first->getNodeType() == NODE_VALUE && ((ValueExprNode*)first)->checkIfDataType() ); // Тип данных не совместим с операцией, если тип данных является значением типом данных

    return ( isDTypeNotVoid && isDTypeNotValueDType );
}

void UnaryLogicOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];

    if ( UnaryLogicOperatorNode().areDTypesCompatible( firstOper ) ) // Если тип данных операндов совместим в контексте заданной операции
    {
        this->setRealDataType( new DataType( DT_BOOL, 0, nullptr, "", nullptr ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr = firstOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType } } ) );
    }
}

/// \class ComparisonOperatorNode
ComparisonOperatorNode::ComparisonOperatorNode(CompareOperation subOperType) : OperExprNode()
{
    this->subOperType = subOperType;
}

OperType ComparisonOperatorNode::getOperType() const
{
    return OPTYPE_COMPARE;
}

CompareOperation ComparisonOperatorNode::getSubOperType() const
{
    return this->subOperType;
}

unsigned int ComparisonOperatorNode::getArity() const
{
    return 2;
}

bool ComparisonOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = new DataType( (DataType*)first->getRealDataType() );
    DataType* secondDType = new DataType( (DataType*)second->getRealDataType() );

    bool isFirstDType = ( first->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)first)->checkIfDataType() );
    bool isSecondDType = ( second->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)second)->checkIfDataType() );

    if ( isFirstDType || isSecondDType ) // Типы данных не совместимы, если первый тип данных или второй тип данных является значением типа данных
    {
        delete firstDType;
        delete secondDType;

        return false;
    }

    if ( first->getRealDataType()->getMainDataType() == DT_VOID || second->getRealDataType()->getMainDataType() == DT_VOID ) // Типы данных не совместимы, если первый тип данных или второй тип данных является void
    {
        delete firstDType;
        delete secondDType;

        return false;
    }

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если первый тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать первый тип данных типом данных, на который ссылается ссылка
    }

    if (firstDType->getMainDataType() == DT_ENUM || firstDType->getMainDataType() == DT_BOOL || firstDType->getMainDataType() == DT_INT) // Привести первый тип данных к int, если левый тип данных является bool, enum или int
    {
        delete firstDType;
        firstDType = new DataType( DT_FLOAT, 0, nullptr, "", nullptr );
    }

    if (secondDType->getMainDataType() == DT_REFERENCE) // Если второй тип данных является ссылкой
    {
        secondDType = (DataType*)secondDType->getBasicType(); // Считать второй тип данных типом данных, на который ссылается ссылка
    }

    if (secondDType->getMainDataType() == DT_ENUM || secondDType->getMainDataType() == DT_BOOL || secondDType->getMainDataType() == DT_INT) // Привести второй тип данных к int, если правый тип данных является bool, enum или int
    {
        delete secondDType;
        secondDType = new DataType( DT_FLOAT, 0, nullptr, "", nullptr );
    }

    if (firstDType->getBasicType() != nullptr && secondDType->getBasicType() != nullptr) // Если типы данных имеют базовые типы
    {
        if ( firstDType->getBasicType()->getMainDataType() == DT_VOID ) // Если первый тип данных является указателем на void
        {
            // Считать базовым тип первого типа данных базовый тип второго типа данных
            delete firstDType;
            firstDType = new DataType(DT_POINTER, 0, nullptr, "", nullptr);
            firstDType->setBasicType( new DataType( secondDType->getBasicType() ) );
        }
        else if ( secondDType->getBasicType()->getMainDataType() == DT_VOID ) // Если второй тип данных является указателем на void
        {
            // Считать базовым тип второго типа данных базовый тип первого типа данных
            delete secondDType;
            secondDType = new DataType(DT_POINTER, 0, nullptr, "", nullptr);
            secondDType->setBasicType( new DataType( firstDType->getBasicType() ) );
        }

        // Считать, что типы данных совместимы, если равны их базовые типы
        DataType* firstBasicType = (DataType*)firstDType->getBasicType();
        DataType* secondBasicType = (DataType*)secondDType->getBasicType();

        return ( *firstBasicType == *secondBasicType );
    }

    std::vector<bool> signsOfCompability; // Признаки совместимости типов данных

    // Типы данных совместимы, если...
    signsOfCompability.push_back(*firstDType == *secondDType); //... они равны

    bool areTwoDTypesCompatible = false;

    for (const auto& signOfCompability : signsOfCompability)
    {
        areTwoDTypesCompatible |= signOfCompability;
    }

    delete firstDType;
    delete secondDType;

    return ( areTwoDTypesCompatible );
}

void ComparisonOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    if ( ComparisonOperatorNode(OP_CMPEQU).areDTypesCompatible( firstOper, secondOper ) ) // Если типы данных операндов совместимы
    {
        this->setRealDataType( new DataType( DT_BOOL, 0, nullptr, "", nullptr ) ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class AccessArrElemOperatorNode
AccessArrElemOperatorNode::AccessArrElemOperatorNode() : OperExprNode()
{
}

OperType AccessArrElemOperatorNode::getOperType() const
{
    return OPTYPE_ARRAYACCESS;
}

unsigned int AccessArrElemOperatorNode::getArity() const
{
    return 2;
}

bool AccessArrElemOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = new DataType( (DataType*)first->getRealDataType() );
    DataType* secondDType = new DataType( (DataType*)second->getRealDataType() );

    bool isFirstDType = ( first->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)first)->checkIfDataType() );
    bool isSecondDType = ( second->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)second)->checkIfDataType() );

    if ( isFirstDType || isSecondDType ) // Типы данных не совместимы, если первый тип данных или второй тип данных является значением типа данных
    {
        delete firstDType;
        delete secondDType;

        return false;
    }

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если первый тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать первый тип данных типом данных, на который ссылается ссылка
    }

    if (firstDType->getMainDataType() == DT_ENUM || firstDType->getMainDataType() == DT_BOOL) // Привести первый тип данных к int, если левый тип данных является bool или enum
    {
        delete firstDType;
        firstDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    if (secondDType->getMainDataType() == DT_REFERENCE) // Если второй тип данных является ссылкой
    {
        secondDType = (DataType*)secondDType->getBasicType(); // Считать второй тип данных типом данных, на который ссылается ссылка
    }

    if (secondDType->getMainDataType() == DT_ENUM || secondDType->getMainDataType() == DT_BOOL) // Привести второй тип данных к int, если правый тип данных является bool или enum
    {
        delete secondDType;
        secondDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    std::vector<bool> signsOfCompability; // Признаки совместимости типов данных

    // Типы данных совместимы, если...
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_ARRAY);            //... первый - int, второй - array
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_ARRAY && secondDType->getMainDataType() == DT_INT);            //... первый - array, второй - int
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_POINTER);            //... первый - int, второй - pointer
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_INT);            //... первый - pointer, второй - int

    bool areTwoDTypesCompatible = false;

    for (const auto& signOfCompability : signsOfCompability)
    {
        areTwoDTypesCompatible |= signOfCompability;
    }

    delete firstDType;
    delete secondDType;

    return ( areTwoDTypesCompatible );
}

void AccessArrElemOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    DataType* resultDType;

    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    if ( AccessArrElemOperatorNode().areDTypesCompatible( firstOper, secondOper ) ) // Если типы данных операндов совместимы
    {
        // Считать результатом тип данных базового типа массива...
        //... Определить, какой из операндов является массивом
        if ( (firstOper->getRealDataType()->getMainDataType() == DT_ARRAY || firstOper->getRealDataType()->getMainDataType() == DT_POINTER) )
        {
            resultDType = (DataType*)firstOper->getRealDataType();
        }
        else
        {
            resultDType = (DataType*)secondOper->getRealDataType();
        }

        //... Взять базовый тип массива
        resultDType = (DataType*)resultDType->getBasicType();

        if (resultDType == nullptr || resultDType->getMainDataType() != DT_ARRAY) //... Создать ссылку на базовый тип, если базовый тип массива не является массивом или указателем
        {
            resultDType = new DataType(DT_REFERENCE, 0, resultDType, "", nullptr);
        }

        this->setRealDataType( new DataType( resultDType ) );
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class DereferPointerOperatorNode
DereferPointerOperatorNode::DereferPointerOperatorNode() : OperExprNode()
{
}

OperType DereferPointerOperatorNode::getOperType() const
{
    return OPTYPE_DEREFERPTR;
}

unsigned int DereferPointerOperatorNode::getArity() const
{
    return 1;
}

bool DereferPointerOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    return true;
}

void DereferPointerOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    DataType* resultDType = nullptr; // Результирующий тип данных
    DataType* operandDType = (DataType*)this->getOperands()[0]->getRealDataType(); // Тип данных операнда
    std::string firstDTypeStr = operandDType->toString();

    bool isCalcSuccessful = true; // Признак успешности вычисления типа данных операции

    if ( operandDType->getMainDataType() == DT_REFERENCE ) {
        operandDType = (DataType*)operandDType->getBasicType();
    }

    if ( ( operandDType->getMainDataType() == DT_POINTER && operandDType->getBasicType()->getMainDataType() != DT_VOID ) || operandDType->getMainDataType() == DT_ARRAY ) // Если операнд является указателем или массивом
    {
        operandDType = new DataType( (DataType*)operandDType->getBasicType() ); // Получить базовый тип операнда

        // Создать ссылку на базовый тип операнда
        if ( operandDType->getMainDataType() != DT_ARRAY ) {
            operandDType = new DataType(DT_REFERENCE, 0, operandDType, "", nullptr);
        }

        resultDType = operandDType;
    }
    else
    {
        bool checkIfFirstValueDType = ( this->getOperands()[0]->getNodeType() == NODE_VALUE && ((ValueExprNode*)this->getOperands()[0])->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType } } ) );

        isCalcSuccessful = false;
    }

    if ( isCalcSuccessful ) {
        this->setRealDataType( resultDType );
    }
}

/// \class TypecastOperatorNode
TypecastOperatorNode::TypecastOperatorNode() : OperExprNode()
{
}

OperType TypecastOperatorNode::getOperType() const
{
    return OPTYPE_TYPECAST;
}

unsigned int TypecastOperatorNode::getArity() const
{
    return 2;
}

bool TypecastOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const
{
    DataType* firstDType = new DataType( (DataType*)first->getRealDataType() );
    DataType* secondDType = new DataType( (DataType*)second->getRealDataType() );

    if ( ( first->getNodeType() != NODE_VALUE ) || !( ((ValueExprNode*)first)->checkIfDataType() ) ) // Типы данных не совместимы, если первый тип данных не является значением типа данных
    {
        delete firstDType;
        delete secondDType;

        return false;
    }

    if ( firstDType->getMainDataType() == DT_ARRAY ) {
        delete firstDType;
        delete secondDType;

        return false;
    }

    if ( ( second->getNodeType() == NODE_VALUE ) && ( ((ValueExprNode*)second)->checkIfDataType() ) ) // Типы данных не совместимы, если второй тип данных является значением типа данных
    {
        delete firstDType;
        delete secondDType;

        return false;
    }

    if (firstDType->getMainDataType() == DT_REFERENCE) // Если второй тип данных является ссылкой
    {
        firstDType = (DataType*)firstDType->getBasicType(); // Считать второй тип данных типом данных, на который ссылается ссылка
    }

    if (secondDType->getMainDataType() == DT_REFERENCE) // Если второй тип данных является ссылкой
    {
        secondDType = (DataType*)secondDType->getBasicType(); // Считать второй тип данных типом данных, на который ссылается ссылка
    }

    if (secondDType->getMainDataType() == DT_ENUM || secondDType->getMainDataType() == DT_BOOL) // Привести второй тип данных к int, если второй тип данных является bool или enum
    {
        delete secondDType;
        secondDType = new DataType( DT_INT, 0, nullptr, "", nullptr );
    }

    std::vector<bool> signsOfCompability; // Признаки совместимости типов данных

    // Типы данных совместимы, если...
    signsOfCompability.push_back(*firstDType == *secondDType);                                                                      //... они равны
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_VOID);                                                         //... первый - void
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_BOOL && secondDType->getMainDataType() != DT_VOID);            //... первый - bool, второй - не void
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_FLOAT);            //... первый - int, второй - float
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_POINTER);          //... первый - int, второй - pointer
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_INT && secondDType->getMainDataType() == DT_ARRAY);            //... первый - int, второй - array
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_FLOAT && secondDType->getMainDataType() == DT_INT);            //... первый - float, второй - int
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_ENUM && secondDType->getMainDataType() == DT_INT);             //... первый - enum, второй - int
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_ENUM && secondDType->getMainDataType() == DT_FLOAT);           //... первый - enum, второй - float

    signsOfCompability.push_back(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_INT);          //... первый - pointer, второй - int
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_POINTER);      //... первый - pointer, второй - pointer
    signsOfCompability.push_back(firstDType->getMainDataType() == DT_POINTER && secondDType->getMainDataType() == DT_ARRAY);        //... первый - pointer, второй - array

    bool areTwoDTypesCompatible = false;

    for (const auto& signOfCompability : signsOfCompability)
    {
        areTwoDTypesCompatible |= signOfCompability;
    }

    delete firstDType;
    delete secondDType;

    return ( areTwoDTypesCompatible );
}

void TypecastOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];
    ExpressionNode* secondOper = this->getOperands()[1];

    if ( TypecastOperatorNode().areDTypesCompatible( firstOper, secondOper ) ) // Если типы данных операндов совместимы
    {
        DataType * resultDType = new DataType( firstOper->getRealDataType() );

        this->setRealDataType( resultDType ); // Считать результатом тип данных, к которому приводится правый операнд
    }
    else
    {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        bool checkIfSecondValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)secondOper)->checkIfDataType() );

        // Считать, что возникла ошибка в совместимости типов данных
        int exprNodePos = this->getPositionInExpression();
        std::string firstDTypeStr =firstOper->getRealDataType()->toString();
        std::string secondDTypeStr = secondOper->getRealDataType()->toString();

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { exprNodePos }, { firstDTypeStr, checkIfFirstValueDType }, { secondDTypeStr, checkIfSecondValueDType } } ) );
    }
}

/// \class SizeofOperatorNode
SizeofOperatorNode::SizeofOperatorNode() : OperExprNode()
{
}

OperType SizeofOperatorNode::getOperType() const
{
    return OPTYPE_SIZEOF;
}

unsigned int SizeofOperatorNode::getArity() const
{
    return 1;
}

bool SizeofOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const {
    bool isNotVoid = ( first->getRealDataType()->getMainDataType() != DT_VOID );
    return isNotVoid;
}

void SizeofOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* firstOper = this->getOperands()[0];

    if (SizeofOperatorNode::areDTypesCompatible(firstOper, nullptr)) {
        this->setRealDataType( new DataType(DT_INT, 0, nullptr, "", nullptr) );
    }
    else {
        bool checkIfFirstValueDType = ( firstOper->getNodeType() == NODE_VALUE && ((ValueExprNode*)firstOper)->checkIfDataType() );
        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_BASE_000, { { this->getPositionInExpression() }, { firstOper->getRealDataType()->toString(), checkIfFirstValueDType } } ) );
    }
}

/// \class AccessFieldOperatorNode
AccessFieldOperatorNode::AccessFieldOperatorNode(const std::string& name, bool isPointerAccess) : OperExprNode() {
    this->name = name;
    this->isPointerAccess = isPointerAccess;
}

OperType AccessFieldOperatorNode::getOperType() const {
    return OPTYPE_FIELDACCESS;
}

unsigned int AccessFieldOperatorNode::getArity() const {
    return 1;
}


bool AccessFieldOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const {
    return true;
}

void AccessFieldOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo) {
    ExpressionNode* objectInfo = this->getOperands()[0]; // Описание объекта, к полю которого производится обращение

    // Получить область видимости поля
    CustomDataInfo* fieldNamespace = nullptr; // область видимости поля пользовательского типа данных
    if (objectInfo->getRealDataType()->getMainDataType() == DT_REFERENCE) {
        DataType* basicType = (DataType*)objectInfo->getRealDataType()->getBasicType();

        if ( !this->checkIfPointerAccess() ) { // Если происходит прямое обращение к полю
            bool checkIfOperandHasCustomDataType = ( basicType->getMainDataType() == DT_CLASS || basicType->getMainDataType() == DT_UNION || basicType->getMainDataType() == DT_STRUCT );
            if (checkIfOperandHasCustomDataType) { // Если операнд является переменной, имеющий пользовательский тип данных
                fieldNamespace = (CustomDataInfo*)basicType->getCustomData(); // Считать область видимости поля как пользовательский тип данных операнда-переменной
            }
        }
        else {
            if (basicType->getMainDataType() == DT_POINTER) {
                basicType = (DataType*)basicType->getBasicType();

                bool checkIfOperandHasCustomDataType = ( basicType->getMainDataType() == DT_CLASS || basicType->getMainDataType() == DT_UNION || basicType->getMainDataType() == DT_STRUCT );
                if (checkIfOperandHasCustomDataType) { // Если операнд является переменной, имеющий пользовательский тип данных
                    fieldNamespace = (CustomDataInfo*)basicType->getCustomData(); // Считать область видимости поля как пользовательский тип данных операнда-переменной
                }
            }
        }
    }

    // Произвести поиск поля в собственных и родительских полей
    std::vector<VariableInfo*> fieldsInfo;                                  // Набор найденных полей
    std::vector<CustomDataInfo*> currCustomData;                            // Набор рассматриваемых пользовательских типов данных

    if (fieldNamespace != nullptr) { // Добавить найденное описание области видимости в набор рассматриваемых пользовательских типов данных, если удалось установить область видимости поля
        currCustomData.push_back( fieldNamespace );
    }

    auto getFieldOfCustom = [&](const auto& custom){ return exprNeedInfo.findFieldInCustomData(custom, this->getName()); }; // Получение описание поля пользовательского типа данных по его имени
    while (!currCustomData.empty() && fieldsInfo.empty()) { // Пока не рассмотрели все родительские пользовательские типы данных
        // Найти поля, имеющих заданной имя, среди рассматриваемых пользовательских типов данных
        std::for_each(currCustomData.begin(), currCustomData.end(), [&](const auto& curr){ if ( getFieldOfCustom(curr) != nullptr ) fieldsInfo.push_back( (VariableInfo*)getFieldOfCustom(curr) );  });

        // Считать набор рассматриваемых пользовательских типов данных как набор родителей пользовательских типов данных, не имеющих поле с заданным именем
        std::vector<CustomDataInfo*> bufferCurrent;
        std::for_each(currCustomData.begin(), currCustomData.end(), [&](const auto& curr){ if ( getFieldOfCustom(curr) == nullptr ) bufferCurrent.insert(bufferCurrent.begin(), curr->parents.begin(), curr->parents.end()); });
        currCustomData = bufferCurrent;
    }

    // Обработка найденных ошибок
    std::vector<AddErrorInfo> exprNodePos; // Позиция узла-операции получения доступа к полю пользовательского типа данных
    DataType* resultDataType;
    std::set<ErrorInfo> fieldErrorInfo;
    switch( fieldsInfo.size() ) {
        case 1:     resultDataType = new DataType(fieldsInfo.front()->dataType);                                                // Если поле было найдено
                    resultDataType = new DataType(DT_REFERENCE, 0, resultDataType);
                    this->setRealDataType(resultDataType);
                    break;

        case 0:     fieldErrorInfo.insert( ErrorInfo( ERR_EXPR_CALC_FDACCS_001, { {objectInfo->getPositionInExpression()} } ) );    // ИначеЕсли поле не было найдено
                    break;

        default:    fieldErrorInfo.insert( ErrorInfo( ERR_EXPR_CALC_FDACCS_002, { {objectInfo->getPositionInExpression()} } ) );    // ИначеЕсли поле было найдено на нескольких ветках дерева родителей
                    break;
    }

    if (fieldNamespace == nullptr) { // Считать, что возникла ошибка, если не удалось установить область видимости поля
        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FDACCS_000, { {objectInfo->getPositionInExpression()} } ) );
    }
    else {
        errorsInfo.insert(fieldErrorInfo.begin(), fieldErrorInfo.end());
    }
}

const std::string& AccessFieldOperatorNode::getName() const {
    return this->name;
}

bool AccessFieldOperatorNode::checkIfPointerAccess() const {
    return this->isPointerAccess;
}

/// \class FuncCallOperatorNode
FuncCallOperatorNode::FuncCallOperatorNode(const std::string& name, int argsCount) : OperExprNode() {
    this->name = name;
    this->argsCount = argsCount;
}

OperType FuncCallOperatorNode::getOperType() const {
    return OPTYPE_FUNCCALL;
}

unsigned int FuncCallOperatorNode::getArity() const {
    return ( this->argsCount );
}

bool FuncCallOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const {
    return true;
}

void FuncCallOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo) {
    std::vector< std::vector<FunctionInfo*> > functionsSetsInfo;    // Набор отдельных наборов функций с заданным именем вызова функции
    FunctionInfo* soughtFunctionInfo = nullptr;                     // Описание функции, вызов которой производится

    // Получить набор функций, которые имеют имя искомой фукнции
    if ( (CustomDataInfo*)exprNeedInfo.getExprScope() != nullptr ) { // Найти методы с заданным именем в области видимости выражения, если область видимости выражения была задана
        functionsSetsInfo = ExpressionNeededInfo::findAllMethodsInCustomDataArea( (CustomDataInfo*)exprNeedInfo.getExprScope(), this->name );
    }

    if ( functionsSetsInfo.empty() ) { // Если не были найдены методы с заданным именем
        std::vector<FunctionInfo*> globalFunctions; // Набор найденных глобальный функций с заданным именем
        std::for_each( exprNeedInfo.getFunctionsInfo().begin(), exprNeedInfo.getFunctionsInfo().end(), [&](const auto& funcInfo){ if (funcInfo->id == this->name) globalFunctions.push_back( funcInfo ); } ); // Найти глобальные функции с заданным именем

        if (!globalFunctions.empty()) { // Добавить найденные глобальные функции, если были найдены глобальные функции с заданным именем
            functionsSetsInfo.push_back( globalFunctions );
        }
    }

    if ( functionsSetsInfo.size() == 1 ) { // Если был найден только один набор функций
        // Получить типы данных входных аргументов
        std::vector<ExpressionNode*> arguments = this->getOperands();
        std::vector<DataType*> argumentsDTypes;
        std::for_each( arguments.begin(), arguments.end(), [&](const auto& argument){ argumentsDTypes.push_back( (DataType*)argument->getRealDataType() ); } );
        std::set<ErrorInfo> findFuncInfoErrors;

        soughtFunctionInfo = (FunctionInfo*)ExpressionNeededInfo::findFuncInfoByFuncCall( functionsSetsInfo.front(), argumentsDTypes, findFuncInfoErrors ); // Найти описание функции по её вызову внутри найденного набора функций
        if (soughtFunctionInfo != nullptr) { // Записать возвращаемый тип данных функций в данный узел-операцию, если функция была найдена
            this->setRealDataType( new DataType( soughtFunctionInfo->returnType ) );
        }
        else {
            ExplainErrorInfo addFindFuncError = findFuncInfoErrors.begin()->getAdditionalInfo();
            addFindFuncError.insert( addFindFuncError.begin(), { this->getPositionInExpression() } );
            errorsInfo.insert( ErrorInfo( findFuncInfoErrors.begin()->getErrorCode(), addFindFuncError ) );
        }
    }
    else if ( functionsSetsInfo.size() == 0 ) { // ИначеЕсли не были найдены функции (ошибка: вызов несуществующей функции)
        std::string scopeName = "";

        if (exprNeedInfo.getExprScope() != nullptr) {
            if (exprNeedInfo.getExprScope()->namespaceStr != "") {
                scopeName = exprNeedInfo.getExprScope()->namespaceStr + "#";
            }

            scopeName += exprNeedInfo.getExprScope()->id;
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_000, { { this->getPositionInExpression() }, { this->name, scopeName } } ) ); // Добавить описание ошибки в общий набор ошибок
    }
    else { // ИначеЕсли были найдено множество наборов функций (ошибка: неопределенный вызов метода)
        std::string exprScopeStr = ""; // Область видимости в строковом представлении, в которой производится вызов функции

        if (exprNeedInfo.getExprScope() != nullptr) { // Получить область видимости выражения в строковом, если область видимости была задана
            exprScopeStr = exprNeedInfo.getExprScope()->namespaceStr;

            if (exprScopeStr != "") {
                exprScopeStr += "#";
            }

            exprScopeStr += exprNeedInfo.getExprScope()->id;
        }

        ExplainErrorInfo funcAddErrorInfo = { { this->getPositionInExpression() }, { this->name, exprScopeStr }, {} }; // Дополнительная информация об ошибке

        // Дополнить дополнительную информацию об ошибке наименованиями областей видимости, в которых были найдены методы с заданным именем
        for (const auto& currFunctionsSet : functionsSetsInfo) {
            funcAddErrorInfo.at(2).push_back(currFunctionsSet.at(0)->namespaceStr);
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_METHOD_000, funcAddErrorInfo ) ); // Добавить описание ошибки в общий набор ошибок
    }
}

const std::string& FuncCallOperatorNode::getName() const {
    return this->name;
}

/// \class MethodCallOperatorNode
MethodCallOperatorNode::MethodCallOperatorNode(const std::string& name, bool isPointerAccess, int argsCount) : OperExprNode() {
    this->isPointerAccess = isPointerAccess;
    this->name = name;
    this->argsCount = argsCount;
}

OperType MethodCallOperatorNode::getOperType() const {
    return OPTYPE_METHCALL;
}

unsigned int MethodCallOperatorNode::getArity() const {
    return ( this->argsCount );
}

bool MethodCallOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const {
    return true;
}

void MethodCallOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo)
{
    ExpressionNode* objectInfo = this->getOperands()[0]; // Описание объекта, к полю которого производится обращение

    // Получить область видимости вызываемого метода
    CustomDataInfo* methodNamespace = nullptr; // область видимости вызываемого метода
    if (objectInfo->getRealDataType()->getMainDataType() == DT_REFERENCE) {
        DataType* basicType = (DataType*)objectInfo->getRealDataType()->getBasicType();

        if ( !this->checkIfPointerAccess() ) { // Если происходит прямое обращение к полю
            bool checkIfOperandHasCustomDataType = ( basicType->getMainDataType() == DT_CLASS || basicType->getMainDataType() == DT_UNION || basicType->getMainDataType() == DT_STRUCT );
            if (checkIfOperandHasCustomDataType) { // Если операнд является переменной, имеющий пользовательский тип данных
                methodNamespace = (CustomDataInfo*)basicType->getCustomData(); // Считать область видимости поля как пользовательский тип данных операнда-переменной
            }
        }
        else {
            if (basicType->getMainDataType() == DT_POINTER) {
                basicType = (DataType*)basicType->getBasicType();

                bool checkIfOperandHasCustomDataType = ( basicType->getMainDataType() == DT_CLASS || basicType->getMainDataType() == DT_UNION || basicType->getMainDataType() == DT_STRUCT );
                if (checkIfOperandHasCustomDataType) { // Если операнд является переменной, имеющий пользовательский тип данных
                    methodNamespace = (CustomDataInfo*)basicType->getCustomData(); // Считать область видимости поля как пользовательский тип данных операнда-переменной
                }
            }
        }
    }

    // Получить набор методов, которые имеют имя искомого метода
    std::vector< std::vector<FunctionInfo*> > methodsSetsInfo;      // Набор отдельных наборов методов с заданным именем вызова функции
    FunctionInfo* soughtFunctionInfo = nullptr;                     // Описание функции, вызов которой производится

    methodsSetsInfo = ExpressionNeededInfo::findAllMethodsInCustomDataArea( methodNamespace, this->name ); // Найти методы с заданным именем в области объекта, к методу которого происходит обращение

    if ( methodsSetsInfo.size() == 1 ) { // Если был найден только один набор методов
        // Получить типы данных входных аргументов
        std::vector<ExpressionNode*> arguments(this->getOperands().begin()+1, this->getOperands().end());
        std::vector<DataType*> argumentsDTypes;
        std::for_each( arguments.begin(), arguments.end(), [&](const auto& argument){ argumentsDTypes.push_back( (DataType*)argument->getRealDataType() ); } );
        std::set<ErrorInfo> findFuncInfoErrors;

        soughtFunctionInfo = (FunctionInfo*)ExpressionNeededInfo::findFuncInfoByFuncCall( methodsSetsInfo.front(), argumentsDTypes, findFuncInfoErrors ); // Найти описание метода по его вызову внутри найденного набора методов

        if (soughtFunctionInfo != nullptr) { // Записать возвращаемый тип данных метода в данный узел-операцию, если функция была найдена
            this->setRealDataType( new DataType( soughtFunctionInfo->returnType ) );
        }
        else {
            ExplainErrorInfo addFindFuncError = findFuncInfoErrors.begin()->getAdditionalInfo();
            addFindFuncError.insert( addFindFuncError.begin(), { this->getPositionInExpression() } );
            errorsInfo.insert( ErrorInfo( findFuncInfoErrors.begin()->getErrorCode(), addFindFuncError ) );
        }
    }
    else if ( methodNamespace == nullptr ) { // Если операнд, к полю которого производится обращение, не является сущностью объекта пользовательского типа данных
        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FDACCS_000, { {objectInfo->getPositionInExpression()} } ) );
    }
    else if ( methodsSetsInfo.size() == 0 ) { // ИначеЕсли не были найдены методы (ошибка: вызов несуществующей функции)
        // errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_000, { { objectInfo->getPositionInExpression() }, { this->name, exprNeedInfo.getExprScope()->namespaceStr } } ) ); // Добавить описание ошибки в общий набор ошибок
        std::string exprScopeName = ( exprNeedInfo.getExprScope() != nullptr ? exprNeedInfo.getExprScope()->namespaceStr : "" );
        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_000, { { objectInfo->getPositionInExpression() }, { this->name, exprScopeName } } ) ); // Добавить описание ошибки в общий набор ошибок
    }
    else { // ИначеЕсли были найдено множество наборов методов (ошибка: неопределенный вызов метода)
        std::string exprScopeStr = methodNamespace->namespaceStr;                                                           // Область видимости в строковом представлении, в которой производится вызов метода
        if (exprScopeStr != "") {
            exprScopeStr += "#";
        }
        exprScopeStr += methodNamespace->id;

        ExplainErrorInfo methodAddErrorInfo = { { this->getPositionInExpression() }, { this->name, exprScopeStr }, {} }; // Дополнительная информация об ошибке

        // Дополнить дополнительную информацию об ошибке наименованиями областей видимости, в которых были найдены методы с заданным именем
        for (const auto& currMethodsSet : methodsSetsInfo) {
            methodAddErrorInfo.at(2).push_back(currMethodsSet.at(0)->namespaceStr);
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_METHOD_000, methodAddErrorInfo ) ); // Добавить описание ошибки в общий набор ошибок
    }
}

bool MethodCallOperatorNode::checkIfPointerAccess() const {
    return this->isPointerAccess;
}

const std::string& MethodCallOperatorNode::getName() const {
    return this->name;
}

/// \class ScopeFuncCallOperatorNode
ScopeFuncCallOperatorNode::ScopeFuncCallOperatorNode(const std::string& name, bool isGlobal, int argsCount) : OperExprNode() {
    this->name = name;
    this->isGlobal = isGlobal;
    this->argsCount = argsCount;
}

OperType ScopeFuncCallOperatorNode::getOperType() const {
    return OPTYPE_STATMETHCALL;
}

unsigned int ScopeFuncCallOperatorNode::getArity() const {
    return this->argsCount;
}

bool ScopeFuncCallOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const {
    return true;
}

void ScopeFuncCallOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo) {
    ExpressionNode* scopeExprNode = this->getOperands()[0]; // узел-область видимости дерева выражения

    // Получить область видимости вызываемой функции
    CustomDataInfo* functionNamespace = nullptr; // область видимости вызываемой функции
    if ( !this->checkIfGlobalScope() ) { // Если происходит обращение к содержимому неглобальной области видимости
        if ( scopeExprNode->getNodeType() == NODE_VALUE && ((ValueExprNode*)scopeExprNode)->checkIfDataType() && scopeExprNode->getRealDataType()->getCustomData() != nullptr ) { // Если узел-область видимости является узлом-значения и указан как пользовательский тип данных
            functionNamespace = (CustomDataInfo*)scopeExprNode->getRealDataType()->getCustomData(); // Считать область видимости узла-значения областью видимости вызываемой функции
        }
        else if ( scopeExprNode->getNodeType() == NODE_OPER && ((OperExprNode*)scopeExprNode)->getOperType() == OPTYPE_SCOPE && ((ScopeOperatorNode*)scopeExprNode)->getNamespaceInner() != nullptr ) { // Если узел-область видимости является узлом-операции обращения к области видимости
            functionNamespace = (CustomDataInfo*)((ScopeOperatorNode*)scopeExprNode)->getNamespaceInner(); // Считать область видимости узла-операции областью видимости вызываемой функции
        }
    }

    // Получить набор функций, которые имеют имя искомого метода
    std::vector< std::vector<FunctionInfo*> > functionsSetsInfo;    // Набор отдельных наборов функций с заданным именем вызова функции
    FunctionInfo* soughtFunctionInfo = nullptr;                     // Описание функции, вызов которой производится

    if (functionNamespace != nullptr) { // Если удалось определить область видимости пользовательского типа данных, к которой производится обращение
        functionsSetsInfo = ExpressionNeededInfo::findAllMethodsInCustomDataArea( functionNamespace, this->name, true ); // Найти функции с заданным именем в области объекта, к методу которого происходит обращение
    }
    else if ( this->checkIfGlobalScope() ) { // ИначеЕсли производится обращение к глобальной области видимости
        // Найти глобальные функции с заданным именем вызова функции
        std::vector<FunctionInfo*> globalFunctions;
        std::for_each( exprNeedInfo.getFunctionsInfo().begin(), exprNeedInfo.getFunctionsInfo().end(), [&](const auto& funcInfo){ if (funcInfo->id == this->name) globalFunctions.push_back( funcInfo ); } );
        functionsSetsInfo.push_back(globalFunctions);
    }

    if ( functionsSetsInfo.size() == 1 ) { // Если был найден только один набор функций
        // Получить типы данных входных аргументов
        std::vector<ExpressionNode*> arguments(this->getOperands().begin()+1, this->getOperands().end());
        std::vector<DataType*> argumentsDTypes;
        std::set<ErrorInfo> findFuncInfoErrors;

        std::for_each( arguments.begin(), arguments.end(), [&](const auto& argument){ argumentsDTypes.push_back( (DataType*)argument->getRealDataType() ); } );

        soughtFunctionInfo = (FunctionInfo*)ExpressionNeededInfo::findFuncInfoByFuncCall( functionsSetsInfo.front(), argumentsDTypes, findFuncInfoErrors ); // Найти описание функции по его вызову внутри найденного набора функций

        if (soughtFunctionInfo != nullptr) { // Записать возвращаемый тип данных метода в данный узел-операцию, если функция была найдена
            this->setRealDataType( new DataType( soughtFunctionInfo->returnType ) );
        }
        else {
            ExplainErrorInfo addFindFuncError = findFuncInfoErrors.begin()->getAdditionalInfo();
            addFindFuncError.insert( addFindFuncError.begin(), { this->getPositionInExpression() } );
            errorsInfo.insert( ErrorInfo( findFuncInfoErrors.begin()->getErrorCode(), addFindFuncError ) );
        }
    }
    else if ( functionNamespace == nullptr && !this->checkIfGlobalScope() ) { // Если операнд, к полю которого производится обращение, не является сущностью объекта пользовательского типа данных
        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FDACCS_000, { { scopeExprNode->getPositionInExpression() } } ) );
    }
    else if ( functionsSetsInfo.size() == 0 ) { // ИначеЕсли не были найдены функции (ошибка: вызов несуществующей функции)
        std::string scopeName = "";

        if (exprNeedInfo.getExprScope() != nullptr) {
            if (exprNeedInfo.getExprScope()->namespaceStr != "") {
                scopeName = exprNeedInfo.getExprScope()->namespaceStr + "#";
            }

            scopeName += exprNeedInfo.getExprScope()->id;
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_FUNC_000, { { scopeExprNode->getPositionInExpression() }, { this->name, scopeName } } ) ); // Добавить описание ошибки в общий набор ошибок
    }
    else { // ИначеЕсли были найдено множество наборов функций (ошибка: неопределенный вызов функции)
        std::string exprScopeStr = functionNamespace->namespaceStr;                                                       // Область видимости в строковом представлении, в которой производится вызов функции
        if (exprScopeStr != "") {
            exprScopeStr += "#";
        }
        exprScopeStr += functionNamespace->id;

        ExplainErrorInfo funcAddErrorInfo = { { this->getPositionInExpression() }, { this->name, exprScopeStr }, {} }; // Дополнительная информация об ошибке

        // Дополнить дополнительную информацию об ошибке наименованиями областей видимости, в которых были найдены методы с заданным именем
        for (const auto& currFuncsSet : functionsSetsInfo) {
            funcAddErrorInfo.at(2).push_back(currFuncsSet.at(0)->namespaceStr);
        }

        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_METHOD_000, funcAddErrorInfo ) ); // Добавить описание ошибки в общий набор ошибок
    }
}

const std::string& ScopeFuncCallOperatorNode::getName() const {
    return this->name;
}

bool ScopeFuncCallOperatorNode::checkIfGlobalScope() const {
    return this->isGlobal;
}

/// \class ScopeOperatorNode
ScopeOperatorNode::ScopeOperatorNode(const std::string& innerObjectName, bool isGlobal) : OperExprNode() {
    this->innerObjectName = innerObjectName;
    this->isGlobal = isGlobal;
}

OperType ScopeOperatorNode::getOperType() const {
    return OPTYPE_SCOPE;
}

unsigned int ScopeOperatorNode::getArity() const {
    int arity;
    ( isGlobal ) ? ( arity = 0 ) : ( arity = 1 );
    return arity;
}

const std::string& ScopeOperatorNode::getInnerObjectName() const {
    return this->innerObjectName;
}

const CustomDataInfo* ScopeOperatorNode::getNamespaceInner() const {
    return this->namespaceInner;
}

bool ScopeOperatorNode::areDTypesCompatible(const ExpressionNode* first, const ExpressionNode* second) const {
    return true;
}

void ScopeOperatorNode::calculate(const ExpressionNeededInfo exprNeedInfo, std::set<ErrorInfo>& errorsInfo) {
    ExpressionNode* scopeExprNode = this->getOperands()[0]; // узел-область видимости дерева выражения

    // Получить область видимости вызываемой функции
    CustomDataInfo* inObjectNamespace = nullptr; // область видимости искомого внутреннего объекта заданной области видимости
    if ( !this->checkIfGlobalScope() ) { // Если происходит обращение к содержимому неглобальной области видимости
        if ( scopeExprNode->getNodeType() == NODE_VALUE && ((ValueExprNode*)scopeExprNode)->checkIfDataType() && scopeExprNode->getRealDataType()->getCustomData() != nullptr ) { // Если узел-область видимости является узлом-значения и указан как пользовательский тип данных
            inObjectNamespace = (CustomDataInfo*)scopeExprNode->getRealDataType()->getCustomData(); // Считать область видимости узла-значения областью видимости вызываемой функции
        }
        else if ( scopeExprNode->getNodeType() == NODE_OPER && ((OperExprNode*)scopeExprNode)->getOperType() == OPTYPE_SCOPE && ((ScopeOperatorNode*)scopeExprNode)->getNamespaceInner() != nullptr ) { // Если узел-область видимости является узлом-операции обращения к области видимости
            inObjectNamespace = (CustomDataInfo*)((ScopeOperatorNode*)scopeExprNode)->getNamespaceInner(); // Считать область видимости узла-операции областью видимости вызываемой функции
        }
    }

    // Провести поиск искомого внутреннего объекта заданной области видимости
    std::vector< std::pair<VariableInfo*, CustomDataInfo*> > foundInnerObjs; // Набор найденных внутренних объектов найденной области видимости

    if ( inObjectNamespace != nullptr ) { // Если область видимости пользовательского типа данных была найдена
        std::vector<CustomDataInfo*> currCustomData = { inObjectNamespace };    // Набор рассматриваемых пользовательских типов данных

        auto getParentOfCustom = [&](const auto& custom){ return exprNeedInfo.findParentInCustomData(custom, this->getInnerObjectName()); };      // Получение описание родителя пользовательского типа данных по его имени
        auto getInnerOfCustom = [&](const auto& custom){ return exprNeedInfo.findInnerInCustomData(custom, this->getInnerObjectName()); };        // Получение описание внутреннего пользовательского типа данных по его имени
        auto getFieldOfCustom = [&](const auto& custom){ return exprNeedInfo.findFieldInCustomData(custom, this->getInnerObjectName(), true); };  // Получение описание поля пользовательского типа данных по его имени

        while (!currCustomData.empty() && foundInnerObjs.empty()) { // Пока не рассмотрели все родительские пользовательские типы данных
            // Найти внутренние объекты, имеющих заданной имя, среди рассматриваемых пользовательских типов данных
            std::vector<CustomDataInfo*> bufferCurrent;
            for (const auto& curr : currCustomData) { // Для каждого рассматриваемого пользовательского типа данных
                if ( getFieldOfCustom(curr) != nullptr || getInnerOfCustom(curr) != nullptr ) { // Если текущий пользовательский тип данных содержит статическое поле или внутренний пользовательский тип данных с заданным именем
                    foundInnerObjs.push_back({ (VariableInfo*)getFieldOfCustom(curr), (CustomDataInfo*)getInnerOfCustom(curr) }); // Добавить описание найденного статического поля и внутреннего пользовательского типа данных
                }
                else if ( getParentOfCustom(curr) != nullptr ) { // ИначеЕсли текущий пользовательский тип данных содержит родительский пользовательский тип данных с заданным именем
                    foundInnerObjs.push_back({ nullptr, (CustomDataInfo*)getParentOfCustom(curr) }); // Добавить описание найденного родительского пользовательского типа данных
                }
                else { // Иначе считать родителей текущего пользовательского типа данных как рассматриваемые пользовательские типы данных
                    bufferCurrent.insert( bufferCurrent.begin(), curr->parents.begin(), curr->parents.end() );
                }
            }
            currCustomData = bufferCurrent;
        }
    }
    else if ( this->checkIfGlobalScope() ) { // ИначеЕсли заданная область видимости является глобальной областью видимости
        std::pair<VariableInfo*, CustomDataInfo*> foundVarAndCustom; // Описание найденных глобальной переменной и глобального пользовательского типа данных

        foundVarAndCustom.first = (VariableInfo*)exprNeedInfo.findVarInfoByVarName(this->innerObjectName); // Провести поиск среди глобальных переменных
        std::for_each( exprNeedInfo.getCustomDataInfo().begin(), exprNeedInfo.getCustomDataInfo().end(), [&](const auto& customDataInfo){ if (!customDataInfo->isInnerObj) foundVarAndCustom.second = customDataInfo; } ); // Провести поиск среди глобальных пользовательских типов данных

        foundInnerObjs.push_back( foundVarAndCustom );
    }
    else { // Иначе добавить ошибку в общий набор ошибок работы программы
        errorsInfo.insert( ErrorInfo( ERR_EXPR_CALC_SCOPE_000, { {scopeExprNode->getPositionInExpression()} } ) );
    }

    // Обработка ошибок
    std::set<ErrorInfo> scopeErrorInfo;
    if (foundInnerObjs.size() == 1) { // Если была найдена только одна область видимости, в которой обнаружен внутренние объекты с заданным именем
        if ( foundInnerObjs.front().first != nullptr ) { // Считать типом данных узла тип данных статического поля, если статическое поле было найдено
            DataType* resultDataType = new DataType(foundInnerObjs.front().first->dataType);                                                // Если поле было найдено
            resultDataType = new DataType(DT_REFERENCE, 0, resultDataType);
            this->setRealDataType(resultDataType);
        }

        this->setNamespaceInner( foundInnerObjs.front().second ); // Записать в узел-операцию информацию о найденной области видимости внутри рассматриваемой области видимости
    }
    else if (foundInnerObjs.empty()) { // ИначеЕсли не было найдено ни одного внутреннего объекта
        scopeErrorInfo.insert( ErrorInfo( ERR_EXPR_CALC_SCOPE_001, { { this->getPositionInExpression() }, { this->innerObjectName } } ) );
    }
    else { // Иначе невозможно определить к какому элементу области видимости происходит обращение
        ExplainErrorInfo addErrorInfo = { { this->getPositionInExpression() }, { this->innerObjectName }, {} }; // Дополнительная информация об ошибке

        for (const auto& innerObj : foundInnerObjs) { // Для каждого найденного элемента
            if (innerObj.first != nullptr) { // Если есть информация о статическом поле
                addErrorInfo.at(2).push_back(innerObj.first->namespaceStr); // Добавить в набор дополнительной информации область видимости найденного статического поля
            }
            else { // Иначе есть информация о найденном пользовательском типе данных
                addErrorInfo.at(2).push_back(innerObj.second->namespaceStr); // Добавить в набор дополнительной информации область видимости найденного пользовательского типа данных
            }
        }

        scopeErrorInfo.insert( ErrorInfo( ERR_EXPR_CALC_SCOPE_002, addErrorInfo ) ); // Добавить ошибку в общий набор ошибок работы программы
    }

    if (inObjectNamespace != nullptr) {
        errorsInfo.insert(scopeErrorInfo.begin(), scopeErrorInfo.end());
    }
}

bool ScopeOperatorNode::checkIfGlobalScope() const {
    return this->isGlobal;
}

void ScopeOperatorNode::setNamespaceInner(const CustomDataInfo* namespaceInner) {
    this->namespaceInner = (CustomDataInfo*)namespaceInner;
}
