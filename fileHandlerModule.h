/**************************************************************************************************************
 * @file fileHandlerModule.h
 * @brief Основные функции работы со считыванием входных данных
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <string>

#include "exprNeedInfo.h"
#include "../__library/tinyxml2.h"

/*!
 * \brief Функция чтения содержимого файла
 * \param [in] filePath                             - путь к файлу для чтения
 * \param [out] fileContent                         - полученное содержимое файла
 * \param [out] errorsInfo                          - набор ошибок чтения файла
 */
void readFileContent(const std::string& filePath, std::string& fileContent, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция записи данных в файл
 * \param [in] filePath                             - путь к файлу для записи
 * \param [in] fileContent                          - входные данные для записи в файл
 * \param [out] errorsInfo                          - набор ошибок чтения файла
 * \param [in] overwrite                            - признак перезаписи содержимого файла
 * \return Признак успешности открытия файла
 */
bool writeToFile(const std::string& filePath, const std::string& fileContent, std::set<ErrorInfo>& errorsInfo, bool overwrite = false);

/*!
 * \brief Функция чтения XML дерева из файла
 * \param [in] xmlFilePath                          - путь к файлу XML для чтения
 * \param [out] xmlDoc                              - выходное XML дерево
 * \param [out] errorsInfo                          - набор ошибок чтения XML дерева из файла
 */
void readXMLTreeFromFile(const std::string& xmlFilePath, tinyxml2::XMLDocument& xmlDoc, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция выделения информации о переменных / полей пользовательского типа данных из содержимого XML файла
 * \param [in] xmlNode                              - XML дерево с описанием переменных / полей
 * \param [in] exprNeedInfo                         - описание дополнительной информации, необходимой для конвертации типа данных переменных / полей
 * \param [out] errorsInfo                          - набор описаний ошибок при чтении файла
 * \param [in] namespaceStr                         - наименование области видимости (используется, если происходит считывание полей пользовательского типа данных)
 * \param [in] customName                           - имя класса, у которого считываются поля (пустое, если считываются переменные)
 * \return Набор информации о переменных
 */
const std::vector<VariableInfo*> readVarsInfoFromXML(const tinyxml2::XMLNode* xmlNode, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo, const std::string& namespaceStr = "", const std::string& customName = "");

/*!
 * \brief Функция выделения информации о функциях из содержимого XML файла
 * \param [in] xmlNode                              - XML дерево с описанием функций
 * \param [in] exprNeedInfo                         - описание дополнительной информации, необходимой для конвертации типов данных возвращемых значений и формальных параметров функций / методов
 * \param [out] errorsInfo                          - набор описаний ошибок при чтении файла
 * \param [in] namespaceStr                         - наименование области видимости (используется, если происходит считывание методов пользовательского типа данных)
 * \param [in] customName                           - имя класса, у которого считываются методы (пустое, если считываются функции)
 * \return Набор информации о функциях
 */
const std::vector<FunctionInfo*> readFuncsInfoFromXML(const tinyxml2::XMLNode* xmlNode, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo, const std::string& namespaceStr = "", const std::string& customName = "");

/*!
 * \brief Функция выделения информации о пользовательских типов данных из содержимого XML файла
 * \param [in] xmlNode                              - XML дерево с описанием пользовательских типов данных
 * \param [in] exprNeedInfo                         - описание дополнительной информации, необходимой для конвертации типов данных полей и возвращемых значений и формальных параметров методов
 * \param [out] errorsInfo                          - набор описаний ошибок при чтении файла
 * \return Набор информации о пользовательских типах данных
 */
const std::vector<CustomDataInfo*> readCustomInfoFromXML(const tinyxml2::XMLNode* xmlNode, const ExpressionNeededInfo& exprNeedInfo, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция связывания пользовательских типов данных (расстановка родителей и внутренних объектов)
 * \param [in, out] customDataInfo                  - набор пользовательских типов данных
 * \param [in] customDataXmlPos;                    - набор позиций описаний пользовательских типов данных, приведенных в XML файле
 * \param [in] xmlFileName                          - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \param [out] errorsInfo                          - набор ошибок связывания пользовательских типов данных
 * \return Признак успешности связывания пользовательских типов данных
 */
bool linkCustomDataInfo(std::vector<CustomDataInfo*> customDataInfo, const std::vector<int>& customDataXmlPos, const std::string& xmlFileName, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция установки внутренних объектов пользовательских типов данных
 * \param [in, out] customDataBlockByNamespace      - набор блоков пользовательских типов данных, распределенных по наименованиям областей видимости
 * \param [in] customDataXmlPos;                    - набор позиций описаний пользовательских типов данных, приведенных в XML файле
 * \param [in] xmlFileName                          - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \param [out] errorsInfo                          - набор ошибок установки внутренних объектов пользовательских типов данных
 * \return Признак успешности установки внутренних объектов пользовательских типов данных
 */
bool linkCustomDataInnerObjs(std::vector< std::pair<CustomDataInfo*, std::vector<CustomDataInfo*>> > customDataBlocksByNamespace, const std::vector< std::vector<int> >& customDataXmlPos, const std::string& xmlFileName, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция установки родителей пользовательских типов данных
 * \param [in, out] customDataInfo                  - набор пользовательских типов данных
 * \param [in] customDataXmlPos;                    - набор позиций описаний пользовательских типов данных, приведенных в XML файле
 * \param [in] xmlFileName                          - имя файла XML (необходим, чтобы было понятно в каком файле возникла ошибка)
 * \param [out] errorsInfo                          - набор ошибок установки родителей пользовательских типов данных
 * \return Признак успешности установки родителей пользовательских типов данных
 */
bool linkCustomDataParents(std::vector<CustomDataInfo*> customDataInfo, const std::vector<int>& customDataXmlPos, const std::string& xmlFileName, std::set<ErrorInfo>& errorsInfo);

/*!
 * \brief Функция выделения информации о перечислимых типов данных из содержимого XML файла
 * \param [in] xmlNode                              - XML дерево с описанием перечислимых типов данных
 * \param [out] errorsInfo                          - набор описаний ошибок при чтении файла
 * \return Набор информации о перечислимых типах данных
 */
const std::vector<EnumInfo*> readEnumsInfoFromXML(const tinyxml2::XMLNode* xmlNode, std::set<ErrorInfo>& errorsInfo);
