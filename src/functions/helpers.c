#include "../s21_decimal.h"
//
void set_to_zero_decimal(s21_decimal* result) {
  for (int i = 0; i < NUMBER_BIT_COUNT_DECIMAL; i++)
    s21_set_bit_decimal(result, 0, i);
}
//
void set_to_zero_big_decimal(s21_big_decimal* result) {
  for (int i = 0; i < 8; ++i) result->bits[i] = 0;
}
//
void s21_swap(s21_decimal* value_1, s21_decimal* value_2) {
  s21_decimal temp = *value_1;
  *value_1 = *value_2;
  *value_2 = temp;
}
//
int s21_multiply_by_10(s21_big_decimal src, s21_big_decimal* result) {
  s21_big_decimal v1 = src;
  s21_big_decimal v2 = src;

  s21_shift_left_big_decimal(&v1, 3);
  s21_shift_left_big_decimal(&v2, 1);

  int temp = 0;

  for (int i = 0; i < 224; i++) {
    int result_bit = s21_get_bit_big_decimal(&v1, i) +
                     s21_get_bit_big_decimal(&v2, i) + temp;
    temp = result_bit / 2;
    result_bit %= 2;
    s21_set_bit_big_decimal(result, result_bit, i);
  }

  return overflow_check(result);
}
//
int s21_div_10_decimal(s21_decimal* decimal) {
  unsigned long long remainder = 0;

  int scale = s21_get_scale_decimal(decimal);

  for (int i = 2; i >= 0; --i) {
    unsigned long long current = (remainder << 32) | decimal->bits[i];
    decimal->bits[i] = current / 10;
    remainder = current % 10;
  }

  if (scale > 0) s21_set_scale_decimal(decimal, scale - 1);
  return remainder;
}
//
int overflow_check(s21_big_decimal* value) {
  return (value->bits[3] != 0) || (value->bits[4] != 0) ||
         (value->bits[5] != 0) || (value->bits[6] != 0);
}

int s21_bank(s21_big_decimal* value) {
  int err = OK;

  int ost = 0;
  while ((overflow_check(value) && s21_get_scale_big_decimal(value) > 0) ||
         (s21_get_scale_big_decimal(value) > 28)) {
    s21_div_10_big_decimal(value);
  }

  if (overflow_check(value)) err = 1;

  if (!err && (ost > 5 || (ost == 5 && s21_get_bit_big_decimal(value, 0)))) {
    for (int i = 0, temp = 1; i < 224; i++) {
      int result_bit = s21_get_bit_big_decimal(value, i) + temp;
      temp = result_bit / 2;
      result_bit %= 2;
      s21_set_bit_big_decimal(value, i, result_bit);
    }
  }
  if (overflow_check(value)) err = 1;
  return err;
}
//
int s21_from_big_decimal_to_decimal(s21_big_decimal src, s21_decimal* result) {
  int result_code = OK;

  if ((result_code = overflow_check(&src)) &&
      s21_get_scale_big_decimal(&src) > 0)
    result_code = s21_bank(&src);

  if (result_code == OK) {
    set_to_zero_decimal(result);

    result->bits[0] = src.bits[0];
    result->bits[1] = src.bits[1];
    result->bits[2] = src.bits[2];

    result->bits[3] = src.bits[7];

    int scale = s21_get_scale_big_decimal(&src);
    s21_set_scale_decimal(result, scale);
  }
  return result_code;
}
