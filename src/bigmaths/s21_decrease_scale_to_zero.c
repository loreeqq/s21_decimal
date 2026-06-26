#include "../s21_decimal.h"

/*!
    @ingroup ScaleScale Управление масштабом
    @authors tylandmi
    @brief Уменьшает масштаб числа типа s21_decimal до нуля с коррекцией
   значения

    @param[in] src Исходное число
    @param[in,out] scale Указатель на переменную масштаба
    @param[out] err Указатель на флаг ошибки (1 при переполнении)
    @return Скорректированное число типа s21_decimal
*/

s21_decimal s21_decrease_scale_to_zero(s21_decimal src, int* scale, int* err) {
  s21_big_decimal big = s21_decimal_to_big(src);
  s21_big_decimal rem = {0};

  while (*scale > 28 && !*err) {
    rem = s21_div_big_by_ten(big, &big);
    if (!big.bits[0] && !big.bits[1] && !big.bits[2])
      *err = 1;
    else if (rem.bits[0] > 5)
      big.bits[0]++;
    (*scale)--;
  }

  while (*scale > 0 && rem.bits[0] == 0 && !*err) {
    rem = s21_div_big_by_ten(big, &big);
    if (rem.bits[0] == 0) (*scale)--;
  }

  s21_decimal res = {0};
  memcpy(res.bits, big.bits, 3 * sizeof(unsigned));
  return res;
}