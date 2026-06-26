#include "../s21_decimal.h"

s21_big_decimal s21_add_big(s21_big_decimal value_1, s21_big_decimal value_2) {
  s21_big_decimal result = {{0, 0, 0, 0, 0, 0, 0, 0}};
  int memory = 0, sum = 0;
  for (int i = 0; i < 32 * 7; i++) {
    sum = s21_check_bit(value_1, i) + s21_check_bit(value_2, i) + memory;
    memory = sum > 1 ? 1 : 0;
    s21_set_bit(&result, i, sum % 2);
  }
  result.bits[7] = value_1.bits[7];
  return result;
}