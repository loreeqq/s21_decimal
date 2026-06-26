#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Функция деления числа типа s21_big_decimal на 10

    @param[in] value_1 Делимое
    @param[out] result Частное
    @return Частное типа s21_big_decimal
*/

s21_big_decimal s21_div_big_by_ten(s21_big_decimal value,
                                   s21_big_decimal* result) {
  s21_big_decimal divider = {{10, 0, 0, 0, 0, 0, 0, 0}};
  return s21_div_big(value, divider, result);
}