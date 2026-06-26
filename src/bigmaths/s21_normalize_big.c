#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Нормализация масштабов двух чисел типа s21_big_decimal

    @warning Модифицирует оба входных числа

    @param[in,out] value_1 Первое число
    @param[in,out] value_2 Второе число
*/

void s21_normalize_big(s21_big_decimal* value_1, s21_big_decimal* value_2) {
  int delta = s21_get_scale(value_1->bits[7]) - s21_get_scale(value_2->bits[7]);

  while (delta > 0) {
    *value_2 = s21_mul_big_by_ten(*value_2);
    s21_set_scale(&(value_2->bits[7]), s21_get_scale((value_1->bits[7])));
    delta--;
  }
  while (delta < 0) {
    *value_1 = s21_mul_big_by_ten(*value_1);
    s21_set_scale(&(value_1->bits[7]), s21_get_scale((value_2->bits[7])));
    delta++;
  }
}