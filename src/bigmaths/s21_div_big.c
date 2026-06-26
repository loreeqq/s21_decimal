#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Функция деления двух чисел типа s21_big_decimal

    @param[in] divisible Делимое
    @param[in] divider Делитель
    @param[out] result Частное
    @return Частное типа s21_big_decimal
*/

s21_big_decimal s21_div_big(s21_big_decimal divisible, s21_big_decimal divider,
                            s21_big_decimal* result) {
  s21_big_decimal remainder = {{0, 0, 0, 0, 0, 0, 0, 0}};
  int delta = s21_get_width(divisible) + 1;
  for (int i = 0; i < 7; i++) {
    result->bits[i] = 0;
  }
  while (delta) {
    remainder = s21_shift_big(remainder, 1, 'L');
    s21_set_bit(&remainder, 0, s21_check_bit(divisible, --delta));

    if (s21_big_mantissa_is_greater_or_equal(remainder, divider)) {
      remainder = s21_sub_big(remainder, divider);
      *result = s21_shift_big(*result, 1, 'L');
      s21_set_bit(result, 0, 1);
    } else {
      *result = s21_shift_big(*result, 1, 'L');
    }
  }
  return remainder;
}