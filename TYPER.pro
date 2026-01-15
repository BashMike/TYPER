TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
	../__library/tinyxml2.cpp \
	additionalFunctions.cpp \
    allDictionaries.cpp \
	analyzerModule.cpp \
	coreModule.cpp \
	dataType.cpp \
	errorInfo.cpp \
	exprNeedInfo.cpp \
	exprNode.cpp \
	fileHandlerModule.cpp \
	main.cpp \
	personalDebugTools.cpp \
    rules.cpp

HEADERS += \
	../__library/tinyxml2.h \
    TinyXML/tinystr.h \
    TinyXML/tinyxml.h \
    additionalFunctions.h \
    allDictionaries.h \
    analyzerModule.h \
    coreModule.h \
    dataType.h \
    errorInfo.h \
    exprNeedInfo.h \
    exprNode.h \
    fileHandlerModule.h \
    personalDebugTools.h \
    programCodes.h \
    rules.h

DISTFILES += \
    customDataInfo.xml \
    enumsInfo.xml \
    expression.txt \
    funcsInfo.xml \
    output.txt \
    tasks.txt \
    varsInfo.xml
