#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* returns */
#define OK 0
#define INF 1
#define NEG_INF 2
#define DIV_BY_ZERO 3
#define CONVERT_ERROR 1
#define CALC_ERROR 1
#define FALSE 0
#define TRUE 1

/*!
  @class s21_decimal
  @brief Описывает число типа s21_decimal как массив из четырех 32-битных
  беззнаковых целых чисел.

  bits[3] хранит информацию о знаке и масштабе, bits[0-2] хранят мантиссу
*/
typedef struct {
  unsigned bits[4];
} s21_decimal;

/*!
  @class s21_big_decimal
  @brief Описывает число типа s21_big_decimal как массив из восьми 32-битных
  беззнаковых целых чисел

  bits[7] хранит информацию о знаке и масштабе, bits[0-6] хранят мантиссу
*/
typedef struct {
  unsigned bits[8];
} s21_big_decimal;

/*!
    @defgroup ArithmeticOperators Арифметические операторы
    @brief Арифметические операции над s21_decimal: сложение, вычитание,
   умножение, деление

    @return Функции возвращают результирующий код:
        0 - OK
        1 - INF (число слишком велико или равно бесконечности)
        2 - NEG_INF (число слишком мало или равно отрицательной бесконечности)
        3 - DIV_BY_ZERO (деление на 0)
*/

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

/*!
    @defgroup ComparisonOperators Операторы Сравнения
    @brief Операторы сравнения s21_decimal: <, <=, >, >=, ==, !=

    @return Функции возвращают код ошибки:
        0 - FALSE
        1 - TRUE
*/

int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);

/*!
    @defgroup Convertors Преобразователи типов
    @brief Функции преобразования s21_decimal в другой тип: int to dec, float to
   dec, dec to int, dec to float

    @return Функции возвращают результирующий код:
        0 - OK
        1 - CONVERT_ERROR (ошибка конвертации)
*/

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

/*!
    @defgroup OtherFunctions Прочие функции
    @brief Дополнительные функции для s21_decimal: округление вниз, округление
   до ближ. целого, возврат цифр decimal, смена знака

    @return Функции возвращают результирующий код:
        0 - OK
        1 - ошибка вычисления
*/

int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);

/*!
    @defgroup BigMath Математика больших чисел
    @brief Арифметические операции и операции сравнения над s21_big_decimal
*/

s21_big_decimal s21_add_big(s21_big_decimal value_1, s21_big_decimal value_2);
s21_big_decimal s21_sub_big(s21_big_decimal value_1, s21_big_decimal value_2);
s21_big_decimal s21_div_big(s21_big_decimal divisible, s21_big_decimal divider,
                            s21_big_decimal *result);
s21_big_decimal s21_mul_big_by_ten(s21_big_decimal value);
s21_big_decimal s21_div_big_by_ten(s21_big_decimal value,
                                   s21_big_decimal *result);
s21_decimal s21_increase_scale_to_zero(s21_decimal src, int *scale, int *err);
s21_decimal s21_decrease_scale_to_zero(s21_decimal src, int *scale, int *err);
void s21_normalize_big(s21_big_decimal *value_1, s21_big_decimal *value_2);
s21_big_decimal s21_shift_big(s21_big_decimal a, int value, char vector);
int s21_is_not_null(s21_big_decimal a);
int s21_big_mantissa_compare(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_mantissa_is_less(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_mantissa_is_less_or_equal(s21_big_decimal value_1,
                                      s21_big_decimal value_2);
int s21_big_mantissa_is_greater(s21_big_decimal value_1,
                                s21_big_decimal value_2);
int s21_big_mantissa_is_greater_or_equal(s21_big_decimal value_1,
                                         s21_big_decimal value_2);
int s21_big_mantissa_is_equal(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_mantissa_is_not_equal(s21_big_decimal value_1,
                                  s21_big_decimal value_2);

/*!
    @defgroup Helpers Вспомогательные функции
    @brief Вспомогательные функции и функции конвертации s21_decimal в
   s21_big_decimal и обратно
*/

int s21_check_bit(s21_big_decimal a, int num);
void s21_set_bit(s21_big_decimal *a, int num, int choice);
int s21_check_sign(unsigned value);
void s21_set_sign(unsigned *value, int choice);
int s21_get_scale(unsigned value);
void s21_set_scale(unsigned *bits, unsigned scale);
int s21_get_width(s21_big_decimal value);
int s21_is_overflow(s21_big_decimal value);
int s21_could_be_converted(s21_big_decimal value);
s21_big_decimal s21_decimal_to_big(s21_decimal a);
s21_decimal s21_from_big_to_decimal(s21_big_decimal a);
int s21_compare_decimals(s21_decimal value_1, s21_decimal value_2);
int s21_is_nan(float src);
int s21_is_inf(float src);

#endif /* S21_DECIMAL_H */