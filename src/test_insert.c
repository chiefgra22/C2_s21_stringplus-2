#include <check.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_insert1) {
  char *str = s21_insert("Hello, world!", "world, ", 7);
  ck_assert_str_eq(str, "Hello, world, world!");
  free(str);
}
END_TEST

START_TEST(test_s21_insert2) {
  char *str = s21_insert("Hello, world!", "world, ", 0);
  ck_assert_str_eq(str, "world, Hello, world!");
  free(str);
}
END_TEST

START_TEST(test_s21_insert3) {
  char *str = s21_insert("Hello, world!", " world!", 13);
  ck_assert_str_eq(str, "Hello, world! world!");
  free(str);
}
END_TEST

START_TEST(test_s21_insert4) {
  char *str = s21_insert("", "Hello", 0);
  ck_assert_str_eq(str, "Hello");
  free(str);
}
END_TEST

START_TEST(test_s21_insert5) {
  char *str = s21_insert("Hello", "", 2);
  ck_assert_str_eq(str, "Hello");
  free(str);
}
END_TEST

Suite *test_suite_insert() {
  Suite *suite = suite_create("test_s21_insert");
  TCase *tcase = tcase_create("test_s21");

  tcase_add_test(tcase, test_s21_insert1);
  tcase_add_test(tcase, test_s21_insert2);
  tcase_add_test(tcase, test_s21_insert3);
  tcase_add_test(tcase, test_s21_insert4);
  tcase_add_test(tcase, test_s21_insert5);

  suite_add_tcase(suite, tcase);
  return suite;
}
