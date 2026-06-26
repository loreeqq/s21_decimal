#include "../s21_decimal.h"

void s21_set_scale(unsigned* bits, unsigned scale) {
  *bits = (*bits & 0xFF00FFFF) | (scale << 16);
}
