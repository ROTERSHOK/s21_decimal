#include "../s21_decimal.h"
//
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  bool sign_1 = s21_get_sign_decimal(&value_1);
  bool sign_2 = s21_get_sign_decimal(&value_2);

  int result_code = OK;

  s21_big_decimal val_1, val_2, res;

  val_1 = s21_from_decimal_to_big_decimal(value_1);
  val_2 = s21_from_decimal_to_big_decimal(value_2);
  set_to_zero_big_decimal(&res);

  for (int i = 0; i < NUMBER_BIT_COUNT_BIG_DECIMAL; i++) {
    if (!s21_get_bit_big_decimal(&val_2, i)) continue;

    s21_big_decimal buf = val_1;

    s21_shift_left_big_decimal(&buf, i);

    for (int j = 0, temp = 0; j < NUMBER_BIT_COUNT_BIG_DECIMAL; j++) {
      int result_bit = s21_get_bit_big_decimal(&res, j) +
                       s21_get_bit_big_decimal(&buf, j) + temp;

      temp = result_bit / 2;
      result_bit %= 2;
      s21_set_bit_big_decimal(&res, result_bit, j);
    }
  }

  int scale =
      s21_get_scale_big_decimal(&val_1) + s21_get_scale_big_decimal(&val_2);

  s21_set_scale_big_decimal(&res, scale);

  if (s21_from_big_decimal_to_decimal(res, result))
    result_code = (sign_1 != sign_2) ? 2 : 1;

  if ((sign_1 != sign_2) && !result_code) s21_negate(*result, result);
  return result_code;
}
