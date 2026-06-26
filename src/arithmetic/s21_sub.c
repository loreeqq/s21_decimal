#include "../s21_decimal.h"

/*!
    @ingroup ArithmeticOperators Арифметические операторы
    @authors balljacq
    @brief Функция вычитания двух чисел типа s21_decimal

    @param[in] value_1 Уменьшаемое
    @param[in] value_2 Вычитаемое
    @param[out] result Разность
    @return Код ошибки: 0 - ОК, 1 - INF, 2 - NEG_INF, 3 - DIV_BY_ZERO
*/

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  s21_set_sign(&(value_2.bits[3]), s21_check_sign(value_2.bits[3]) ? 0 : 1);
  return s21_add(value_1, value_2, result);
}
