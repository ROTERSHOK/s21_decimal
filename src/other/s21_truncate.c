#include "../s21_decimal.h"
//
int s21_truncate(s21_decimal value, s21_decimal *result) {
  int error_code = 0;

  if (!result || !s21_is_correct_decimal(value)) {
    error_code = 1;
  } else {
    s21_clear_decimal(result);
    while (s21_get_scale_decimal(&value) > 0) {
      s21_div_10_decimal(&value);
    }
    *result = value;
  }

  return error_code;
}