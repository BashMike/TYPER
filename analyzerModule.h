/**************************************************************************************************************
 * @file analyzerModule.h
 * @brief Собрание функций анализа
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <string>

#include "exprNode.h"
#include "../__library/tinyxml2.h"

struct VariableInfo;

/*!
 * \brief Функция проверки того, что идентификатор является зарезервированным ключевым словом
 * \param [in] identificator            - заданный идентификатор
 * \return Результат проверки
 */
bool isCPPkeyword(const std::string& identificator);

/*!
 * \brief Функция проверки соответствия атрибутов узла XML дерева данному набору аттрибутов
 * \param [in] xmlNode                  - узел XML дерева
 * \param [in] attribsNames             - набор наименований аттрибутов
 * \param [in] extraAttribsNames        - набор наименований дополнительных аттрибутов, которых может не быть в рассматриваемом узле
 * \param [out] errorsInfo              - набор ошибок проверки структуры XML дерева
 * \param [in] xmlFileName              - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \return Результат проверки
 */
bool hasXMLNodeGivenAttribs(const tinyxml2::XMLNode* xmlNode, const std::set<std::string>& attribsNames, const std::set<std::string>& extraAttribsNames, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName);

/*!
 * \brief Функция проверки структуры XML дерева, содержащего описания переменных
 * \param [in] xmlNode                  - XML дерево, содержащее описания переменных
 * \param [out] errorsInfo              - набор ошибок проверки структуры XML дерева
 * \param [in] xmlFileName              - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \param [in] areFields                - признак считывания полей пользовательского типа данных
 * \return Результат проверки структуры XML дерева
 */
bool hasVarsXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName, bool areFields = false);

/*!
 * \brief Функция проверки структуры XML дерева, содержащего описания функций
 * \param [in] xmlNode                  - XML дерево, содержащее описания функций
 * \param [out] errorsInfo              - набор ошибок проверки структуры XML дерева
 * \param [in] xmlFileName              - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \param [in] areMethods               - признак считывания методов пользовательского типа данных
 * \return Результат проверки структуры XML дерева
 */
bool hasFuncsXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName, bool areMethods = false);

/*!
 * \brief Функция проверки структуры XML дерева, содержащего описания пользовательских типов данных
 * \param [in] xmlNode                  - XML дерево, содержащее описания пользовательских типов данных
 * \param [out] errorsInfo              - набор ошибок проверки структуры XML дерева
 * \param [in] xmlFileName              - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \return Результат проверки структуры XML дерева
 */
bool hasCustomDataXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName);

/*!
 * \brief Функция нахождения циклов родителей пользовательских типов данных
 * \param [in] customDataInfo           - набор пользовательских типов данных с указанными родителями
 * \param [out] errorsInfo              - набор ошибок, в которых будет собрана информация о найденных циклах
 * \return Признак наличия циклов родителей
 */
bool findParentsCyclesInCustomData(const std::vector<CustomDataInfo*>& customDataInfo, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция проверки структуры XML дерева, содержащего описания перечислимых типов данных
 * \param [in] xmlNode                  - XML дерево, содержащее описания перечислимых типов данных
 * \param [out] errorsInfo              - набор ошибок проверки структуры XML дерева
 * \param [in] xmlFileName              - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \return Результат проверки структуры XML дерева
 */
bool hasEnumsXMLDocumentRightStruct(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo, const std::string& xmlFileName);

/*!
 * \brief Функция вывода сообщение о неверности найденного узла
 * \param [in] wrongNode              - неверный узел дерева выражения
 * \param [in] exprStr                - строка с выражением
 * \return Cообщение о неверности найденного узла
 */
const std::string outputReasonOfWrongNode(const ExpressionNode* wrongNode, const std::string& exprStr);
