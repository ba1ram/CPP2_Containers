MAKEFLAGS += --no-print-directory

COMP=g++
COMP_FLAGS=-std=c++17 -Werror -Wextra -Wall
STYLE_FLAGS=-style=Google

LIB=s21_containers.a
CPP_DIRS=./list ./map ./queue ./set ./stack ./vector ./array ./multiset
CPP_SRC = $(wildcard $(addsuffix /*.cpp, $(CPP_DIRS)))
OBJ=$(CPP_SRC:.cpp=.o)


$(LIB) : $(OBJ)
	ar rc $@ $^

%.o: %.cpp
	$(COMP) $(COMP_FLAGS) -c $< -o $@

build :
	make $(LIB)

rebuild : clean build


FORMAT_FILES = $(shell find $(CPP_DIRS) -type f \( -name "*.cpp" -o -name "*.tpp" -o -name "*.h" \))

style_check:
	cp ../../materials/linters/.clang-format .
	clang-format -n -Werror $(FORMAT_FILES)

style_set:
	cp ../../materials/linters/.clang-format .
	clang-format -i $(FORMAT_FILES)
	


clean_obj_files:
	rm -rf $(OBJ)

clean_lib_file:
	rm -rf $(LIB)

clean_clang_file:
	rm -rf ./.clang-format

clean : clean_obj_files clean_lib_file clean_clang_file
	
