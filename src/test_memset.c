#include <check.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_memset1) {
  char str[] = "Hello world";
  char str1[] = "Hello world";
  char c = 'p';
  s21_size_t num = 5;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset2) {
  char str[] = "Hello";
  char str1[] = "Hello";
  char c = 'p';
  s21_size_t num = 3;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset3) {
  char str[] = "Hello";
  char str1[] = "Hello";
  char c = 'n';
  s21_size_t num = strlen(str);
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset4) {
  char str[] = "Hello";
  char str1[] = "Hello";
  char c = 's';
  s21_size_t num = 0;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset5) {
  char str[] = "Hello, world";
  char str1[] = "Hello, world";
  char c = 127;
  s21_size_t num = 10;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset6) {
  char str[] = "Hello, world";
  char str1[] = "Hello, world";
  char c = 1;
  s21_size_t num = 5;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset7) {
  char str[] = "12345/12/y\\.h0";
  char str1[] = "12345/12/y\\.h0";
  char c = 65;
  s21_size_t num = strlen(str);
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset8) {
  char str[1] = "";
  char str1[1] = "";
  char c = 65;
  s21_size_t num = 0;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset9) {
  char str[] = " ";
  char str1[] = " ";
  char c = 65;
  s21_size_t num = 1;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

START_TEST(test_s21_memset10) {
  char str[2] = " ";
  char str1[2] = " ";
  char c = 65;
  s21_size_t num = 1;
  ck_assert_str_eq(s21_memset(str, c, num), memset(str1, c, num));
}
END_TEST

Suite *test_suite_memset() {
  Suite *suite = suite_create("test_s21_memset");
  TCase *tcase = tcase_create("test_s21");

  tcase_add_test(tcase, test_s21_memset1);
  tcase_add_test(tcase, test_s21_memset2);
  tcase_add_test(tcase, test_s21_memset3);
  tcase_add_test(tcase, test_s21_memset4);
  tcase_add_test(tcase, test_s21_memset5);
  tcase_add_test(tcase, test_s21_memset6);
  tcase_add_test(tcase, test_s21_memset7);
  tcase_add_test(tcase, test_s21_memset8);
  tcase_add_test(tcase, test_s21_memset9);
  tcase_add_test(tcase, test_s21_memset10);

  suite_add_tcase(suite, tcase);
  return suite;
}
