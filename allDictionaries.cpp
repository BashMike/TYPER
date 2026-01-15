#include "allDictionaries.h"

std::map< MainDataType, std::string > mainDataTypeDict = {
    { DT_NONE, "<EMPTY>" },                     ///< пустой тип данных
    { DT_ERROR, "<ERROR>" },                    ///< ошибочный тип данных

    { DT_VOID, "void" },                        ///< тип данных void
    { DT_BOOL, "bool" },                        ///< логический тип данных
    { DT_INT, "int" },				///< целочисленный тип данных
    { DT_FLOAT, "float" },			///< дробный тип

    { DT_CLASS, "class" },                      ///< пользовательский тип данных class
    { DT_UNION, "union" },                      ///< пользовательский тип данных union
    { DT_STRUCT, "struct" },                    ///< пользовательский тип данных struct
    { DT_ENUM, "enum" }                         ///< пользовательский тип данных "перечисление"
};

std::map< ErrorCode, std::string > errorCodeDict = {
    { ERR_NOERROR, "no error" },                                                                                                        ///< код ошибки по умолчанию при создании описания ошибки

    // Коды ошибок, связанные с командной строкой
    { ERR_CMD_000, "wrong command line argument count" },                                                                               ///< ошибка неверного числа аргументов

    // Коды ошибок, связанные с работой с...
    //... всех файлов
    { ERR_FILE_000, "failed to open file for reading" },                                                                                ///< ошибка открытия файла для чтения
    { ERR_FILE_001, "failed to open file for writing" },                                                                                ///< ошибка открытия файла для записи

    //... отдельно XML файлов
    { ERR_FILE_XML_000, "failed to get XML tree from file" },                                                                           ///< ошибка получения XML дерева из XML файла

    { ERR_FILE_XML_001, "wrong XML node in XML tree" },                                                                                 ///< ошибка наличия неизвестного узла в XML дереве
    { ERR_FILE_XML_002, "XML node mustn\'t have child nodes" },                                                                         ///< ошибка наличия дочерних узлов у узла XML дерева, у которого не должно быть дочерних узлов

    { ERR_FILE_XML_003, "XML node doesn\'t have XML attribute" },                                                                ///< ошибка наличия нескольких одинаковых аттрибутов узла в XML дерев
    { ERR_FILE_XML_004, "XML node has unknown XML attribute" },                                                                         ///< ошибка наличия неизвестного аттрибута узла в XML дереве

    { ERR_FILE_XML_005, "XML tree has duplicates of XML node" },                                                                        ///< ошибка дублирования узла в XML дереве

    // Коды ошибок переменных, связанные с...
    //... отдельными переменными
    { ERR_VARINFO_ONE_000, "variable has incorrect name" },                                                                             ///< ошибка некорректно заданного имени переменной
    { ERR_VARINFO_ONE_001, "variable has incorrect data type" },                                                                        ///< ошибка некорректно заданного типа данных переменной
    { ERR_VARINFO_ONE_002, "variable\'s name is C++ keyword" },                                                                         ///< ошибка принадлежности имени переменной к набору зарезервированных ключевых слов

    //... всеми переменными вместе
    { ERR_VARINFO_ALL_000, "several variables with same name" },                                                                        ///< ошибка наличия нескольких переменных с одинаковыми именами

    // Коды ошибок функций, связанные с...
    //... отдельными функциями
    { ERR_FUNCINFO_ONE_000, "function has incorrect name" },                                                                            ///< ошибка некорректно заданного имени функции
    { ERR_FUNCINFO_ONE_001, "function has incorrect return data type" },                                                                ///< ошибка некорректно заданного типа данных возвращаемого значения функции
    { ERR_FUNCINFO_ONE_002, "function has incorrect formal paramter\'s data type" },                                                    ///< ошибка некорректно заданного типа данных формального параметра функции
    { ERR_FUNCINFO_ONE_003, "function has predefined formal parameter before non-predefined formal parameter" },                        ///< ошибка наличия формального параметра функции без значения по умолчанию после формального параметра со значением по умолчанию
    { ERR_FUNCINFO_ONE_004, "function\'s name is C++ keyword" },                                                                        ///< ошибка принадлежности имени функции к набору зарезервированных ключевых слов

    //... всеми функциями вместе
    { ERR_FUNCINFO_ALL_000, "several identical functions" },                                                                            ///< ошибка наличия нескольких одинаковых функций

    // Коды ошибок пользовательскими типов данных, связанные с...
    //... отдельными пользовательскими типов данных...
    //... ... общие ошибки описания
    { ERR_CUSTOMINFO_ONE_000, "custom data has incorrect name" },                                                                       ///< ошибка некорректности имени пользовательского типа данных
    { ERR_CUSTOMINFO_ONE_001, "custom data has incorrect type" },                                                                       ///< ошибка некорректности типа пользовательского типа данных
    { ERR_CUSTOMINFO_ONE_002, "custom data has incorrect namespace" },                                                                  ///< ошибка некорректности наименования области видимости пользовательского типа данных
    { ERR_CUSTOMINFO_ONE_003, "custom data\'s name is C++ keyword" },                                                                   ///< ошибка принадлежности имени пользовательского типа данных к набору зарезервированных ключевых слов
    { ERR_CUSTOMINFO_ONE_004, "custom data has unknown namespace" },                                                                    ///< ошибка наименования неизвестной области видимости пользовательского типа данных

    { ERR_CUSTOMINFO_ALL_000, "several custom data with same name in one namespace" },                                                  ///< ошибка наличия нескольких пользовательских типов данных с одинаковыми именами

    //... ... ошибки, связанные с полями
    { ERR_CUSTOMINFO_FIELD_ONE_000, "custom data\'s field name has incorrect name" },                                                   ///< ошибка некорректно заданного имени поля пользовательского типа данных
    { ERR_CUSTOMINFO_FIELD_ONE_001, "custom data\'s field name has incorrect data type" },                                              ///< ошибка некорректно заданного типа данных поля пользовательского типа данных
    { ERR_CUSTOMINFO_FIELD_ONE_002, "custom data\'s field has data type of it\'s custom data" },                                        ///< ошибка наличия статического поля, которое имеет имя пользовательского типа данных, которому поле принадлежит
    { ERR_CUSTOMINFO_FIELD_ONE_003, "custom data\'s field\'s name is C++ keyword" },                                                    ///< ошибка принадлежности имени поля пользовательского типа данных к набору зарезервированных ключевых слов

    { ERR_CUSTOMINFO_FIELD_ALL_000, "several custom data\'s field\'s with same name" },                                                 ///< ошибка наличия нескольких одинаковых полей у пользовательского типа данных

    //... ... ошибки, связанные с методами
    { ERR_CUSTOMINFO_METHOD_ONE_000, "custom data\'s method has incorrect name" },                                                      ///< ошибка некорректно заданного имени метода
    { ERR_CUSTOMINFO_METHOD_ONE_001, "custom data\'s method has incorrect return data type" },                                          ///< ошибка некорректно заданного типа данных возвращаемого значения метода
    { ERR_CUSTOMINFO_METHOD_ONE_002, "custom data\'s method has incorrect formal parameter\'s data type" },                             ///< ошибка некорректно заданного типа данных формального параметра метода
    { ERR_CUSTOMINFO_METHOD_ONE_003, "custom data\'s method has predefined formal parameter before non-predefined formal parameter" },  ///< ошибка наличия формального параметра метода без значения по умолчанию после формального параметра со значением по умолчанию
    { ERR_CUSTOMINFO_METHOD_ONE_004, "custom data\'s method\'s name is C++ keyword" },                                                  ///< ошибка принадлежности имени метода пользовательского типа данных к набору зарезервированных ключевых слов

    { ERR_CUSTOMINFO_METHOD_ALL_000, "several identical custom data\'s methods" },                                                      ///< ошибка наличия нескольких одинаковых методов у пользовательского типа данных

    //... ... ошибки, связанные с родителями
    { ERR_CUSTOMINFO_PARENT_000, "custom data\'s parent has incorrect name" },                                                          ///< ошибка некорректно заданного имени родителя пользовательского типа данных
    { ERR_CUSTOMINFO_PARENT_001, "custom data\'s parent doesn\'t exist" },                                                              ///< ошибка несуществующего родителя пользовательского типа данных
    { ERR_CUSTOMINFO_PARENT_002, "Several identical custom data\'s parents" },                                                          ///< ошибка дублирования указания родителя
    { ERR_CUSTOMINFO_PARENT_003, "custom data\'s parent is union" },                                                                    ///< ошибка наличие родителей у пользовательского типа данных "объединение"
    { ERR_CUSTOMINFO_PARENT_004, "union has parents" },                                                                                 ///< ошибка наличия родителя "объединение" у пользовательского типа данных
    { ERR_CUSTOMINFO_PARENT_005, "custom data\'s parent is it\'s custom data" },                                                        ///< ошибка указание пользовательского типа данных в качестве своего же родителя
    { ERR_CUSTOMINFO_PARENT_006, "custom data has parents cycle" },                                                                     ///< ошибка наличия циклов в связки родителей
    { ERR_CUSTOMINFO_PARENT_007, "custom data\'s parent\'s name is C++ keyword" },                                                      ///< ошибка принадлежности имени родителя пользовательского типа данных к набору зарезервированных ключевых слов

    //... всеми пользовательскими типами данных вместе

    // Коды ошибок перечислимых типов данных, связанные с...
    //... отдельными перечислимыми типов данных
    { ERR_ENUMINFO_ONE_000, "enum has incorrect name" },                                                                                ///< ошибка некорректно заданного имени перечислимого типа данных
    { ERR_ENUMINFO_ONE_001, "enum\'s enumerator has incorrect name" },                                                                  ///< ошибка некорректно заданного имени перечислителя перечислимого типа данных
    { ERR_ENUMINFO_ONE_002, "enum\'s name is C++ keyword" },                                                                            ///< ошибка принадлежности имени перечислимого типа данных к набору зарезервированных ключевых слов
    { ERR_ENUMINFO_ONE_003, "enum\'s enumerator\'s name is C++ keyword" },                                                              ///< ошибка принадлежности имени перечислителя перечислимого типа данных к набору зарезервированных ключевых слов

    //... всеми перечислимыми типами данных вместе
    { ERR_ENUMINFO_ALL_000, "several enums with same name" },                                                                           ///< ошибка наличия двух перечислимых типов данных с одинаковыми именами
    { ERR_ENUMINFO_ALL_001, "enum\'s enumerator has name of existing enum" },                                                           ///< ошибка наличия перечислителя, имя которого совпадает с именем произвольного перечисления
    { ERR_ENUMINFO_ALL_002, "several enumerators with same name" },                                                                     ///< ошибка наличия двух перечислителей с одинаковыми именами

    // Коды ошибок всех описаний вспомогательной информации...
    { ERR_GLOBALINFO_VARS_AND_FUNCS_000, "variable and function have same name" },                                                      ///< ошибка наличия переменной и функции с одинаковым именем
    { ERR_GLOBALINFO_CUSTOM_AND_ENUMS_000, "custom data and enum have same name" },                                                     ///< ошибка наличия пользовательского типа данных и перечислимого типа данных с одинаковыми именами

    // Коды ошибок области видимости выражения
    { ERR_EXPRSCOPEINFO_000, "expression\' scope doesn\'t exist" },                                                                     ///< ошибка наличия неизвестной области видимости выражения

    // Коды ошибок, связанные с типом данных
    { ERR_DTYPE_000, "sequence of symbols isn\'t a data type" },                                                                        ///< ошибка конвертации типа данных (дана последовательность символов, неявляющийся типом данных)
    { ERR_DTYPE_001, "failed to convert main data type of given data type" },                                                           ///< ошибка конвертации типа данных (базовый или пользовательский тип данных не распознан)
    { ERR_DTYPE_002, "data type contains reference of reference" },                                                                     ///< ошибка конвертации типа данных (ссылка на ссылку или массив)
    { ERR_DTYPE_003, "data type contains pointer to reference or array" },                                                              ///< ошибка конвертации типа данных (указатель на ссылку или массив из ссылок)
    { ERR_DTYPE_004, "data type contains array with empty size" },                                                                      ///< ошибка конвертации типа данных (не указан размер массива для типа данных или размер равен нулю)
    { ERR_DTYPE_005, "data type of formal parameter contains array with empty size" },                                                  ///< ошибка конвертации типа данных формального параметра функции (не указан размер массива для типа данных или размер равен нулю)

    // Коды ошибок, связанные со строковым представлением заданного выражения...
    //... общие ошибки
    { ERR_EXPR_STR_000, "given empty expression" },                                                                                     ///< ошибка пустоты строки с выражением
    { ERR_EXPR_STR_001, "expression contains unknown sequence of symbols" },                                                            ///< ошибка наличия в выражении неизвестной последовательности символов
    { ERR_EXPR_STR_002, "expression contains two operands which are not connected to operator" },                                       ///< ошибка наличия двух несвязанных операцией операндов
    { ERR_EXPR_STR_003, "expression contains operator which doesn\'t have enough operands" },                                           ///< ошибка отсутствия необходимого количества операндов для операции
    { ERR_EXPR_STR_004, "expression node has unknown or incorrect data type" },                                                         ///< ошибка несуществующего или некорректно указанного пользователем типа данных узла-значения, узла-переменной или узла-операции внутри выражения
    { ERR_EXPR_STR_005, "expression node doesn't have expected data type setted by user when it must have" },                           ///< ошибка отсутсвия указания типа данных у узла, у которого должен быть указан тип данных
    { ERR_EXPR_STR_006, "expression node has expected data type setted by user when it mustn't have" },                                 ///< ошибка указания типа данных у узла, у которого не должен быть указан тип данных

    // Коды ошибок, связанные с вычислением типа данных выражения, состоящего из базовой операции
    { ERR_EXPR_CALC_BASE_000, "operator has incompatible operands" },                                                                   ///< ошибка несовместимости типов данных операндов в контексте заданной операции

    // Коды ошибок, связанные с вычислением типа данных выражения, состоящего из пользовательской операции
    //... ошибки с функциями
    { ERR_EXPR_CALC_FUNC_000, "unknown function call" },                                                                                ///< ошибка вызова несуществующей функции
    { ERR_EXPR_CALC_FUNC_001, "function call with unequal arguments count" },                                                           ///< ошибка вызова функции с неравным количеством входных аргументов
    { ERR_EXPR_CALC_FUNC_002, "function call with incompatible data type" },                                                            ///< ошибка вызова функции с неконвертируемыми входными аргументами
    { ERR_EXPR_CALC_FUNC_003, "ambigious function call" },                                                                              ///< ошибка неопределенного вызова перегруженной функции

    //... ошибки с методами и ошибки со статическими методами
    { ERR_EXPR_CALC_METHOD_000, "ambigious method call from several namespaces" },                                                      ///< ошибка неопределенного вызова метода, которая находится у разных родителей пользовательского типа данных

    //... ошибки с полями пользовательских типов данных
    { ERR_EXPR_CALC_FDACCS_000, "non-object member access" },                                                                           ///< ошибка обращения к полю (сущность не является объектом некоторого пользовательского типа данных)
    { ERR_EXPR_CALC_FDACCS_001, "unknown field access" },                                                                               ///< ошибка обращения к полю (несуществующее поле пользовательского типа данных)
    { ERR_EXPR_CALC_FDACCS_002, "ambigious field access" },                                                                             ///< ошибка обращения к полю (неопределенное обращение к полю)

    //... ошибки с областями видимости
    { ERR_EXPR_CALC_SCOPE_000, "member access of unknown scope" },                                                                      ///< ошибка обращения к неизвестной области видимости
    { ERR_EXPR_CALC_SCOPE_001, "scope doesn\'t have given member" },                                                                    ///< ошибка отсутствия некоторого элемента внутри области видимости
    { ERR_EXPR_CALC_SCOPE_002, "ambigous scope\'s member access" },                                                                     ///< ошибка неопределенного обращения к элементу области видимости
};

std::map< std::string, BinArithmOperation > binArithmTypeDict = {
    { "+", OP_PLUS },                                       ///< бинарная операция +
    { "-", OP_MINUS },                                      ///< бинарная операция -
    { "*", OP_MULT },                                       ///< бинарная операция *
    { "/", OP_DIV }                                         ///< операция /
};

std::map< std::string, UnArithmOperation > unArithmTypeDict = {
    { "#+", OP_UPLUS },                                     ///< унарная операция +
    { "#-", OP_UMINUS }                                     ///< унарная операция -
};

std::map< std::string, UnIntArithmOperation > unIntArithmTypeDict = {
    { "++_", OP_INC_PREF },                                 ///< префиксная операция ++
    { "--_", OP_DEC_PREF },                                 ///< префиксная операция --
    { "_++", OP_INC_POST },                                 ///< постфиксная операция ++
    { "_--", OP_DEC_POST }                                  ///< постфиксная операция --
};

std::map< std::string, AssignOperation > assignTypeDict = {
    { "=", OP_ASSIGN },                                     ///< операция =
    { "+=", OP_ASGNPLUS },                                  ///< операция +=
    { "-=", OP_ASGNMINUS },                                 ///< операция -=
    { "*=", OP_ASGNMULT },                                  ///< операция *=
    { "/=", OP_ASGNDIV },                                   ///< операция /=

    { "%=", OP_ASGNMOD },                                   ///< операция %=

    { "&=", OP_ASGNBITAND },                                ///< операция &=
    { "|=", OP_ASGNBITOR },                                 ///< операция |=
    { "^=", OP_ASGNBITXOR },                                ///< операция ^=
    { "<<=", OP_ASGNBITSHL },                               ///< операция <<=
    { ">>=", OP_ASGNBITSHR }                                ///< операция >>=
};

std::map< std::string, BinBitwiseOperation > binBitwiseTypeDict = {
    { "&", OP_BITAND },                                     ///< операция &
    { "|", OP_BITOR },                                      ///< операция |
    { "^", OP_BITXOR },                                     ///< операция ^
    { "<<", OP_BITSHL },                                    ///< операция <<
    { ">>", OP_BITSHR }                                     ///< операция >>
};

std::map< std::string, BinLogicOperation > binLogicTypeDict = {
    { "&&", OP_LOGAND },                                    ///< операция &&
    { "||", OP_LOGOR }                                      ///< операция ||
};

std::map< std::string, CompareOperation > compareTypeDict = {
    { "==", OP_CMPEQU },                                    ///< операция ==
    { "!=", OP_CMPNOTEQU },                                 ///< операция !=
    { "<", OP_CMPLESS },                                    ///< операция <
    { ">", OP_CMPMORE },                                    ///< операция >
    { "<=", OP_CMPLESSEQU },                                ///< операция <=
    { ">=", OP_CMPMOREEQU }                                 ///< операция >=
};
