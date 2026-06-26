#include "../s21_decimal.h"

/*!
    @ingroup ArithmeticOperators Арифметические операторы
    @authors balljacq
    @brief Функция сложения двух чисел типа s21_decimal

    @param[in] value_1 Первое слагаемое
    @param[in] value_2 Второе слагаемое
    @param[out] result Сумма
    @return Код ошибки: 0 - ОК, 1 - INF, 2 - NEG_INF, 3 - DIV_BY_ZERO
*/

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int res = OK;
  if (result == NULL) {
    res = 1;
  } else {
    s21_big_decimal tmp_1 = s21_decimal_to_big(value_1);
    s21_big_decimal tmp_2 = s21_decimal_to_big(value_2);
    s21_big_decimal tmp_res = s21_decimal_to_big(*result);
    s21_normalize_big(&tmp_1, &tmp_2);
    if (s21_check_sign(tmp_1.bits[7]) == s21_check_sign(tmp_2.bits[7])) {
      tmp_res = s21_add_big(tmp_1, tmp_2);
      s21_set_sign(&(tmp_res.bits[7]), s21_check_sign(tmp_1.bits[7]));
    } else {
      if (s21_big_mantissa_is_greater_or_equal(tmp_1, tmp_2)) {
        tmp_res = s21_sub_big(tmp_1, tmp_2);
        s21_set_sign(&(tmp_res.bits[7]), s21_check_sign(tmp_1.bits[7]));
      } else if (s21_big_mantissa_is_less(tmp_1, tmp_2)) {
        tmp_res = s21_sub_big(tmp_2, tmp_1);
        s21_set_sign(&(tmp_res.bits[7]), s21_check_sign(tmp_2.bits[7]));
      }
    }
    s21_set_scale(&result->bits[3], s21_get_scale(tmp_1.bits[7]));
    res = s21_could_be_converted(tmp_res);
    if (res == OK) {
      *result = s21_from_big_to_decimal(tmp_res);
    }
  }
  return res;
}
