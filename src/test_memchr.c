#include <check.h>
#include <stdio.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_memchr1) {
  char str[] = "Hello world";
  int c = ' ';
  s21_size_t num = 11;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr2) {
  char str[] = "Hello world";
  int c = 'o';
  s21_size_t num = strlen(str);
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr3) {
  const char str[] = "Hello world";
  int c = 'z';
  s21_size_t num = strlen(str);
  ck_assert_ptr_null(s21_memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr4) {
  char str[] = "aaaaaa";
  int c = 'a';
  s21_size_t num = 6;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr5) {
  char str[] = "Hello world";
  int c = 'H';
  s21_size_t num = 1;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr6) {
  char str[] = "Hello world";
  int c = 'l';
  s21_size_t num = 3;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr7) {
  char str[] = "Hello world";
  int c = 'w';
  s21_size_t num = 5;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr8) {
  char str[] = "Hello world";
  int c = ' ';
  s21_size_t num = 11;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr9) {
  char str[] = "";
  int c = 'a';
  s21_size_t num = 0;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr10) {
  char str[] = "Hello world";
  int c = 'd';
  s21_size_t num = 11;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr11) {
  char str[] = "Hello world";
  int c = 'r';
  s21_size_t num = 8;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr12) {
  char str[] = "Hello world";
  int c = 'e';
  s21_size_t num = 6;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr13) {
  char str[] = "Hello world";
  int c = 'l';
  s21_size_t num = 4;
  ck_assert_ptr_eq(s21_memchr(str, c, num), memchr(str, c, num));
}
END_TEST

START_TEST(test_s21_memchr14) {
  const char str[] = "Hello world";
  int c = 'x';
  s21_size_t num = 11;
  ck_assert_ptr_null(s21_memchr(str, c, num));
}
END_TEST

Suite *test_suite_memchr() {
  Suite *suite = suite_create("test_s21_memchr");
  TCase *tcase = tcase_create("test_s21");

  tcase_add_test(tcase, test_s21_memchr1);
  tcase_add_test(tcase, test_s21_memchr2);
  tcase_add_test(tcase, test_s21_memchr3);
  tcase_add_test(tcase, test_s21_memchr4);
  tcase_add_test(tcase, test_s21_memchr5);
  tcase_add_test(tcase, test_s21_memchr6);
  tcase_add_test(tcase, test_s21_memchr7);
  tcase_add_test(tcase, test_s21_memchr8);
  tcase_add_test(tcase, test_s21_memchr9);
  tcase_add_test(tcase, test_s21_memchr10);
  tcase_add_test(tcase, test_s21_memchr11);
  tcase_add_test(tcase, test_s21_memchr12);
  tcase_add_test(tcase, test_s21_memchr13);
  tcase_add_test(tcase, test_s21_memchr14);

  suite_add_tcase(suite, tcase);
  return suite;
}
