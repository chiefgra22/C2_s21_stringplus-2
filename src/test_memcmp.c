#include <check.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_memcmp1) {
  const char str[] = "Hello world";
  const char str1[] = "Hello world";
  s21_size_t num = 10;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

START_TEST(test_s21_memcmp2) {
  const char str[] = "Hello!";
  const char str1[] = "Hallo!";
  s21_size_t num = 7;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

START_TEST(test_s21_memcmp3) {
  const char str[] = "Hello world";
  const char str1[] = "Hello";
  s21_size_t num = 5;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

START_TEST(test_s21_memcmp4) {
  const char str[] = "";
  const char str1[] = "";
  s21_size_t num = 0;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

START_TEST(test_s21_memcmp5) {
  const char str[] = "Hello world";
  const char str1[] = "world";
  s21_size_t num = 5;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

START_TEST(test_s21_memcmp6) {
  const char str[] = "HELLO WORLD";
  const char str1[] = "hello world";
  s21_size_t num = 11;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

START_TEST(test_s21_memcmp7) {
  const char str[] = " Hello world";
  const char str1[] = "Hello world";
  s21_size_t num = 12;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

START_TEST(test_s21_memcmp8) {
  const char str[] = "12345";
  const char str1[] = "67890";
  s21_size_t num = 5;
  ck_assert_int_eq(s21_memcmp(str, str1, num), memcmp(str, str1, num));
}
END_TEST

Suite *test_suite_memcmp() {
  Suite *suite = suite_create("test_s21_memcmp");
  TCase *tcase = tcase_create("test_s21");

  tcase_add_test(tcase, test_s21_memcmp1);
  tcase_add_test(tcase, test_s21_memcmp2);
  tcase_add_test(tcase, test_s21_memcmp3);
  tcase_add_test(tcase, test_s21_memcmp4);
  tcase_add_test(tcase, test_s21_memcmp5);
  tcase_add_test(tcase, test_s21_memcmp6);
  tcase_add_test(tcase, test_s21_memcmp7);
  tcase_add_test(tcase, test_s21_memcmp8);

  suite_add_tcase(suite, tcase);
  return suite;
}
