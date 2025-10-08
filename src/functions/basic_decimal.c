#include "../s21_decimal.h"

//
bool s21_get_bit_decimal(s21_decimal* number, int bit_number) {
  return number->bits[bit_number / 32] >> (bit_number % 32) & 1;
}
//
void s21_set_bit_decimal(s21_decimal* number, bool bit, int bit_number) {
  if (bit) {
    number->bits[bit_number / 32] |= bit << (bit_number % 32);
  } else {
    number->bits[bit_number / 32] &= ~(1 << (bit_number % 32));
  }
}
//
int s21_get_scale_decimal(s21_decimal* number) {
  int scale = 0;
  for (int i = SCALE_END_BIT_DECIMAL; i >= SCALE_START_BIT_DECIMAL; i--) {
    scale <<= 1;

    scale |= s21_get_bit_decimal(number, i);
  }
  return scale;
}
//
void s21_set_scale_decimal(s21_decimal* number, int scale) {
  for (int i = SCALE_START_BIT_DECIMAL; i <= SCALE_END_BIT_DECIMAL; ++i) {
    bool bit = scale & 1;
    scale >>= 1;

    s21_set_bit_decimal(number, bit, i);
  }
}
//
bool s21_get_sign_decimal(s21_decimal* number) {
  return s21_get_bit_decimal(number, SIGN_ADDRESS_DECIMAL);
}
//
void s21_set_sign_decimal(s21_decimal* number, bool sign) {
  s21_set_bit_decimal(number, sign, SIGN_ADDRESS_DECIMAL);
}
//
void s21_print_decimal(s21_decimal* number) {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 32; j++) {
      printf("%d", s21_get_bit_decimal(number, j + i * 32));
    }
    printf("\n");
  }
}
//
void s21_shift_left_once(s21_decimal* number) {
  bool prev_bit = 0;

  for (int i = 0; i < 3; ++i) {
    bool new_prev_bit = (number->bits[i] >> 31) & 1;
    number->bits[i] = (number->bits[i] << 1) | prev_bit;

    prev_bit = new_prev_bit;
  }
}
//
void s21_shift_right_once(s21_decimal* number) {
  bool prev_bit = 0;

  for (int i = 2; i >= 0; i--) {
    bool new_prev_bit = number->bits[i] >> 1;
    number->bits[i] = (number->bits[i] >> 1) | (prev_bit << 31);
    prev_bit = new_prev_bit;
  }
}
//
void s21_shift_left_decimal(s21_decimal* number, int times) {
  for (int i = 0; i < times; ++i) {
    printf("\niter %d\n", i);
    s21_print_decimal(number);
    s21_shift_left_once(number);
  }
}
//
void s21_shift_right_decimal(s21_decimal* number, int times) {
  for (int i = 0; i < times; ++i) {
    printf("\niter %d\n", i);
    s21_print_decimal(number);
    s21_shift_right_once(number);
  }
}
//
s21_big_decimal s21_from_decimal_to_big_decimal(s21_decimal value_1) {
  s21_big_decimal result = {0};

  result.bits[0] = value_1.bits[0];
  result.bits[1] = value_1.bits[1];
  result.bits[2] = value_1.bits[2];

  result.bits[3] = 0;
  result.bits[4] = 0;
  result.bits[5] = 0;
  result.bits[6] = 0;

  result.bits[7] = value_1.bits[3];

  return result;
}
//
int s21_is_dec_equal_zero(s21_decimal* value_1) {
  int result = 0;
  if (value_1->bits[0] == 0 && value_1->bits[1] == 0 && value_1->bits[2] == 0)
    result = 1;
  return result;
}
//
int s21_is_correct_decimal(s21_decimal decimal) {
  int result = 1;
  int scale = s21_get_scale_decimal(&decimal);

  s21_set_sign_decimal(&decimal, 0);
  if (scale < 0 || scale > 28) {
    result = 0;
  }

  int mask = 0b01111111000000001111111111111111;
  if (decimal.bits[3] & mask) {
    result = 0;
  }

  return result;
}
//
void s21_clear_decimal(s21_decimal* decimal) {
  for (int i = 0; i < 4; i++) {
    decimal->bits[i] = 0;
  }
}
