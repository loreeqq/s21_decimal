#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Проверка что мантисса value_1 >= value_2 для двух чисел типа
   s21_big_decimal

    @param value_1 Первое число
    @param value_2 Второе число
    @return 1 если условие выполняется, 0 иначе
*/

int s21_big_mantissa_is_greater_or_equal(s21_big_decimal value_1,
                                         s21_big_decimal value_2) {
  int compare_result = s21_big_mantissa_compare(value_1, value_2);
  return compare_result == 1 || compare_result == 0;
}