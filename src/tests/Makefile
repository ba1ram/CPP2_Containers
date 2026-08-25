MAKEFLAGS += --no-print-directory

COMP=g++
COMP_FLAGS=-std=c++20 -Werror -Wextra -Wall
TEST_LIB_FLAGS=-lgtest -pthread
GFLAGS = --coverage -fprofile-arcs -ftest-coverage
STYLE_FLAGS=-style=Google

LIB_NAME = s21_containers.a
LIB_PATH = ../code/

EXEFILE=TestTheLibrary
CPP_DIRS=./
CPP_SRC = $(wildcard $(addsuffix /*.cpp, $(CPP_DIRS)))
OBJ=$(CPP_SRC:.cpp=.o)



%.o: %.cpp
	$(COMP) $(COMP_FLAGS) $(GFLAGS) -c $< -o $@

build : $(OBJ)
	$(COMP) $(OBJ) -L$(LIB_PATH) -l:$(LIB_NAME) $(TEST_LIB_FLAGS) $(GFLAGS) -o $(EXEFILE)

rebuild : clean build

gcov_report: 
	mkdir -p coverage && cd coverage
	lcov --capture --directory . --output-file coverage/coverage.info
	lcov --remove coverage/coverage.info '*/unit_test/*' '/usr/*' '11/*' -o coverage/coverage.info
	genhtml -o coverage/report coverage/coverage.info

style_check:
	cp ../../materials/linters/.clang-format .
	clang-format -n -Werror ./*.cpp

style_set:
	cp ../../materials/linters/.clang-format .
	clang-format -i ./*.cpp

valgrind_test: rebuild
	valgrind --tool=memcheck --leak-check=yes --error-exitcode=1 ./$(EXEFILE)


clean_obj_files:
	rm -rf $(OBJ)

clean_exe_file:
	rm -rf $(EXEFILE)

clean_gcov_file:
	rm -rf ./coverage
	rm -rf ./*.gcno 
	rm -rf ./*.gcda

clean_clang_file:
	rm -rf ./.clang-format

clean : clean_obj_files clean_exe_file clean_gcov_file clean_clang_file
	
