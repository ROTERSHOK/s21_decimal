#include "../s21_decimal.h"
#include "conversion.h"
//
int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int err = 0;

  if (!s21_is_correct_decimal(src)) err = 1;

  s21_decimal truncate_decimal = {0};

  s21_truncate(src, &truncate_decimal);

  if (s21_is_less(truncate_decimal, s21_int_min_decimal()) == 1)
    err = 1;
  else if (s21_is_greater(truncate_decimal, s21_int_max_decimal()) == 1)
    err = 1;
  else {
    *dst = truncate_decimal.bits[0];
    int sign = s21_get_sign_decimal(&src);
    if (sign == 1) {
      *dst = -*dst;
    }
  }

  return err;
}
