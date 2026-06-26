#include "../s21_decimal.h"

/*!
    @ingroup BigMath Математика больших чисел
    @authors tylandmi
    @brief Проверяет, что число типа s21_big_decimal не равно нулю

    @param[in] a Проверяемое число
    @return 1 если не нулевое, 0 если все биты мантиссы нулевые
*/

int s21_is_not_null(s21_big_decimal a) {
  return (a.bits[0] == a.bits[1] && a.bits[0] == a.bits[2] &&
          a.bits[0] == a.bits[3] && a.bits[0] == a.bits[4] &&
          a.bits[0] == a.bits[5] && a.bits[0] == a.bits[6] && a.bits[0] == 0)
             ? 0
             : 1;
}