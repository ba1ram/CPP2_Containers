MAKEFLAGS += --no-print-directory

COMP=g++
COMP_FLAGS=-std=c++17 -Werror -Wextra -Wall
STYLE_FLAGS=-style=Google

LIB_NAME = s21_containers.a
LIB_PATH = ../code/

EXEFILE=TestTheLibrary
CPP_DIRS=./
CPP_SRC = $(wildcard $(addsuffix /*.cpp, $(CPP_DIRS)))
OBJ=$(CPP_SRC:.cpp=.o)



%.o: %.cpp
	$(COMP) $(COMP_FLAGS) -c $< -o $@

build : $(OBJ)
	$(COMP) $(OBJ) -L$(LIB_PATH) -l:$(LIB_NAME) -o $(EXEFILE)

rebuild : clean build



clean_obj_files:
	rm -rf $(OBJ)

clean_exe_file:
	rm -rf $(EXEFILE)

clean : clean_obj_files clean_exe_file
	
