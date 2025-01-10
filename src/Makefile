CC = gcc
CFLAGS = -Wall -Werror -Wextra -g -std=c11
AR = ar
ARFLAGS = rcs

LIB_NAME = s21_string.a

SRCS = s21_string.c 

OBJS = $(SRCS:%.c=%.o)

all: s21_string.a

s21_string.a:
%.o: %.c
	gcc -c -o $(OBJS) -g -O0 -fprofile-arcs -ftest-coverage $(SRCS) -lm -lcheck

$(LIB_NAME): $(OBJS)
	$(AR) $(ARFLAGS) s21_string.a s21_string.o


test:
	./test2.sh

gcov_report:
	./test.sh

clean:
	rm -rf main
	rm -rf *.gcda *.gcno *.gcov *.info *.a *.o
	rm -rf out
	rm -f *.txt

rebuild: clean all
