/**************************************************************************************************************
 * @file allDictionaries.h
 * @brief Собрание используемых словарей
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <map>
#include <string>
#include <regex>

#include "programCodes.h"

/*!
 * \brief Словарь строковых представлений ошибок
 */
extern std::map< ErrorCode, std::string > errorCodeDict;

/*!
 * \brief Словарь строковых представлений основных типов данных
 */
extern std::map< MainDataType, std::string > mainDataTypeDict;

/*!
 * \brief Словарь кодов отдельных бинарных арифметических операций
 */
extern std::map< std::string, BinArithmOperation > binArithmTypeDict;

/*!
* \brief Словарь кодов отдельных унарных арифметических операций
*/
extern std::map< std::string, UnArithmOperation > unArithmTypeDict;

/*!
* \brief Словарь кодов отдельных унарных целочисленных арифметических операций
*/
extern std::map< std::string, UnIntArithmOperation > unIntArithmTypeDict;

/*!
* \brief Словарь кодов отдельных операций присваивания
*/
extern std::map< std::string, AssignOperation > assignTypeDict;

/*!
* \brief Словарь кодов отдельных побитовых операций
*/
extern std::map< std::string, BinBitwiseOperation > binBitwiseTypeDict;

/*!
* \brief Словарь кодов отдельных логических операций
*/
extern std::map< std::string, BinLogicOperation > binLogicTypeDict;

/*!
* \brief Словарь кодов отдельных операций сравнения
*/
extern std::map< std::string, CompareOperation > compareTypeDict;
