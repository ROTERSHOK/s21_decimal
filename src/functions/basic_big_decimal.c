#include "../s21_decimal.h"
//
bool s21_get_bit_big_decimal(s21_big_decimal* number, int bit_number) {
  return number->bits[bit_number / 32] >> (bit_number % 32) & 1;
}
//
void s21_set_bit_big_decimal(s21_big_decimal* number, bool bit,
                             int bit_number) {
  if (bit) {
    number->bits[bit_number / 32] |= bit << (bit_number % 32);
  } else {
    number->bits[bit_number / 32] &= ~(1 << (bit_number % 32));
  }
}
//
int s21_get_scale_big_decimal(s21_big_decimal* number) {
  int scale = 0b0;

  for (int i = SCALE_END_BIT_BIG_DECIMAL; i >= SCALE_START_BIT_BIG_DECIMAL;
       i--) {
    scale <<= 1;

    scale |= s21_get_bit_big_decimal(number, i);
  }
  return scale;
}
//
void s21_set_scale_big_decimal(s21_big_decimal* number, int scale) {
  for (int i = SCALE_START_BIT_BIG_DECIMAL; i <= SCALE_END_BIT_BIG_DECIMAL;
       ++i) {
    bool bit = scale & 1;
    scale >>= 1;

    s21_set_bit_big_decimal(number, bit, i);
  }
}
//
bool s21_get_sign_big_decimal(s21_big_decimal* number) {
  return s21_get_bit_big_decimal(number, SIGN_ADDRESS_BIG_DECIMAL);
}
//
void s21_set_sign_big_decimal(s21_big_decimal* number, bool sign) {
  s21_set_bit_big_decimal(number, sign, SIGN_ADDRESS_BIG_DECIMAL);
}
//
void s21_print_big_decimal(s21_big_decimal* number) {
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 32; j++) {
      printf("%d", s21_get_bit_big_decimal(number, j + i * 32));
    }
    printf("\n");
  }
}
//
void s21_shift_left_once_big_decimal(s21_big_decimal* number) {
  bool prev_bit = 0;

  for (int i = 0; i < 7; ++i) {
    bool new_prev_bit = (number->bits[i] >> 31) & 1;
    number->bits[i] = (number->bits[i] << 1) | prev_bit;

    prev_bit = new_prev_bit;
  }
}
//
void s21_shift_right_once_big_decimal(s21_big_decimal* number) {
  bool prev_bit = 0;

  for (int i = 2; i >= 0; i--) {
    bool new_prev_bit = number->bits[i] >> 1;
    number->bits[i] = (number->bits[i] >> 1) | (prev_bit << 31);
    prev_bit = new_prev_bit;
  }
}
//
void s21_shift_left_big_decimal(s21_big_decimal* number, int times) {
  for (int i = 0; i < times; ++i) {
    s21_shift_left_once_big_decimal(number);
  }
}
//
void s21_shift_right_big_decimal(s21_big_decimal* number, int times) {
  for (int i = 0; i < times; ++i) {
    s21_shift_right_once_big_decimal(number);
  }
}

int s21_scale_update(s21_big_decimal* src, int scale) {
  int code = OK;
  int current_scale = s21_get_scale_big_decimal(src);

  if (scale < 0 || scale > 28) code = 1;

  while (current_scale < scale && code == OK) {
    s21_multiply_by_10(*src, src);
    current_scale++;
  }

  s21_set_scale_big_decimal(src, current_scale);
  return code;
}
//
int s21_normalize_big_decimal(s21_big_decimal* v1, s21_big_decimal* v2) {
  int code = 5, scale_v1 = s21_get_scale_big_decimal(v1),
      scale_v2 = s21_get_scale_big_decimal(v2);

  if (scale_v1 == scale_v2) code = OK;

  if (code == 5) {
    int scale_max = scale_v1 > scale_v2 ? scale_v1 : scale_v2;

    if (s21_scale_update(v1, scale_max) || s21_scale_update(v2, scale_max)) {
      code = 1;
    } else {
      code = OK;
    }
  }
  return code;
}
//
int s21_is_big_dec_equal_zero(s21_big_decimal* value_1) {
  int result = 0;
  if (value_1->bits[0] == 0 && value_1->bits[1] == 0 && value_1->bits[2] == 0 &&
      value_1->bits[3] == 0 && value_1->bits[4] == 0 && value_1->bits[5] == 0 &&
      value_1->bits[6] == 0)
    result = 1;

  return result;
}
//
int s21_div_10_big_decimal(s21_big_decimal* decimal) {
  unsigned long long remainder = 0;

  int scale = s21_get_scale_big_decimal(decimal);

  for (int i = 6; i >= 0; --i) {
    unsigned long long current = (remainder << 32) | decimal->bits[i];
    decimal->bits[i] = current / 10;
    remainder = current % 10;
  }

  if (scale > 0) s21_set_scale_big_decimal(decimal, scale - 1);
  return remainder;
}
