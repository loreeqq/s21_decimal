#include "../s21_decimal.h"

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  int res = OK;
  if (s21_is_inf(src) || s21_is_nan(src) || !dst) return CONVERT_ERROR;

  memset(dst, 0, sizeof(*dst));
  char buf[16];
  snprintf(buf, sizeof(buf), "%.6e", src);

  int exp = 0, sign = 0, scale = 0;
  unsigned num = 0;
  for (char* p = buf; *p; p++) {
    if (*p == '-')
      sign = 1;
    else if (*p >= '0' && *p <= '9')
      num = num * 10 + (*p - '0');
    else if (*p == 'e')
      exp = atoi(p + 1);
  }

  scale = -exp + 6;
  dst->bits[0] = num;
  if (sign) s21_set_sign(&dst->bits[3], 1);

  s21_decimal scaled = s21_increase_scale_to_zero(*dst, &scale, &res);
  if (!res) scaled = s21_decrease_scale_to_zero(scaled, &scale, &res);

  if (!res && scale >= 0 && scale <= 28) {
    *dst = scaled;
    s21_set_scale(&dst->bits[3], scale);
  } else {
    memset(dst, 0, sizeof(*dst));
    res = CONVERT_ERROR;
  }
  return res;
}
