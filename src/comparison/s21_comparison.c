#include "../s21_decimal.h"
//
int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  int result = 1;
  if (s21_get_sign_decimal(&value_1) != s21_get_sign_decimal(&value_2)) {
    if (!(s21_is_dec_equal_zero(&value_1) && s21_is_dec_equal_zero(&value_2))) {
      result = 0;
    }
  } else {
    s21_big_decimal big_value_1 = s21_from_decimal_to_big_decimal(value_1);
    s21_big_decimal big_value_2 = s21_from_decimal_to_big_decimal(value_2);
    s21_normalize_big_decimal(&big_value_1, &big_value_2);
    int counter = 0;

    while ((big_value_1.bits[counter] == big_value_2.bits[counter]) &
           (counter < 8))
      counter++;

    if (counter != 8) result = 0;
  }

  return result;
}
//
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_equal(value_1, value_2);
}
//
int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  int result = 1;

  bool sign_1 = s21_get_sign_decimal(&value_1);
  bool sign_2 = s21_get_sign_decimal(&value_2);

  if (s21_is_equal(value_1, value_2)) {
    result = 0;
  } else if ((sign_1 == 0) && (sign_2 == 1)) {
    result = 0;
  } else if ((sign_1 == 1) && (sign_2 == 0)) {
    result = 1;
  } else {
    s21_big_decimal big_value_1 = s21_from_decimal_to_big_decimal(value_1);
    s21_big_decimal big_value_2 = s21_from_decimal_to_big_decimal(value_2);

    s21_normalize_big_decimal(&big_value_1, &big_value_2);

    if ((sign_1 == 0) && (sign_2 == 0)) {
      int counter = 6;

      while ((big_value_1.bits[counter] == big_value_2.bits[counter]) &&
             (counter >= 0)) {
        counter--;
      }

      if (counter == -1) {
        result = 0;
      } else if (((unsigned)big_value_1.bits[counter]) <
                 ((unsigned)big_value_2.bits[counter])) {
        result = 1;
      } else {
        result = 0;
      }

    } else if ((sign_1 == 1) && (sign_2 == 1)) {
      int counter = 6;

      while ((big_value_1.bits[counter] == big_value_2.bits[counter]) &&
             (counter >= 0)) {
        counter--;
      }

      if (counter == -1) {
        result = 0;
      } else if ((unsigned)big_value_1.bits[counter] >
                 (unsigned)big_value_2.bits[counter]) {
        result = 1;
      } else {
        result = 0;
      }
    }
  }

  return result;
}
//
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
}
//
int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  int result = 1;
  if (s21_is_equal(value_1, value_2)) {
    result = 0;
  } else {
    result = !s21_is_less(value_1, value_2);
  }
  return result;
}
//
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_greater(value_1, value_2) || s21_is_equal(value_1, value_2);
}