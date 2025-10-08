#include "./../s21_decimal.h"

#include <stdlib.h>

#include "./test.h"

int main(void) {
  int number_failed;
  SRunner *sr;

  sr = srunner_create(NULL);

  srunner_add_suite(sr, add_suite1());

  srunner_add_suite(sr, sub_suite1());

  srunner_add_suite(sr, mul_suite1());

  srunner_add_suite(sr, div_suite1());

  srunner_add_suite(sr, is_less_suite1());

  srunner_add_suite(sr, is_equal_suite1());

  srunner_add_suite(sr, is_less_or_equal_suite1());

  srunner_add_suite(sr, is_greater_suite1());

  srunner_add_suite(sr, is_greater_or_equal_suite1());

  srunner_add_suite(sr, is_not_equal_suite1());

  srunner_add_suite(sr, from_int_to_decimal_suite());

  srunner_add_suite(sr, from_float_to_decimal_suite1());

  srunner_add_suite(sr, from_decimal_to_int_suite1());

  srunner_add_suite(sr, from_decimal_to_float_suite1());

  srunner_add_suite(sr, floor_suite1());

  srunner_add_suite(sr, round_suite1());

  srunner_add_suite(sr, truncate_suite1());

  srunner_add_suite(sr, negate_suite1());

  srunner_set_fork_status(sr, CK_NOFORK);
  // Используем данный блок для вывода подробно про каждый тест с разбиением
  // по блокам srunner_set_log(sr, "-"); srunner_run_all(sr, CK_SILENT);  //
  // CK_SILENT || CK_MINIMAL || CK_NORMAL || CK_VERBOSE Либо данный блок
  // вместо предыдущего для вывода только ошибок и общего результата
  srunner_run_all(sr, CK_NORMAL);

  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
