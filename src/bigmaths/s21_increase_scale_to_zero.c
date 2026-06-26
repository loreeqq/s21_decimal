#include "../s21_decimal.h"

/*!
    @ingroup ScaleScale Управление масштабом
    @authors tylandmi
    @brief Увеличивает масштаб числа типа s21_decimal до нуля

    @param[in] src Исходное число
    @param[in,out] scale Указатель на переменную масштаба
    @param[out] err Указатель на флаг ошибки (1 при переполнении)
    @return Скорректированное число типа s21_decimal
*/

s21_decimal s21_increase_scale_to_zero(s21_decimal src, int* scale, int* err) {
  while (*scale < 0 && !*err) {
    s21_decimal mul = {{10}};
    *err = s21_mul(src, mul, &src);
    (*scale)++;
  }
  return src;
}