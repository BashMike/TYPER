/**************************************************************************************************************
 * @file coreModule.h
 * @brief Основные функции работы с деревом выражения
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <string>
#include <set>

#include "exprNode.h"
#include "exprNeedInfo.h"
#include "errorinfo.h"
#include "additionalFunctions.h"

/*!
 * \brief Функция сборки дерева выражения
 * \param [in] expressionStr            - выражение в строковом представлении
 * \param [in] expressionNeededInfo     - вспомогательная информация, необходимая для конвертации строки в дерево выражения
 * \param [out] errorsInfo              - набор ошибок работы программы
 * \return указатель на верхушку дерева выражения (nullptr, если возникла ошибка при сборки дерева)
 */
ExpressionNode* makeExpressionTree(const std::string& expressionStr, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция вычисления дерева выражения
 * \param [in] expressionTree           - верхушка дерева выражения
 * \param [in] expressionNeededInfo     - вспомогательная информация, необходимая для конвертации строки в дерево выражения
 * \param [out] errorsInfo              - набор ошибок работы программы
 * \param [out] wrongNodes              - набор узлов, в которых были обнаружены ошибки
 */
void calculateExpressionTree(ExpressionNode* expressionTree, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo, std::vector<ExpressionNode*>& wrongNodes);

/*!
 * \brief Функция конвертации слова в узел дерева выражения
 * \param [in] exprNodeStr              - узел дерева выражения в строковом представлении
 * \param [in] exprNodePos              - позиция узла дерева выражения в исходной строке выражения
 * \param [in] expressionNeededInfo     - вспомогательная информация, необходимая для конвертации строки в узел дерева выражения
 * \param [out] errorsInfo              - набор ошибок работы программы
 * \return указатель на узел дерева выражения
 */
ExpressionNode* convertStringToExprNode(const std::string& exprNodeStr, int exprNodePos, const ExpressionNeededInfo& expressionNeededInfo, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция конвертации слова в узел-значение дерева выражения
 * \param [in] valueNodeStr             - узел-значение дерева выражения в строковом представлении
 * \param [in] expressionNeededInfo     - вспомогательная информация, необходимая для конвертации строки в узел дерева выражения
 * \return указатель на узел-значение дерева выражения
 */
ExpressionNode* convertStrToValueExprNode(const std::string& valueNodeStr, const ExpressionNeededInfo& expressionNeededInfo);

/*!
 * \brief Функция конвертации слова в узел-переменную дерева выражения
 * \param [in] varNodeStr               - узел-переменная дерева выражения в строковом представлении
 * \param [in] expressionNeededInfo     - вспомогательная информация, необходимая для конвертации строки в узел дерева выражения
 * \return указатель на узел-переменную дерева выражения
 */
ExpressionNode* convertStrToVarExprNode(const std::string& varNodeStr, const ExpressionNeededInfo& expressionNeededInfo);

/*!
 * \brief Функция конвертации слова в узел-операцию дерева выражения
 * \param [in] operNodeStr              - узел-операция дерева выражения в строковом представлении
 * \param [in] expressionNeededInfo     - вспомогательная информация, необходимая для конвертации строки в узел дерева выражения
 * \return указатель на узел-операцию дерева выражения
 */
ExpressionNode* convertStrToOperExprNode(const std::string& operNodeStr, const ExpressionNeededInfo& expressionNeededInfo);
