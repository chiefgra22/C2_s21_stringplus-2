#include <check.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_trim1) {
  char *str = s21_trim("HELLO WORLD", "HELD");
  ck_assert_str_eq(str, "O WOR");
  free(str);
}
END_TEST

START_TEST(test_s21_trim2) {
  char *str = s21_trim("Hello, world!", "HELD!");
  ck_assert_str_eq(str, "ello, world");
  free(str);
}
END_TEST

START_TEST(test_s21_trim3) {
  char *str = s21_trim(" ", " ");
  ck_assert_str_eq(str, "");
  free(str);
}
END_TEST

START_TEST(test_s21_trim4) {
  char *str = s21_trim("    Hello, world!   ", " ");
  ck_assert_str_eq(str, "Hello, world!");
  free(str);
}
END_TEST

START_TEST(test_s21_trim5) {
  char *str = s21_trim("123 456 789", "278");
  ck_assert_str_eq(str, "123 456 789");
  free(str);
}
END_TEST

Suite *test_suite_trim() {
  Suite *suite = suite_create("test_s21_trim");
  TCase *tcase = tcase_create("test_s21");

  tcase_add_test(tcase, test_s21_trim1);
  tcase_add_test(tcase, test_s21_trim2);
  tcase_add_test(tcase, test_s21_trim3);
  tcase_add_test(tcase, test_s21_trim4);
  tcase_add_test(tcase, test_s21_trim5);

  suite_add_tcase(suite, tcase);
  return suite;
}
