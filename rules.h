/**************************************************************************************************************
 * @file rules.h
 * @brief Правила совместимости типов данных в контексте заданной операции
 * @author Greg
 **************************************************************************************************************/

#ifndef RULES_H
#define RULES_H

#include "dataType.h"

// Совместимость типов данных формального и фактических параметров
extern std::function< bool(const DataType*, const DataType*) > pred_areFuncConvertable_basicDataTypes;

#endif // RULES_H
