#include "../s21_decimal.h"
//
int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  if (!dst || isinf(src) || isnan(src)) return 1;

  dst->bits[0] = 0;
  dst->bits[1] = 0;
  dst->bits[2] = 0;
  dst->bits[3] = 0;

  int flag = OK;

  if (fabsf(src) > MAX_FLOAT_TO_CONVERT ||
      (fabsf(src) < MIN_FLOAT_TO_CONVERT && fabsf(src) > 0))
    flag = 1;

  if (src == -0.0) {
    dst->bits[0] = 0;
    dst->bits[1] = 0;
    dst->bits[2] = 0;
    dst->bits[3] = 0x80000000;
    flag = OK;
  }

  if ((flag == OK) && (src != -0.0)) {
    int sign = 0;
    char buffer[25];

    sprintf(buffer, "%.6E", src);

    int integer_part = atoi(strtok(buffer, "."));

    if (integer_part < 0) {
      integer_part *= -1;
      sign = 1;
    }

    int fractional_part = atoi(strtok(buffer + 2 + sign, "E"));

    int exponent = atoi(strtok(NULL, "E"));

    integer_part = integer_part * 1000000 + fractional_part;

    if (integer_part != 0) exponent -= 6;

    while (integer_part % 10 == 0 && integer_part != 0) {
      integer_part /= 10;
      exponent++;
    }

    int tmp = 0;

    while (exponent < -28) {
      tmp = integer_part % 10;
      integer_part /= 10;
      exponent++;
    }

    if (tmp >= 5) integer_part++;

    s21_from_int_to_decimal(integer_part, dst);

    s21_decimal _ten = {{10, 0, 0, 0}};

    while (exponent > 0) {
      s21_mul(*dst, _ten, dst);
      exponent--;
    }

    exponent *= -1;

    s21_set_scale_decimal(dst, (unsigned int)exponent);

    if (sign) s21_set_sign_decimal(dst, 1);
  }
  return flag;
}