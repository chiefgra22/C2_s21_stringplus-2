#!/bin/bash

gcc main.c test_strstr.c test_strerror.c test_strrchr.c test_strpbrk.c test_strlen.c test_strcspn.c test_strncpy.c test_strncmp.c test_strchr.c test_strncat.c test_memcpy.c test_memchr.c test_memcmp.c test_memset.c test_to_lower.c test_to_upper.c test_trim.c test_insert.c test_strtok.c test_sprintf.c test_sscanf.c -fprofile-arcs -ftest-coverage -L. -l:s21_string.a -lcheck -lm -lsubunit -o main

./main 

gcov s21_string.a
lcov --capture --directory . --output-file coverage.info
lcov --remove coverage.info --output-file coverage_filtered.info
genhtml coverage_filtered.info --output-directory out

xdg-open out/index.html
echo "Отчет доступен в директории out"
