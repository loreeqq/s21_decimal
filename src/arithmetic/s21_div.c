#include "../s21_decimal.h"

/*!
    @ingroup ArithmeticOperators Арифметические операторы
    @authors balljacq
    @brief Функция вычитания двух чисел типа s21_decimal

    @param[in] value_1 Делимое
    @param[in] value_2 Делитель
    @param[out] result Частное
    @return Код ошибки: 0 - ОК, 1 - INF, 2 - NEG_INF, 3 - DIV_BY_ZERO
*/

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  s21_big_decimal divisible = s21_decimal_to_big(value_1);
  s21_big_decimal divider = s21_decimal_to_big(value_2);
  s21_big_decimal tmp_res = {{0, 0, 0, 0, 0, 0, 0, 0}};
  int res = OK;
  if (!s21_is_not_null(divisible) && s21_is_not_null(divider)) {
    res = INF;
  } else if (!s21_is_not_null(divider)) {
    res = DIV_BY_ZERO;
  } else if (result == NULL) {
    res = 1;
  } else {
    int width_1 = 0;
    int width_2 = 0;
    while (
        (width_2 > width_1 || s21_big_mantissa_is_less(divisible, divider)) &&
        s21_get_scale(divisible.bits[7]) < 35) {
      divisible = s21_mul_big_by_ten(divisible);
      s21_set_scale(&divisible.bits[7], (s21_get_scale(divisible.bits[7]) + 1));
      width_1 = s21_get_width(divisible);
    }
    int scale = s21_get_scale(divisible.bits[7]);
    while (s21_is_not_null(s21_div_big(divisible, divider, &tmp_res)) &&
           scale < 35) {
      divisible = s21_mul_big_by_ten(divisible);
      scale++;
      s21_set_scale(&(divisible.bits[7]), scale);
    }

    scale = s21_get_scale(divisible.bits[7]) - s21_get_scale(divider.bits[7]);
    if (scale >= 0) {
      s21_set_scale(&(tmp_res.bits[7]), scale);
    } else {
      while (scale++ < 0) tmp_res = s21_mul_big_by_ten(tmp_res);
    }
    if (s21_check_sign(value_1.bits[3]) == s21_check_sign(value_2.bits[3])) {
      s21_set_sign(&(tmp_res.bits[7]), 0);
    } else {
      s21_set_sign(&(tmp_res.bits[7]), 1);
    }
    res = s21_could_be_converted(tmp_res);
    if (res == OK) {
      *result = s21_from_big_to_decimal(tmp_res);
    }
  }
  return res;
}
