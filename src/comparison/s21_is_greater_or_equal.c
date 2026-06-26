#include "../s21_decimal.h"

/*!
    @ingroup ComparisonOperators Операторы Сравнения
    @authors lucindap
    @brief Функция, проверяющая, является ли первое число типа s21_decimal
   больше либо равно второго

    @param[in] value_1 Первое число
    @param[in] value_2 Второе число
    @return Код ошибки: 0 - FALSE, 1 - TRUE
*/

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_compare_decimals(value_1, value_2) >= 0;
}
