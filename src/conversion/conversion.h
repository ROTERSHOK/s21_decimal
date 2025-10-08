#include "../s21_decimal.h"

#define INT_MIN (-2147483648)
#define INT_MAX (2147483647)

s21_decimal s21_int_min_decimal() {
    s21_decimal result = {{0x80000000, 0x0, 0x0, 0x80000000}};
    return result;
}

s21_decimal s21_int_max_decimal() {
    s21_decimal result = {{0x7FFFFFFF, 0x0, 0x0, 0x0}};
    return result;
}