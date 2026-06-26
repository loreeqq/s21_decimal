#include "../s21_decimal.h"

int s21_get_scale(unsigned value) { return (value >> 16) & 255; }
