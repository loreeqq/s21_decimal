#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Проверка мантисс двух чисел типа s21_big_decimal на равенство

    @param value_1 Первое число
    @param value_2 Второе число
    @return 1 если равны, 0 иначе
*/

int s21_big_mantissa_is_equal(s21_big_decimal value_1,
                              s21_big_decimal value_2) {
  return s21_big_mantissa_compare(value_1, value_2) == 0;
}