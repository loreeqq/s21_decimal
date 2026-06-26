#include "../s21_decimal.h"

s21_decimal s21_from_big_to_decimal(s21_big_decimal a) {
  int sign = s21_check_sign(a.bits[7]);
  s21_set_sign(&a.bits[7], 0);
  s21_decimal b = {0};
  int scale = s21_get_scale(a.bits[7]);
  // if overflow
  while ((scale > 0 && s21_is_overflow(a)) || scale > 28) {
    s21_big_decimal reminader = s21_div_big_by_ten(a, &a);
    s21_big_decimal five = {{5, 0, 0, 0, 0, 0, 0, 0}};
    if (s21_big_mantissa_is_equal(reminader, five)) {
      if (a.bits[0] & 1) {
        a = s21_add_big(a, (s21_big_decimal){{1, 0, 0, 0, 0, 0, 0, 0}});
      }
    } else if (s21_big_mantissa_is_greater(reminader, five)) {
      a = s21_add_big(a, (s21_big_decimal){{1, 0, 0, 0, 0, 0, 0, 0}});
    }
    scale--;
  }
  s21_set_sign(&a.bits[7], sign);
  for (int i = 0; i < 3; i++) b.bits[i] = a.bits[i];
  b.bits[3] = a.bits[7];
  s21_set_scale(&b.bits[3], scale);
  return b;
}
