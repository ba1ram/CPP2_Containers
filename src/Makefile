MAKEFLAGS += --no-print-directory

CODE_MAKE_PATH=./code/
TEST_MAKE_PATH=./tests/


create_static_lib :
	@make -C $(CODE_MAKE_PATH) rebuild -s

run_unit_test: create_static_lib
	@make -C $(TEST_MAKE_PATH) rebuild -s
	./tests/TestTheLibrary

gcov_report: clean run_unit_test
	@echo "┏=========================================┓"
	@echo "┃               GCOV REPORT               ┃"
	@echo "┗=========================================┛"
	@make -C $(TEST_MAKE_PATH) gcov_report -s




clean:
	@make -C $(CODE_MAKE_PATH) clean -s
	@make -C $(TEST_MAKE_PATH) clean -s


info:
	@echo "Список целей Makefile верхнего уровня:"
	@echo "\033[33m    create_static_lib \033[0m -  Создать статическую библиотеку s21_containers.a"
	@echo "\033[33m 	run_unit_test \033[0m -  Запустить unit-тесты"
	@echo "\033[33m 	  gcov_report \033[0m -  Сформировать отчет о покрытии"
	@echo "\033[33m 	        clean \033[0m -  Отчистить все сгенирированные файлы"
	@echo "\033[31m*Для получения логов команд работайте с Makefile соответствующей директории\033[0m"