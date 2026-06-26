#include "../s21_decimal.h"

void s21_set_bit(s21_big_decimal* a, int num, int choice) {
  a->bits[num / 32] = choice ? a->bits[num / 32] | (1 << (num % 32))
                             : a->bits[num / 32] & ~(1 << (num % 32));
}
