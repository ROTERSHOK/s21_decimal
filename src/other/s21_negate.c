#include "../s21_decimal.h"
//
int s21_negate(s21_decimal value, s21_decimal *result) {
  int error_code = 0;

  if (!result || !s21_is_correct_decimal(value)) {
    error_code = 1;
  } else {
    s21_set_sign_decimal(&value, !s21_get_sign_decimal(&value));
    *result = value;
  }

  return error_code;
}