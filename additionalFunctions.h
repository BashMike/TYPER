/**************************************************************************************************************
 * @file additionalFunctions.h
 * @brief Собрание вспомогательных функций
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <typeinfo>
#include <regex>

#include "programCodes.h"
#include "dataType.h"
#include "analyzerModule.h"
#include "personalDebugTools.h"

extern std::regex isCorrectID;              // Предикат корректности идентфикатора
extern std::regex isCorrectNamespaceStr;    // Предикат корректности наименования области видимости
extern std::regex isCorrectDataTypeStr;     // Предикат корректности наименования типа данных

extern std::vector<OperType> nonOverloadableOperations;

#ifndef TEMPL_FUNCS_DEFINE
/*!
 * \brief Поиск ключа по значению в map контейнере
 * \param [in] inputMap - входной контейнер map, в котором будет проводится поиск
 * \param [in] value - значение, по которому будет проводится поиск ключа в контейнере map
 * \return найденное значение ключа
 */
template<class T, class G>
using MapIterator = typename std::map<T, G>::const_iterator;

template<class T, class G>
MapIterator<T, G> findMapKeyByValue(const std::map<T, G>& inputMap, const G& value) {
    for (auto mapIter = inputMap.begin(); mapIter != inputMap.end(); mapIter++) {
        if (mapIter->second == value) {
            return mapIter;
        }
    }

    return inputMap.end();
}

/*!
 * \brief Получение набора всех повторяющихся элементов вектора с количеством их повторения
 * \param [in] inputVector              - вектор элементов
 * \param [in] elemPredicate            - предикат получения свойства элементов вектора, на основании которого будет определяться уникальность элементов вектора
 * \return Набор повторяющихся элементов вектора с количеством их повторения
 */
template<class T, class G>
const std::vector< std::pair<T, unsigned int> > getAllElemsWithCountInVec(const std::vector<T>& inputVector, std::function<G(const T&)> elemPredicate) {
    std::vector< std::pair<T, unsigned int> > result;

    for (const auto& vecElem : inputVector) {
        auto foundElem = std::find_if(result.begin(), result.end(), [&](const auto& notUnique){ return ( elemPredicate(vecElem) == elemPredicate(notUnique.first) ); });

        if (foundElem == result.end()) {
            result.push_back( { vecElem, 1 } );
        }
        else {
            foundElem->second++;
        }
    }

    return result;
}

/*!
 * \brief Получение набора всех повторяющихся элементов вектора с количеством их повторения
 * \param [in] inputVector              - вектор элементов
 * \param [in] equalPredicate           - признак равенства двух элементов вектора
 * \return Набор повторяющихся элементов вектора с количеством их повторения
 */
template<class T>
const std::vector< std::pair<T, unsigned int> > getAllElemsWithCountInVec(const std::vector<T>& inputVector, std::function<bool(const T&, const T&)> equalPredicate) {
    std::vector< std::pair<T, unsigned int> > result;

    for (const auto& vecElem : inputVector) {
        auto foundElem = std::find_if(result.begin(), result.end(), [&](const auto& notUnique){ return ( equalPredicate(vecElem, notUnique.first) ); });

        if (foundElem == result.end()) {
            result.push_back( { vecElem, 1 } );
        }
        else {
            foundElem->second++;
        }
    }

    return result;
}

/*!
 * \brief Функция конвертации объекта заданного внутри программы перечислимого типа данных в строку
 * \param [in] enumerator               - объект перечислимого типа данных
 * \return Строковое представление объекта перечислимого типа данных
 */
template<class T>
const std::string enumToString(const T& enumerator)
{
    // Определить перечислимый тип данных, к которому относится заданный объект
    if ( typeid(enumerator) == typeid( MainDataType ) ) { // Если объект относится к перечислимому типу данных MainDataType
        switch(enumerator) {
            case DT_NONE:                   return "DT_NONE";

            case DT_VOID:                   return "DT_VOID";
            case DT_BOOL:                   return "DT_BOOL";
            case DT_INT:                    return "DT_INT";
            case DT_FLOAT:                  return "DT_FLOAT";

            case DT_REFERENCE:              return "DT_REFERENCE";
            case DT_POINTER:                return "DT_POINTER";
            case DT_ARRAY:                  return "DT_ARRAY";
            case DT_ENUM:                   return "DT_ENUM";
            default:                        return "";
        }

    }
    else if ( typeid(enumerator) == typeid( XmlFileTypes ) ) { // Если объект относится к перечислимому типу данных XmlFileTypes
        switch(enumerator) {
            case XMLFILE_VARSINFO:          return "varsInfo.xml";
            case XMLFILE_FUNCSINFO:         return "funcsInfo.xml";
            case XMLFILE_CUSTOMINFO:        return "customDataInfo.xml";
            case XMLFILE_ENUMSINFO:         return "enumsInfo.xml";
        }
    }
    else if ( typeid(enumerator) == typeid( NodeType ) ) { // Если объект относится к перечислимому типу данных NodeType
        switch(enumerator) {
            case NODE_VALUE:                return "NODE_VALUE";
            case NODE_VAR:                  return "NODE_VAR";
            case NODE_OPER:                 return "NODE_OPER";
            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( OperType ) ) { // Если объект относится к перечислимому типу данных OperType
        switch(enumerator) {
            case OPTYPE_BINARITHM:          return "OPTYPE_BINARITHM";
            case OPTYPE_INT_BINARITHM:      return "OPTYPE_INT_BINARITHM";
            case OPTYPE_UNARITHM:           return "OPTYPE_UNARITHM";
            case OPTYPE_INT_UNARITHM:       return "OPTYPE_INT_UNARITHM";
            case OPTYPE_ASSIGN:             return "OPTYPE_ASSIGN";
            case OPTYPE_BINBITWISE:         return "OPTYPE_BINBITWISE";
            case OPTYPE_UNBITWISE:          return "OPTYPE_UNBITWISE";
            case OPTYPE_BINLOGIC:           return "OPTYPE_BINLOGIC";
            case OPTYPE_UNLOGIC:            return "OPTYPE_UNLOGIC";
            case OPTYPE_COMPARE:            return "OPTYPE_COMPARE";

            case OPTYPE_ARRAYACCESS:        return "OPTYPE_ARRAYACCESS";
            case OPTYPE_DEREFERPTR:         return "OPTYPE_DEREFERPTR";
            case OPTYPE_FIELDACCESS:        return "OPTYPE_FIELDACCESS";
            case OPTYPE_SCOPE:              return "OPTYPE_SCOPE";

            case OPTYPE_TYPECAST:           return "OPTYPE_TYPECAST";
            case OPTYPE_SIZEOF:             return "OPTYPE_SIZEOF";

            case OPTYPE_FUNCCALL:           return "OPTYPE_FUNCCALL";
            case OPTYPE_METHCALL:           return "OPTYPE_METHCALL";
            case OPTYPE_STATMETHCALL:       return "OPTYPE_STATMETHCALL";

            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( BinArithmOperation ) ) { // Если объект относится к перечислимому типу данных BinArithmOperation
        switch(enumerator) {
            case OP_PLUS:                   return "OP_PLUS";
            case OP_MINUS:                  return "OP_MINUS";
            case OP_MULT:                   return "OP_MULT";
            case OP_DIV:                    return "OP_DIV";
            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( UnArithmOperation ) ) { // Если объект относится к перечислимому типу данных UnArithmOperation
        switch(enumerator) {
            case OP_UPLUS:                  return "OP_PLUS";
            case OP_UMINUS:                 return "OP_MINUS";
            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( UnIntArithmOperation ) ) { // Если объект относится к перечислимому типу данных UnIntArithmOperation
        switch(enumerator) {
            case OP_INC_PREF:               return "OP_INC_PREF";
            case OP_DEC_PREF:               return "OP_DEC_PREF";
            case OP_INC_POST:               return "OP_INC_POST";
            case OP_DEC_POST:               return "OP_DEC_POST";
            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( AssignOperation ) ) { // Если объект относится к перечислимому типу данных AssignOperation
        switch(enumerator) {
            case OP_ASSIGN:                 return "OP_ASSIGN";
            case OP_ASGNPLUS:               return "OP_ASGNPLUS";
            case OP_ASGNMINUS:              return "OP_ASGNMINUS";
            case OP_ASGNMULT:               return "OP_ASGNMULT";
            case OP_ASGNDIV:                return "OP_ASGNDIV";
            case OP_ASGNMOD:                return "OP_ASGNMOD";
            case OP_ASGNBITAND:             return "OP_ASGNBITAND";
            case OP_ASGNBITOR:              return "OP_ASGNBITOR";
            case OP_ASGNBITXOR:             return "OP_ASGNBITXOR";
            case OP_ASGNBITSHL:             return "OP_ASGNBITSHL";
            case OP_ASGNBITSHR:             return "OP_ASGNBITSHR";
            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( BinBitwiseOperation ) ) { // Если объект относится к перечислимому типу данных BinBitwiseOperation
        switch(enumerator) {
            case OP_BITAND:                 return "OP_BITAND";
            case OP_BITOR:                  return "OP_BITOR";
            case OP_BITXOR:                 return "OP_BITXOR";
            case OP_BITSHR:                 return "OP_BITSHR";
            case OP_BITSHL:                 return "OP_BITSHL";
            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( BinLogicOperation ) ) { // Если объект относится к перечислимому типу данных BinLogicOperation
        switch(enumerator) {
            case OP_LOGAND:                 return "OP_LOGAND";
            case OP_LOGOR:                  return "OP_LOGOR";
            default:                        return "";
        }

    } else if ( typeid(enumerator) == typeid( CompareOperation ) ) { // Если объект относится к перечислимому типу данных CompareOperation
        switch(enumerator) {
            case OP_CMPLESS:                return "OP_CMPLESS";
            case OP_CMPMORE:                return "OP_CMPMORE";
            case OP_CMPLESSEQU:             return "OP_CMPLESSEQU";
            case OP_CMPMOREEQU:             return "OP_CMPMOREEQU";
            case OP_CMPEQU:                 return "OP_CMPEQU";
            case OP_CMPNOTEQU:              return "OP_CMPNOTEQU";
            default:                        return "";
        }

    } else {
        return "";
    }
}
#endif

/*!
 * \brief Функция получение позиций слов в строке
 * \param [in] inputString              - заданная строка
 * \param [in] notDelimitersRegexStr    - регулярное выражение для распознавания символов, которые не являются разделителями, в строковом представлении
 * \return Набор первых символов в исходной строке слов, отделенных разделителями
 */
std::vector<int> getWordsPosFromString(const std::string& inputString, const std::string& notDelimitersRegexStr);

/*!
 * \brief Функция выделения нужного символа в строке
 * \param [in] str                      - входная строка
 * \param [in] markPos                  - позиция символа, который надо выделить в строке
 * \param [in] markChr                  - символ, которым будет выделяться искомый символ
 * \return Результат выделения
 */
const std::string markStringInPos(const std::string& str, unsigned int markPos, char markChr = '^');

/*!
 * \brief Функция сравнения двух типов данных на равенство
 * \param [in] first            - первый тип данных
 * \param [in] second           - второй тип данных
 * \return Результат сравнения двух типов данных
 */
bool compareTwoDTypes(const DataType* first, const DataType* second);

/*!
 * \brief Функция получение набора слов, отделенных разделителями, из строки
 * \param [in] str                      - заданная строка
 * \param [in] notDelimitersRegexStr    - регулярное выражение для распознавания символов, которые не являются разделителями, в строковом представлении
 * \return Набор слов, отделенных разделителями
 */
const std::vector<std::string> splitString(const std::string& str, const std::string& notDelimitersRegexStr);
