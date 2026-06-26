#include "../s21_decimal.h"

int s21_big_mantissa_compare(s21_big_decimal value_1, s21_big_decimal value_2) {
  int result = 0;
  for (int i = 32 * 7 - 1; i >= 0 && result == 0; i--) {
    int bit1 = s21_check_bit(value_1, i);
    int bit2 = s21_check_bit(value_2, i);
    result = (bit1 < bit2) ? -1 : (bit1 > bit2) ? 1 : 0;
  }
  return result;
}