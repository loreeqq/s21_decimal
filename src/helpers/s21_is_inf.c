#include "../s21_decimal.h"

int s21_is_inf(float src) {
  unsigned tmp;
  memcpy(&tmp, &src, 4);
  return (tmp & 0x7FFFFFFF) == 0x7F800000;
}
