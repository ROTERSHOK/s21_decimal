#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#include "./../../s21_decimal.h"
#include "./../test.h"

START_TEST(test_div1) {
  // 79228162514264337593543950335
  s21_decimal decimal1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  // 79228162514264337593543950335
  s21_decimal decimal2 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  // 1
  s21_decimal decimal_check = {{0x0, 0x0, 0x0, 0x0}};

  test_div(decimal1, decimal2, decimal_check);
}

Suite *div_suite1(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("div1");
  tc_core = tcase_create("Core");
  tcase_add_test(tc_core, test_div1);
  suite_add_tcase(s, tc_core);
  return s;
}

void test_div(s21_decimal decimal1, s21_decimal decimal2, s21_decimal check) {
  s21_decimal result;
  int code = s21_div(decimal1, decimal2, &result);
  ck_assert_int_eq(s21_is_equal(result, check), 0);
  ck_assert_int_eq(code, TEST_ARITHMETIC_OK);
}