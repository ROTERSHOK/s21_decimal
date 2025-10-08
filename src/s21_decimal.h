#ifndef S21_DECIMAL
#define S21_DECIMAL

#define BYTE_SIZE 8

#define SIGN_ADDRESS_DECIMAL (127)
#define SCALE_START_BIT_DECIMAL (96 + 16)
#define SCALE_END_BIT_DECIMAL (96 + 16 + 7)
#define BIT_COUNT_DECIMAL (32 * 4)
#define NUMBER_BIT_COUNT_DECIMAL (32 * 3)

#define BIT_COUNT_BIG_DECIMAL (32 * 8)
#define NUMBER_BIT_COUNT_BIG_DECIMAL (32 * 7)
#define SCALE_START_BIT_BIG_DECIMAL (32 * 7 + 16)
#define SCALE_END_BIT_BIG_DECIMAL (32 * 7 + 16 + 7)
#define SIGN_ADDRESS_BIG_DECIMAL (32 * 8 - 1)

// --------
#define OK 0
#define BIG_VALUE 1
#define SMALL_VALUE 2
#define DIV_ZERO 3

#define MINUS 1
#define PLUS 0

#define MAX_FLOAT_TO_CONVERT 79228162514264337593543950335.0f
#define MIN_FLOAT_TO_CONVERT \
  0.00000000000000000000000000010000000031710768509710513471352647538147514756461109f

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  unsigned bits[4];
} s21_decimal;

typedef struct {
  unsigned bits[8];
} s21_big_decimal;

// ----------

bool s21_get_bit_decimal(s21_decimal* number, int bit_number);
void s21_set_bit_decimal(s21_decimal* number, bool bit, int bit_number);

int s21_get_scale_decimal(s21_decimal* number);
void s21_set_scale_decimal(s21_decimal* number, int scale);

bool s21_get_sign_decimal(s21_decimal* number);
void s21_set_sign_decimal(s21_decimal* number, bool sign);

void s21_print_decimal(s21_decimal* number);

void s21_shift_left_once(s21_decimal* number);
void s21_shift_right_once(s21_decimal* number);

void s21_shift_left_decimal(s21_decimal* number, int times);
void s21_shift_right_decimal(s21_decimal* number, int times);

int s21_is_dec_equal_zero(s21_decimal* value_1);
s21_big_decimal s21_from_decimal_to_big_decimal(s21_decimal value_1);

// ----------

bool s21_get_bit_big_decimal(s21_big_decimal* number, int bit_number);
void s21_set_bit_big_decimal(s21_big_decimal* number, bool bit, int bit_number);

int s21_get_scale_big_decimal(s21_big_decimal* number);
void s21_set_scale_big_decimal(s21_big_decimal* number, int scale);

bool s21_get_sign_big_decimal(s21_big_decimal* number);
void s21_set_sign_big_decimal(s21_big_decimal* number, bool sign);

void s21_print_big_decimal(s21_big_decimal* number);

void s21_shift_left_once_big_decimal(s21_big_decimal* number);
void s21_shift_right_once_big_decimal(s21_big_decimal* number);

void s21_shift_right_big_decimal(s21_big_decimal* number, int times);
void s21_shift_left_big_decimal(s21_big_decimal* number, int times);

int s21_is_big_dec_equal_zero(s21_big_decimal* value_1);
int s21_from_big_decimal_to_decimal(s21_big_decimal src, s21_decimal* result);

int s21_normalize_big_decimal(s21_big_decimal* v1, s21_big_decimal* v2);

// ---------

int s21_is_correct_decimal(s21_decimal decimal);
void s21_clear_decimal(s21_decimal* decimal);

int s21_multiply_by_10(s21_big_decimal src, s21_big_decimal* result);

int s21_div_10_decimal(s21_decimal* decimal);
int s21_div_10_big_decimal(s21_big_decimal* decimal);

int overflow_check(s21_big_decimal* value);
void s21_swap(s21_decimal* value_1, s21_decimal* value_2);

// ---------

void set_to_zero_decimal(s21_decimal* result);
void set_to_zero_big_decimal(s21_big_decimal* result);

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result);

// ---------
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);

// ---------
int s21_big_is_equal(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_is_not_equal(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_is_less(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_is_less_or_equal(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_is_greater(s21_big_decimal value_1, s21_big_decimal value_2);
int s21_big_is_greater_or_equal(s21_big_decimal value_1,
                                s21_big_decimal value_2);

// ---------
int s21_from_decimal_to_float(s21_decimal src, float* dst);
int s21_from_decimal_to_int(s21_decimal src, int* dst);
int s21_from_int_to_decimal(int src, s21_decimal* dst);
int s21_from_float_to_decimal(float src, s21_decimal* dst);

// ---------
int s21_floor(s21_decimal value, s21_decimal* result);
int s21_round(s21_decimal value, s21_decimal* result);
int s21_truncate(s21_decimal value, s21_decimal* result);
int s21_negate(s21_decimal value, s21_decimal* result);
#endif  // S21_DECIMAL