#include "../s21_decimal.h"

int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  if (!dst) return CONVERT_ERROR;

  int scale = s21_get_scale(src.bits[3]);
  while (scale-- > 0) {
    unsigned rem = 0;
    for (int i = 2; i >= 0; i--) {
      unsigned long temp = (unsigned long)rem * (1UL << 32) + src.bits[i];
      src.bits[i] = temp / 10;
      rem = temp % 10;
    }
  }

  int sign = s21_check_sign(src.bits[3]);
  unsigned val = src.bits[0];
  if (src.bits[1] || src.bits[2] || val > (sign ? INT_MAX + 1U : INT_MAX))
    return CONVERT_ERROR;

  *dst = sign ? -(int)val : (int)val;
  return OK;
}
