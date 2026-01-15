#include <iostream>
#include <vector>
#include <set>

#include "fileHandlerModule.h"
#include "analyzerModule.h"
#include "coreModule.h"
#include "exprNeedInfo.h"

#include <regex>

int main(int argc, char ** argv)
{
    std::set<ErrorInfo> errorsInfo;

    // Проверка наличия необходимых аргументов командной строки
    if ( argc < 7 || argc > 8 ) {
        errorsInfo.insert( ErrorInfo(ERR_CMD_000, { { argc } }) );
    }

    // Считывание вспомогательной информации для вычисления выражения...
    ExpressionNeededInfo exprNeedInfo;
    std::vector<EnumInfo*> enumsInfo;
    std::vector<CustomDataInfo*> customDataInfo;
    std::vector<FunctionInfo*> functionsInfo;
    std::vector<VariableInfo*> variablesInfo;

    //... Считывание перечислителей
    if (errorsInfo.empty()) {
        tinyxml2::XMLDocument enumsXmlDoc;

        readXMLTreeFromFile(argv[5], enumsXmlDoc, errorsInfo);

        if (errorsInfo.empty()) {
            enumsInfo = readEnumsInfoFromXML(enumsXmlDoc.FirstChild(), errorsInfo);

            if (errorsInfo.empty()) {
                exprNeedInfo.setEnumsInfo(enumsInfo);
            }
        }
    }
    //... Считывание пользовательских типов данных
    if (errorsInfo.empty()) {
        tinyxml2::XMLDocument customsXmlDoc;

        readXMLTreeFromFile(argv[4], customsXmlDoc, errorsInfo);

        if (errorsInfo.empty()) {
            customDataInfo = readCustomInfoFromXML(customsXmlDoc.FirstChild(), exprNeedInfo, errorsInfo);

            if (errorsInfo.empty()) {
                exprNeedInfo.setCustomDataInfo(customDataInfo);
            }
        }
    }
    //... Считывание функций
    if (errorsInfo.empty()) {
        tinyxml2::XMLDocument funcsXmlDoc;

        readXMLTreeFromFile(argv[3], funcsXmlDoc, errorsInfo);

        if (errorsInfo.empty()) {
            functionsInfo = readFuncsInfoFromXML(funcsXmlDoc.FirstChild(), exprNeedInfo, errorsInfo);

            if (errorsInfo.empty()) {
                exprNeedInfo.setFunctionsInfo(functionsInfo);
            }
        }
    }
    //... Считываний переменных
    if (errorsInfo.empty()) {
        tinyxml2::XMLDocument varsXmlDoc;

        readXMLTreeFromFile(argv[2], varsXmlDoc, errorsInfo);

        if (errorsInfo.empty()) {
            variablesInfo = readVarsInfoFromXML(varsXmlDoc.FirstChild(), exprNeedInfo, errorsInfo);

            if (errorsInfo.empty()) {
                exprNeedInfo.setVariablesInfo(variablesInfo);
            }
        }
    }
    //... Установка области видимости выражения
    if (errorsInfo.empty() && argc == 8) {
        std::vector<std::string> customDataInfoPath = splitString(argv[7], "[^\\#]+");
        CustomDataInfo* exprScope = exprNeedInfo.findCustomDataInfo(customDataInfoPath).back();

        if (exprScope != nullptr) {
            exprNeedInfo.setExprScope(exprScope);
        }
        else {
            errorsInfo.insert(ErrorInfo( ERR_EXPRSCOPEINFO_000, { { argv[7] } } ));
        }
    }

    // Проверка описания вспомогательной информации
    if (errorsInfo.empty()) { // Если при выполении предыдущих этапов программы не возникло ошибок
        exprNeedInfo.analyze( errorsInfo );
    }

    // Сборка дерева выражения
    ExpressionNode * exprTree = nullptr;    // дерево выражения
    std::string exprStr;                    // дерево выражения в строковом представлении

    readFileContent(argv[1], exprStr, errorsInfo);

    if (errorsInfo.empty()) { // Если при выполении предыдущих этапов программы не возникло ошибок
        if (exprStr != "") { // Если выражение было задано
            exprTree = makeExpressionTree(exprStr, exprNeedInfo, errorsInfo); // Собрать дерево выражения
        }
        else {
            errorsInfo.insert( errorsInfo.begin(), ErrorInfo( ERR_EXPR_STR_000, {} ) ); // Считать, что возникла ошибка, потому что было задано пустое выражение
        }
    }

    // Вычисление дерева выражения и поиск неверных узлов дерева выражения
    std::vector<ExpressionNode*> wrongNodes; // Набор неверных узлов

    if (errorsInfo.empty()) { // Если при выполении предыдущих этапов программы не возникло ошибок
        calculateExpressionTree(exprTree, exprNeedInfo, errorsInfo, wrongNodes); // Вычислить дерево выражения и найти в нем узлы, в которых пользователь допустил ошибку в указании типа данных
    }

    // Составить сообщения об ошибках
    std::string outputMessages;

    if (errorsInfo.empty()) { // Если при выполении предыдущих этапов программы не возникло ошибок
        for (const auto& wrongNode : wrongNodes) { // Для каждого найденного неверного узла дерева выражения
            outputMessages += outputReasonOfWrongNode(wrongNode, exprStr) + "\n"; // Добавить сообщение об ошибке в неверном узле к выходным сообщениям
        }
    }

    for (const auto& errorInfo : errorsInfo) { // Для каждой ошибки в работе программы
        outputMessages += errorInfo.toString(exprStr) + "\n"; // Добавить сообщение об ошибке в работе программы к выходным сообщениям
    }

    // Записать сообщения об ошибках в выходной файл
    if (argc >= 7) {
        if ( writeToFile(argv[6], "", errorsInfo, true) ) { // Если удалось открыть файл для записи
            if (!outputMessages.empty()) { // Если сообщения об ошибках были составлены
                writeToFile(argv[6], outputMessages, errorsInfo); // Записать сообщения об ошибках в выходной файл
            }
            else {
                writeToFile(argv[6], "No error in given expression.", errorsInfo); // Записать сообщение об отсутствии ошибок в выходной файл
            }
        }
        else {
            std::cerr << "Failed to open file \"" << argv[6] << "\" for writing." << std::endl;
        }
    }
    else {
        std::cerr << "Path to output file is unspecified." << std::endl;
    }

    // Очистить память, выделенную под...
    //... вспомогательную информацию, необходимую для конфертации дерева выражения
    exprNeedInfo.clear();

    //... дерево выражения, если дерево выражения было собрано
    if (exprTree != nullptr) {
        delete exprTree;
    }

    return 0;
}

