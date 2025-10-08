#include "../s21_decimal.h"
//
int s21_floor(s21_decimal value, s21_decimal *result) {
  int error_code = 0;
  int sign = s21_get_sign_decimal(&value);

  if (!result || !s21_is_correct_decimal(value)) {
    error_code = 1;
  }

  s21_clear_decimal(result);
  s21_set_sign_decimal(&value, 0);
  s21_truncate(value, result);

  s21_decimal fractional_part = {0};
  s21_sub(value, *result, &fractional_part);

  s21_decimal empty_decimal = {{0, 0, 0, 0}};
  s21_decimal one_decimal = {{1, 0, 0, 0}};

  if (sign && s21_is_greater(fractional_part, empty_decimal)) {
    s21_add(*result, one_decimal, result);
  }

  s21_set_sign_decimal(result, sign);

  return error_code;
}
