#include "../s21_decimal.h"
//
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  bool sign_1 = s21_get_sign_decimal(&value_1);
  bool sign_2 = s21_get_sign_decimal(&value_2);
  int result_code = OK;
  if (sign_1 == sign_2) {
    s21_big_decimal big_value_1 = {0}, big_value_2 = {0}, big_res = {0};
    big_value_1 = s21_from_decimal_to_big_decimal(value_1);
    big_value_2 = s21_from_decimal_to_big_decimal(value_2);
    s21_normalize_big_decimal(&big_value_1, &big_value_2);
    int scale = s21_get_scale_big_decimal(&big_value_1);
    s21_set_scale_big_decimal(&big_res, scale);
    int temp = 0;
    for (int i = 0; i < NUMBER_BIT_COUNT_BIG_DECIMAL; i++) {
      int result_bit = s21_get_bit_big_decimal(&big_value_1, i) +
                       s21_get_bit_big_decimal(&big_value_2, i) + temp;
      temp = result_bit / 2;
      result_bit %= 2;
      s21_set_bit_big_decimal(&big_res, result_bit, i);
    }
    if (s21_from_big_decimal_to_decimal(big_res, result))
      result_code = sign_1 ? 2 : 1;
    if ((result_code == OK) && sign_1) s21_negate(*result, result);
  } else {
    if (sign_1) {
      s21_negate(value_1, &value_1);
      s21_sub(value_2, value_1, result);
    } else {
      s21_negate(value_2, &value_2);
      s21_sub(value_1, value_2, result);
    }
  }
  return result_code;
}
