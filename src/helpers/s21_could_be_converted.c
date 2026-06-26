#include "../s21_decimal.h"

int s21_could_be_converted(s21_big_decimal value) {
  int ret = OK;
  int sign = s21_check_sign(value.bits[7]);
  s21_set_sign(&value.bits[7], 0);
  int scale = s21_get_scale(value.bits[7]);
  // if overflow
  while (scale > 0 && s21_is_overflow(value)) {
    s21_big_decimal reminader = s21_div_big_by_ten(value, &value);
    s21_big_decimal five = {{5, 0, 0, 0, 0, 0, 0, 0}};
    if (s21_big_mantissa_is_equal(reminader, five)) {
      if (value.bits[0] & 1) {
        value = s21_add_big(value, (s21_big_decimal){{1, 0, 0, 0, 0, 0, 0, 0}});
      }
    } else if (s21_big_mantissa_is_greater(reminader, five)) {
      value = s21_add_big(value, (s21_big_decimal){{1, 0, 0, 0, 0, 0, 0, 0}});
    }
    scale--;
  }
  if (s21_is_overflow(value)) {
    if (sign) {
      ret = NEG_INF;
    } else {
      ret = INF;
    }
  }
  return ret;
}
