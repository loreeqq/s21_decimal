#include "../s21_decimal.h"

int s21_check_bit(s21_big_decimal a, int num) {
  return (a.bits[num / 32] >> (num % 32)) & 1;
}
