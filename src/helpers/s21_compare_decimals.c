#include "../s21_decimal.h"

int s21_compare_decimals(s21_decimal value_1, s21_decimal value_2) {
  int sign1 = s21_check_sign(value_1.bits[3]);
  int sign2 = s21_check_sign(value_2.bits[3]);
  s21_big_decimal big_value_1 = s21_decimal_to_big(value_1);
  s21_big_decimal big_value_2 = s21_decimal_to_big(value_2);
  s21_normalize_big(&big_value_1, &big_value_2);
  int comparison_result = 0;
  if (sign1 != sign2) {
    comparison_result = (sign1 > sign2) ? -1 : 1;
  } else {
    int mantissa_comparison =
        s21_big_mantissa_compare(big_value_1, big_value_2);
    if (sign1 == 1) {
      mantissa_comparison = -mantissa_comparison;
    }
    comparison_result = mantissa_comparison;
  }
  return comparison_result;
}
