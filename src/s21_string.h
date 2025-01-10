#include <locale.h>
#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#if defined(__LP64__) || defined(_WIN64)
typedef uint64_t s21_size_t;
#else
typedef uint32_t s21_size_t;
#endif

#ifndef S21_NULL
#define S21_NULL ((void *)0)
#endif

typedef long double ldouble;
typedef unsigned long ulong;

typedef struct {
  int left_align;
  int space_flag;
  int plus_flag;
  int sharp_flag;
  int zero_flag;
  int width;
  int precision;
  int h;
  int l;
  int L;
} format_spec;

char *s21_strerror(int errnum);
void *s21_memchr(const void *str, int c, s21_size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
void *s21_memcpy(void *dest, const void *src, s21_size_t n);
void *s21_memset(void *str, int c, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strncpy(char *dest, const char *src, s21_size_t n);
s21_size_t s21_strcspn(const char *str1, const char *str2);
s21_size_t s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);

void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
char *s21_trim(const char *src, const char *trim_chars);
void *s21_insert(const char *src, const char *str, s21_size_t start_index);

int s21_sprintf(char *, const char *, ...);
void s21_process_format(const char **, va_list, char **);
void s21ParseFormatSpec(const char **, format_spec *, va_list);
void fillStructSpec(format_spec *);
char *s21_print_int(va_list, char *, const format_spec *);
char *s21_print_char(va_list, char *, format_spec *);
char *s21_print_wchar(va_list, char *, format_spec *);
char *s21_print_str(va_list, char *, format_spec *);
char *s21_print_wstr(va_list, char *, format_spec *);
char *s21_print_float(va_list, char *, format_spec *);
char *s21_print_hex(va_list, char *, const format_spec *, char);
char *s21_print_ten(va_list, char *, const format_spec *);
char *s21_print_oct(va_list, char *, const format_spec *);
char *s21_print_exp(va_list, char *, format_spec *, char);
char *s21_print_shortest(va_list, char *, format_spec *, char);
char *s21_print_pointer(va_list, char *, format_spec *);
char *s21_print_procent(char *);

s21_size_t intToStr(long, char **, char *);
s21_size_t intToStrU(ulong, char **);
char *doubleToStr(ldouble, char *, const format_spec *, char *, char *);
char *fillScientificNotation(char, char *, int);
void swapNumber(char *, char *);
int plusSpaceFlag(char, char **, const format_spec *);
void leftAlign(char **, char *, s21_size_t, const format_spec *);
void widthFlag(char **, s21_size_t, const format_spec *);
char registergGeE(char);
int cutNull(ldouble, const format_spec *);
int min(int, int, const format_spec *, char);

int s21_sscanf(const char *, const char *, ...);
int s21_process_format_scanf(const char **, const char **, va_list);
void s21_scanf_doble(const char **);
int s21_scanf_int(const char **, va_list);
int s21_scanf_char(const char **, va_list);
int s21_scanf_double(const char **, va_list);
int s21_scanf_ten(const char **, va_list);
int s21_scanf_oct(const char **, va_list);
int s21_scanf_hex(const char **, va_list);
int s21_scanf_all_int(const char **, va_list);
int s21_scanf_str(const char **, va_list);
int s21_scanf_pointer(const char **, va_list);
int s21_scanf_procent(const char **);
