#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Функция умножения числа типа s21_big_decimal на 10

    @param[in] value Умножаемое
    @return Произведение типа s21_big_decimal
*/

s21_big_decimal s21_mul_big_by_ten(s21_big_decimal value) {
  return s21_add_big(s21_shift_big(value, 3, 'L'),
                     s21_shift_big(value, 1, 'L'));
}