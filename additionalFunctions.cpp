#define TEMPL_FUNCS_DEFINE
#include "additionalFunctions.h"

#include <iostream>
#include <algorithm>

std::regex isCorrectID = std::regex("([A-Za-z_]+[0-9A-Za-z_]*)");
std::regex isCorrectNamespaceStr = std::regex("(([A-Za-z_]+[0-9A-Za-z_]*)(#([A-Za-z_]+[0-9A-Za-z_]*))*)?");
std::regex isCorrectDataTypeStr("(\\*|\\&|\\[[0-9]*\\])*([_0-9A-Za-z]+(#[_0-9A-Za-z]+)*)");

std::vector<OperType> nonOverloadableOperations = { OPTYPE_SCOPE, OPTYPE_FUNCCALL, OPTYPE_METHCALL, OPTYPE_STATMETHCALL, OPTYPE_FIELDACCESS  };

std::vector<int> getWordsPosFromString(const std::string& inputString, const std::string& notDelimitersRegexStr) {
    std::vector<int> resultWordsPos;                            // Найденный набор позиций первых символов слов в исходной строке
    std::regex notDelimitersRegex(notDelimitersRegexStr);       // регулярное выражение для распознавания символов, которые не являются разделителями

    std::sregex_token_iterator extractWords( inputString.begin(), inputString.end(), notDelimitersRegex ); // Найти все подстроки исходной строки, которые отделены разделителями
    std::sregex_token_iterator end;

    std::for_each( extractWords, end, [&](const auto& extractWord) { resultWordsPos.push_back( extractWord.first - inputString.begin() ); } ); // Считать результатом набор позиций начал всех найденных подстрок в исходной строке

    return resultWordsPos;
}

const std::string markStringInPos(const std::string& str, unsigned int markPos, char markChr) {
    std::string result = str;

    if (str.back() != '\n') {
        result += "\n";
    }

    if (markPos < str.size()) {
        result += std::string(markPos, ' ') + markChr;
    }

    return result;
}

bool compareTwoDTypes(const DataType* first, const DataType* second) {
    if ( first != nullptr && second != nullptr ) {
        return (*first == *second);
    }
    else if ( first == nullptr && second == nullptr ) {
        return true;
    }
    else {
        return false;
    }
}

const std::vector<std::string> splitString(const std::string& str, const std::string& notDelimitersRegexStr)
{
    // Выделить из строки слова
    std::regex delimRegex(notDelimitersRegexStr);
    return { std::sregex_token_iterator(str.begin(), str.end(), delimRegex), std::sregex_token_iterator() };
}
