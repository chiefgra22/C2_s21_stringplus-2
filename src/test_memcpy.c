#include <check.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_memcpy1) {
  char str[20] = "Hello";
  char str2[20] = "Hello";
  const char str1[20] = "world";
  s21_size_t len = strlen(str);
  ck_assert_str_eq(s21_memcpy(str, str1, len), memcpy(str2, str1, len));
}
END_TEST

START_TEST(test_s21_memcpy2) {
  char str[20] = "Hello world";
  char str2[20] = "Hello world";
  const char str1[20] = " ";
  s21_size_t len = 2;
  ck_assert_str_eq(s21_memcpy(str, str1, len), memcpy(str2, str1, len));
}
END_TEST

START_TEST(test_s21_memcpy3) {
  char str[20] = " ";
  char str2[20] = " ";
  const char str1[20] = "Hello world";
  s21_size_t len = 2;
  ck_assert_str_eq(s21_memcpy(str, str1, len), memcpy(str2, str1, len));
}
END_TEST

START_TEST(test_s21_memcpy4) {
  char str[20] = "1\2\3\0";
  char str2[20] = "1\2\3\0";
  const char str1[20] = "Hello world";
  s21_size_t len = 4;
  ck_assert_str_eq(s21_memcpy(str, str1, len), memcpy(str2, str1, len));
}
END_TEST

START_TEST(test_s21_memcpy5) {
  char str[20] = "Hello, world!";
  char str2[20] = "Hello, world!";
  const char str1[20] = "\0";
  s21_size_t len = 1;
  ck_assert_str_eq(s21_memcpy(str, str1, len), memcpy(str2, str1, len));
}
END_TEST

Suite *test_suite_memcpy() {
  Suite *suite = suite_create("test_s21_memcpy");
  TCase *tcase = tcase_create("test_s21");

  tcase_add_test(tcase, test_s21_memcpy1);
  tcase_add_test(tcase, test_s21_memcpy2);
  tcase_add_test(tcase, test_s21_memcpy3);
  tcase_add_test(tcase, test_s21_memcpy4);
  tcase_add_test(tcase, test_s21_memcpy5);

  suite_add_tcase(suite, tcase);
  return suite;
}
