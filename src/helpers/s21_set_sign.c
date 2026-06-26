#include "../s21_decimal.h"

void s21_set_sign(unsigned* value, int choice) {
  *value = choice ? *value | (choice << 31) : *value & ~(1 << 31);
}
