MAKEFLAGS += --no-print-directory

COMP=g++
COMP_FLAGS=-std=c++17 -Werror -Wextra -Wall
STYLE_FLAGS=-style=Google

LIB=s21_containers.a
CPP_DIRS=./list
CPP_SRC = $(wildcard $(addsuffix /*.cpp, $(CPP_DIRS)))
OBJ=$(CPP_SRC:.cpp=.o)


$(LIB) : $(OBJ)
	ar rc $@ $^

%.o: %.cpp
	$(COMP) $(COMP_FLAGS) -c $< -o $@

build :
	make $(LIB)

rebuild : clean build



clean_obj_files:
	rm -rf $(OBJ)

clean_lib_file:
	rm -rf $(LIB)

clean : clean_obj_files clean_lib_file
	
