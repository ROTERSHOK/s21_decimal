#include "../s21_decimal.h"
//
int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  memset(&(dst->bits), 0, sizeof(dst->bits));

  if (src < 0) {
    src = -src;
    s21_set_sign_decimal(dst, MINUS);
  }

  dst->bits[0] = src;
  return 0;
}