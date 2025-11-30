OS = $(shell uname -s)
CXX = g++
CXXFLAGS= -Wall -Werror -Wextra -std=c++20
TEST_LIB = -lgtest

.PHONY: all install uninstall clean dvi dist test

ifeq ($(OS), Linux)
	TEST_LIB += -lpthread -lrt -lsubunit -lm
else ifeq ($(OS), Darwin)
	TEST_LIB += -lsubunit -lm
endif

all: install

install: clean build
	cmake --build ./build

build:
	cmake -S view -B ./build

uninstall:
	rm -rf build

dvi:
	doxygen Doxyfile

dist: clean
	tar -czvf 3dviewer.tar.gz ./3dPartyLib ./controller ./model ./object_files ./tests ./view ./Doxyfile ./Makefile

test: clean
	g++ $(CXXFLAGS) tests/tests.cc -o tests/test $(TEST_LIB)
	./tests/test

add_coverage_flag:
	$(eval CXXFLAGS += --coverage)

gcov_report: add_coverage_flag test
	lcov --capture --directory . --output-file coverage.info
	lcov --extract coverage.info "*/src/model/*" "*/src/controller/*" --output-file coverage.info
	genhtml coverage.info --output-directory gcov_report
	rm -rf *.gcno *.gcda *.gcov *.html *.css *.info
	rm -rf tests/*.gcno tests/*.gcda

clean:
	rm -rf build docs
	rm -rf *.o a *.a tests/test ./*.obj
	rm -rf *.gcno *.gcda *.gcov *.html *.css gcov_report *.info
	rm -rf tests/*.gcno tests/*.gcda
	rm -rf *.gz

clean_files:
	rm -rf *.gif *.bmp *.jpeg

clean_settings:
	rm -rf settings.txt

run:
	./build/3DViewer_v2.0

check:
ifeq ($(OS),Linux)
	valgrind -s --tool=memcheck --leak-check=yes ./tests/test
else
	leaks --atExit -- ./tests/test
endif

fsanitize: clean
	g++ -o ./tests/test $(CXXFLAGS) tests/tests.cc -fsanitize=address -fsanitize=undefined $(TEST_LIB)
	./tests/test

clang-format:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -i model/*.h controller/*.h tests/*.cc tests/*.h view/*.cc view/*.h view/shaders/shad*
	rm -f .clang-format

clang-check:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -n model/*.h controller/*.h tests/*.cc tests/*.h view/*.cc view/*.h view/shaders/shad*
	rm -f .clang-format