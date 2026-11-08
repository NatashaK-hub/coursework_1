#pragma once
#include <iostream>
#include <limits>
#include "managers/user_manager.hpp"
#include "managers/debit_manager.hpp"

struct Managers {
	using StorageType = decltype(initStorage(""));
	Managers(StorageType& storage)
		:user_m(storage)
		,debit_m(storage)
	{ }
	User_manager user_m;
	Debit_manager debit_m;
};

void clear_buffer() {
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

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


//вернет id пользователя или unexpected
std::expected<int64_t, Error> sign_in(Managers& manager) {
	std::cout << "Введите почтовый адрес" << std::endl;
	std::string email;
	std::cin >> email;
	std::cout << "Введите пароль" << std::endl;
	std::string password;
	std::cin >> password;
	clear_buffer();
	std::expected<User, Error> result = manager.user_m.get_user(email, password);
	if (!result) {
		switch (result.error()) {
		case Error::password_error:
			std::cout << "Пароль неверный" << std::endl;
			break;
		case Error::user_not_found:
			std::cout << "Клиента с таким почтовым адресом не существует" << std::endl;
			break;
		}
		return std::unexpected(result.error());
	}
	else {
		std::cout << "Добро пожаловать, " << result->name_ << std::endl;;
	}
	clear_buffer();
	return result->user_id_;
}

std::expected<int64_t, Error> sign_up_ui(Managers& manager) {
	std::cout << "Введите Вашу фамилию" << std::endl;
	std::string fam_name;
	std::cin >> fam_name;
	std::cout << "Введите Ваше имя" << std::endl;
	std::string name;
	std::cin >> name;
	std::cout << "Введите Ваше отчество" << std::endl;
	std::string patronymic;
	std::cin >> patronymic;
	std::cout << "Введите серию и номер паспорта без пробелов" << std::endl;
	std::string passport;
	std::cin >> passport;
	std::cout << "Введите Ваш INN" << std::endl;
	std::string INN;
	std::cin >> INN;
	std::cout << "Введите Вашу почту" << std::endl;
	std::string email;
	std::cin >> email;
	std::cout << "Придумайте и введите пароль" << std::endl;
	std::string password;
	std::cin >> password;
	clear_buffer();
	User user(fam_name, name, patronymic, passport, INN, email, password);
	std::expected<int64_t, Error> us_id = manager.user_m.sign_up_database(user);
	if (!us_id) {
		switch (us_id.error()) {
		case Error::email_already_exists:
			std::cout << "Пользователь с таким email уже существует" << std::endl;
			break;
		case Error::INN_already_exists:
			std::cout << "Пользователь с таким INN уже существует" << std::endl;
			break;
		case Error::passport_already_exists:
			std::cout << "Пользователь с такими паспортными данными уже существует" << std::endl;
			break;
		case Error::database_error:
			std::cout << "Системная ошибка" << std::endl;
			break;
		}
		return std::unexpected(us_id.error());
	}
	std::cout << "Регистрация прошла успешно" << std::endl;
	std::cout << "Добро пожаловать, " << name << std::endl;
	return us_id;
}

void show_menu_2() {
	std::cout << "1. Посмотреть все мои счета" << std::endl;
	std::cout << "2. Посмотреть все мои дебетовые счета" << std::endl;
	std::cout << "3. Посмотреть все мои депозитные счета" << std::endl;
	std::cout << "4. Перейти к дебетовым счетам" << std::endl;
	std::cout << "5. Перейти к депозитным счетам" << std::endl;
	std::cout << "6. Выйти" << std::endl;
}