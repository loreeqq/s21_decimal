#include "../s21_decimal.h"

int s21_is_overflow(s21_big_decimal value) {
  int ret = 0;
  for (int i = 3; i < 7; i++) {
    if (value.bits[i] != 0) {
      ret = 1;
    }
  }
  return ret;
}
