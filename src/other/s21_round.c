#include "../s21_decimal.h"
//
int s21_round(s21_decimal value, s21_decimal *result) {
  int error_code = 0;
  int sign = s21_get_sign_decimal(&value);

  if (!result || !s21_is_correct_decimal(value)) {
    error_code = 1;
  }

  s21_clear_decimal(result);
  s21_set_sign_decimal(&value, 0);
  s21_truncate(value, result);

  s21_decimal fractional_part = {0};
  if (s21_sub(value, *result, &fractional_part) != 0) {
    error_code = 1;
  } else {
    s21_decimal half_decimal = {{5, 0, 0, 0X00010000}};
    s21_decimal one_decimal = {{1, 0, 0, 0}};

    if (s21_is_greater_or_equal(fractional_part, half_decimal)) {
      s21_add(*result, one_decimal, result);
    }

    s21_set_sign_decimal(result, sign);
  }

  return error_code;
}