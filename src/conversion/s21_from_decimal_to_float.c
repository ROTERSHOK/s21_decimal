#include "../s21_decimal.h"
//
int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int err = 0;

  if (s21_is_correct_decimal(src) == 0)
    err = 1;
  else {
    double tempres = 0;
    for (int i = 0; i < 96; i++) {
      if (s21_get_bit_decimal(&src, i) == 1) {
        tempres += pow(2, i);
      }
    }
    int scale = s21_get_scale_decimal(&src);
    tempres /= pow(10, scale);

    int sign = s21_get_sign_decimal(&src);
    if (sign == 1) {
      tempres = -tempres;
    }
    *dst = (float)tempres;
  }
  return err;
}