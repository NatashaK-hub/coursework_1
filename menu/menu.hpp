#include <iostream>
#include <limits>

void show_menu() {
	std::cout << "1. зарегистрироваться" << std::endl;
	std::cout << "2. авторизоваться" << std::endl;
	std::cout << "Выберите пункт" << std::endl;
}

//параметр count - максимальное число, которое можно ввести
int get_variant(int count) {
	int variant = 0;
	bool is_valid = false;
	while (!is_valid) {
		std::cin >> variant;
		if (std::cin.fail()) {
			std::cin.clear();//сброс флага ошибки потока
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Ошибка: введено не число. Повторите ввод" << std::endl;
		}
		else if (variant > count || variant < 0) {
			std::cout << "Ошибка: такого пункта нет. Повторите ввод" << std::endl;
		}
		else {
			is_valid = true;
		}
	} return variant;
}