/**************************************************************************************************************
 * @file errorInfo.h
 * @brief Описание класса информации об ошибках в работе программы
 * @author Greg
 **************************************************************************************************************/

#pragma once

#include <vector>
#include <set>
#include <string>
#include <variant>

#include "programCodes.h"

/*!
 * \brief Тип данных, хранящий информацию, поясняющий ошибку
 */
typedef std::vector< std::vector< std::variant< std::string, int, ErrorCode> > > ExplainErrorInfo;

/*!
 * \class AddErrorInfo
 * \brief Класс дополнительной информации, поясняющую ошибку в работе программы
 */
class AddErrorInfo {
  private:
      AddErrorCode addErrorCode;                                      ///< код вида дополнительной ошибки
      std::string stringInfo;                                         ///< дополнительная информация, поясняющая ошибку, в виде строки
      int intInfo;                                                    ///< дополнительная информация, поясняющая ошибку, в виде целого числа
      ErrorCode dtypeErrorCode;                                       ///< дополнительная информация, поясняющая ошибку в конвертации типа данных

  public:
      /*!
       * \brief Конструктор по умолчанию
       */
      AddErrorInfo();

      /*!
       * \brief Конструкор, заполняющий всю информацию об ошибке
       * \param [in] errorCode        - код вида дополнительной ошибки
       * \param [in] stringInfo       - дополнительная информация, поясняющая ошибку, в виде строки
       * \param [in] intInfo          - дополнительная информация, поясняющая ошибку, в виде целого числа
       * \param [in] dtypeErrorCode   - код ошибки при конвертации типа данных
       */
      AddErrorInfo(AddErrorCode addErrorCode, const std::string& stringInfo, int intInfo, ErrorCode dtypeErrorCode = ERR_NOERROR);

      /*!
       * \brief Получение кода вида дополнительной ошибки
       * \return код вида дополнительной ошибки
       */
      AddErrorCode getAddErrorCode() const;

      /*!
       * \brief Получение дополнительной информации, поясняющую ошибку, в виде строки
       * \return дополнительная информация, поясняющая ошибку, в виде строки
       */
      const std::string getStringInfo() const;

      /*!
       * \brief Получение дополнительной информации, поясняющую ошибку, в виде целого числа
       * \return дополнительная информация, поясняющая ошибку, в виде целого числа
       */
      int getIntInfo() const;

      /*!
       * \brief Получение кода ошибки типа данных
       * \return Код ошибки типа данных
       */
      ErrorCode getErrorCode() const;

      /*! Сравнение двух дополнительных информации ошибки на равенство
       * \param [in] other - дополнительная информация ошибки, с которым производится сравнение
       * \return результат сравнения двух дополнительных информации ошибки
       */
      bool operator==(const AddErrorInfo& other) const;

      /*!
       * \brief Сравнение двух дополнительных информации ошибки на условие того, что левый операнд меньше правого
       * \param [in] other - дополнительная информация ошибки, с которым производится сравнение
       * \return результат сравнения двух дополнительных информации ошибки
       */
      bool operator<(const AddErrorInfo& other) const;
};

/*!
 * \class ErrorInfo
 * \brief Класс описаний ошибок в работе программы
 */
class ErrorInfo {
  private:
      ErrorCode errorCode;                                  ///< код ошибки
      ExplainErrorInfo additionalInfo;                      ///< дополнительная информация, поясняющая ошибку

  public:
      /*!
       * \brief Конструктор по умолчанию
       */
      ErrorInfo();

      /*!
       * \brief Конструкор, заполняющий информацию об ошибке
       * \param [in] errorCode        - код ошибки
       * \param [in] additionalInfo   - дополнительная информация, поясняющая ошибку
       * \param [in] errorPositions   - набор позиций в строке выражения, в которых были обнаружены ошибки
       */
      ErrorInfo(ErrorCode errorCode, const ExplainErrorInfo& additionalInfo);

      /*!
       * \brief Деструктор
       */
      ~ErrorInfo();

      /*!
       * \brief Получение кода ошибки
       * \return Код ошибки
       */
      ErrorCode getErrorCode() const;

      /*!
       * \brief Получение дополнительной информации, поясняющая ошибку
       * \return Дополнительная информация, поясняющая ошибку, в виде вектора строк
       */
      const ExplainErrorInfo& getAdditionalInfo() const;

      /*!
       * \brief Сравнение двух описаний ошибок на условие того, что левый операнд меньше правого
       * \param [in] other - описание ошибки, с которым производится сравнение
       * \return результат сравнения двух описаний ошибок
       */
      bool operator<(const ErrorInfo& other) const;

      /*!
       * \brief Вывести информацию об ошибке
       */
      void print() const;

      /*!
       * \brief Конвертация в строку с сообщением об ошибке
       * \param [in] exprStr - строка с выражением
       */
      const std::string toString(const std::string& exprStr = "") const;

      /*!
       * \brief Присваение другого описания ошибки
       * \param [in] other - описание ошибки, значения которого будет присвоено
       */
      void operator=(const ErrorInfo& other);

      /*!
       * \brief Установка кода ошибки
       * \param [in] errorCode - код ошибки
       */
      void setErrorCode(const ErrorCode& errorCode);

      /*!
       * \brief Установка дополнительной информации об ошибке
       * \param [in] additionalInfo - дополнительная информация об ошибке
       */
      void setAdditionalInfo(const ExplainErrorInfo& additionalInfo);
};
