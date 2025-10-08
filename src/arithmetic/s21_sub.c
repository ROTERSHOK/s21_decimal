#include "../s21_decimal.h"
//
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  bool sign_1 = s21_get_sign_decimal(&value_1);
  bool sign_2 = s21_get_sign_decimal(&value_2);
  int result_code = OK;
  if (sign_1 != sign_2) {
    s21_negate(value_2, &value_2);
    result_code = s21_add(value_1, value_2, result);
  }
  if (sign_1 == sign_2) {
    if (sign_1) {
      s21_negate(value_1, &value_1);
      s21_negate(value_2, &value_2);
      s21_swap(&value_1, &value_2);
    }
    int need_to_swap = s21_is_less(value_1, value_2);
    s21_big_decimal big_value_1 = {0}, big_value_2 = {0}, big_res = {0};
    if (need_to_swap) {
      big_value_1 = s21_from_decimal_to_big_decimal(value_2);
      big_value_2 = s21_from_decimal_to_big_decimal(value_1);
    } else {
      big_value_1 = s21_from_decimal_to_big_decimal(value_1);
      big_value_2 = s21_from_decimal_to_big_decimal(value_2);
    }
    s21_normalize_big_decimal(&big_value_1, &big_value_2);
    int scale = s21_get_scale_big_decimal(&big_value_1);
    s21_set_scale_big_decimal(&big_res, scale);
    int temp = 0;
    for (int i = 0; i < NUMBER_BIT_COUNT_BIG_DECIMAL; i++) {
      int result_bit = s21_get_bit_big_decimal(&big_value_1, i) -
                       s21_get_bit_big_decimal(&big_value_2, i) - temp;

      if (result_bit < 0)
        result_bit += 2, temp = 1;
      else
        temp = 0;

      s21_set_bit_big_decimal(&big_res, result_bit, i);
    }
    result_code = s21_from_big_decimal_to_decimal(big_res, result);
    if (need_to_swap) s21_negate(*result, result);
  }
  return result_code;
}