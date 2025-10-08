CC = gcc -g
FLAGS = -Wall -Wextra -std=c11 
ARITHMETIC_SOURCE = arithmetic/*.c
TEST_SOURCE = tests/*/*.c tests/*.c
DECIMAL_SOURCE = functions/*.c
COMPARISON_SOURCE = comparison/*.c
CONVERSION_SOURCE = conversion/*.c
OTHER_SOURCE = other/*.c

GCOV_FLAGS = -L. --coverage 
OS = -lcheck

all: s21_decimal.a test gcov_report

test: s21_decimal.a
	$(CC) $(FLAGS) $(TEST_SOURCE) s21_decimal.a -o s21_tests -lcheck
	./s21_tests

rebuild: clean all

gcov_report: test
	rm -rf *.g*
	$(CC) $(FLAGS) $(ARITHMETIC_SOURCE) $(COMPARISON_SOURCE) $(CONVERSION_SOURCE) $(OTHER_SOURCE) $(DECIMAL_SOURCE) $(TEST_SOURCE) s21_decimal.a -o s21_tests ${OS} ${GCOV_FLAGS} -g
	./s21_tests
	lcov -t s21_tests -o test.info -c -d .
	genhtml -o report test.info
	open ./report/index.html
	rm -rf *.gcda *.gcno *.info s21_tests

s21_decimal.a:
	$(CC) $(FLAGS) -c $(ARITHMETIC_SOURCE)  $(DECIMAL_SOURCE) $(COMPARISON_SOURCE) $(CONVERSION_SOURCE) $(OTHER_SOURCE)
	ar rc s21_decimal.a *.o
	ranlib s21_decimal.a

clean: 
	rm -rf s21_tests
	rm -rf  *.o *.a *.out
	rm -rf *.gcda *.gcno *.info
	rm -rf report
	rm -rf s21_tests.dSYM

clang:
	cp ../materials/linters/.clang-format ./
	clang-format -n *.h arithmetic/*.c comparison/*.c conversion/*.c other/*.c functions/*.c tests/*/*.c
	clang-format -i *.h arithmetic/*.c comparison/*.c conversion/*.c other/*.c functions/*.c tests/*/*.c
