#include <check.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_strlen1) {
  const char *str = "Hello, world!";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(test_s21_strlen2) {
  const char *str = "";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(test_s21_strlen3) {
  const char *str = "size_t strlen(const char *str);";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(test_s21_strlen4) {
  const char *str = ",/()^*";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

START_TEST(test_s21_strlen5) {
  const char *str = "\0";
  ck_assert_uint_eq(s21_strlen(str), strlen(str));
}
END_TEST

Suite *test_suite_strlen() {
  Suite *suite = suite_create("test_s21_strlen");
  TCase *tcase = tcase_create("s21_test");

  tcase_add_test(tcase, test_s21_strlen1);
  tcase_add_test(tcase, test_s21_strlen2);
  tcase_add_test(tcase, test_s21_strlen3);
  tcase_add_test(tcase, test_s21_strlen4);
  tcase_add_test(tcase, test_s21_strlen5);

  suite_add_tcase(suite, tcase);
  return suite;
}
