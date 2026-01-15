#include "rules.h"

// Совместимость типов данных формального и фактических параметров
std::function< bool(const DataType*, const DataType*) > pred_areFuncConvertable_basicDataTypes =
    [](const DataType* srcDType, const DataType* dstDType) {
        bool result = false;                                    // Результат проверки на совместимость
        std::vector<bool> signsOfCompability;                   // Набор признаков совместимости

        // Добавление признака совместимости базовых типов данных
        signsOfCompability.push_back( srcDType->getMainDataType() == DT_ENUM  && dstDType->getMainDataType() == DT_BOOL );       // any enum   -> bool
        signsOfCompability.push_back( srcDType->getMainDataType() == DT_INT   && dstDType->getMainDataType() == DT_BOOL );       // int        -> bool
        signsOfCompability.push_back( srcDType->getMainDataType() == DT_FLOAT && dstDType->getMainDataType() == DT_BOOL );       // float      -> bool

        signsOfCompability.push_back( srcDType->getMainDataType() == DT_BOOL  && dstDType->getMainDataType() == DT_INT );        // bool       -> int
        signsOfCompability.push_back( srcDType->getMainDataType() == DT_ENUM  && dstDType->getMainDataType() == DT_INT );        // any enum   -> int
        signsOfCompability.push_back( srcDType->getMainDataType() == DT_FLOAT && dstDType->getMainDataType() == DT_INT );        // float      -> int

        signsOfCompability.push_back( srcDType->getMainDataType() == DT_BOOL  && dstDType->getMainDataType() == DT_FLOAT );      // bool       -> float
        signsOfCompability.push_back( srcDType->getMainDataType() == DT_ENUM  && dstDType->getMainDataType() == DT_FLOAT );      // any enum   -> float
        signsOfCompability.push_back( srcDType->getMainDataType() == DT_INT   && dstDType->getMainDataType() == DT_FLOAT );      // int        -> float

        // Добавление признака совместимости массивов и указателей
        bool isSrcDTypeAnArrayOrPtr = (srcDType->getMainDataType() == DT_ARRAY && srcDType->getMainDataType() == DT_POINTER);                                     // Признак принадлежности типа данных источника к массивам и указателям
        bool isDstDTypeAnArrayOrPtr = (dstDType->getMainDataType() == DT_ARRAY && dstDType->getMainDataType() == DT_POINTER);                                     // Признак принадлежности типа данных приёмника к массивам и указателям

        bool areSrcAndDstBasicTypesEqual = ( (isSrcDTypeAnArrayOrPtr && isDstDTypeAnArrayOrPtr) && (*srcDType->getBasicType() == *dstDType->getBasicType()) );    // Признак равенства базовых типов данных
        bool areArrayOrPtrCompatible = ( (isSrcDTypeAnArrayOrPtr && isDstDTypeAnArrayOrPtr) && ( dstDType->getBasicType()->getMainDataType() == DT_VOID ) );      // Признак конвертируемости указателей и массивов

        signsOfCompability.push_back( areSrcAndDstBasicTypesEqual );
        signsOfCompability.push_back( areArrayOrPtrCompatible );

        // Проверка на наличие заданного признака совместимости между типами данных
        for (auto iter = signsOfCompability.begin(); iter != signsOfCompability.end() && !result; iter++) {
            result = *iter;
        }

        return result;
    };
