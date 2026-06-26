#include "../s21_decimal.h"

int s21_check_sign(unsigned value) { return (value >> 31) & 1; }
