#include "../s21_decimal.h"

s21_big_decimal s21_decimal_to_big(s21_decimal a) {
  s21_big_decimal b = {{0, 0, 0, 0, 0, 0, 0, 0}};
  for (int i = 0; i < 3; i++) b.bits[i] = a.bits[i];
  b.bits[7] = a.bits[3];
  return b;
}
