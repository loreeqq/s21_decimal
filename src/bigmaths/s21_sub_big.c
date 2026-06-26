#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Вычитание двух чисел типа s21_big_decimal

    @param[in] value_1 Уменьшаемое
    @param[in] value_2 Вычитаемое
    @return Разность типа s21_big_decimal
*/

s21_big_decimal s21_sub_big(s21_big_decimal value_1, s21_big_decimal value_2) {
  s21_big_decimal result = {{0, 0, 0, 0, 0, 0, 0, 0}};
  int debt = 0, sum = 0;
  for (int i = 0; i < 32 * 7; i++) {
    sum = s21_check_bit(value_1, i) - s21_check_bit(value_2, i) - debt;
    debt = sum < 0 ? 1 : 0;
    s21_set_bit(&result, i, sum % 2);
  }
  result.bits[7] = value_1.bits[7];
  return result;
}