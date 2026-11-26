#pragma once
#include <iostream>
#include <limits>
#include "managers/user_manager.hpp"
#include "managers/debit_manager.hpp"
#include "managers/deposit_manager.hpp"
#include "time_utils/time_utils.hpp"

struct Managers {
	using StorageType = decltype(initStorage(""));
	Managers(StorageType& storage)
		:user_m(storage)
		,debit_m(storage)
		,depos_m(storage)
	{ }
	User_manager user_m;
	Debit_manager debit_m;
	Deposit_manager depos_m;
};

void clear_buffer() {
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void show_auth_menu() {
	std::cout << "1 зарегистрироваться" << std::endl;
	std::cout << "2 авторизоваться" << std::endl;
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
		std::cout << "Добро пожаловать, " << result->name_ << std::endl;
	}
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
			std::cout << "Системная ошибка. Повторите попытку позже" << std::endl;
			break;
		}
		return std::unexpected(us_id.error());
	}
	std::cout << "Регистрация прошла успешно" << std::endl;
	std::cout << "Добро пожаловать, " << name << std::endl;
	return us_id;
}

void show_main_menu() {
	std::cout << "1 Посмотреть все мои счета" << std::endl;
	std::cout << "2 Перейти к дебетовым счетам" << std::endl;
	std::cout << "3 Перейти к депозитным счетам" << std::endl;
	std::cout << "4 Открыть счет" << std::endl;
	std::cout << "5 Выйти" << std::endl;
	std::cout << "Выберите пункт" << std::endl;
}

void show_debit_acc_ui(Managers& managers, int64_t user_id) {
	std::vector<Debit> result = managers.debit_m.get_all_debit_acc(user_id);
	if (result.empty()) {
		std::cout << " У Вас пока нет дебетовых счетов  " << std::endl;
		return;
	}
	else {
		std::cout << "Список Ваших дебетовых счетов:" << std::endl;
	}
	for (size_t i = 0; i < result.size(); i++) {
		std::cout << '\n';
		std::cout << i + 1 << std::endl; 
		std::cout << "id = " << result[i].id_ <<std::endl;
		std::cout << "Баланс: " << result[i].balance_ / 100 << " руб. " << 
	        result[i].balance_ % 100 << " коп." << std::endl;
		if (result[i].end_timestamp_) {
			std::cout << "[закрыт]" << std::endl;
		}
	}
}

void show_deposit_acc_ui(Managers& managers, int64_t user_id) {
	std::vector<Deposit> result = managers.depos_m.get_all_deposit_acc(user_id);
	if (result.empty()) {
		std::cout << " У Вас пока нет депозитных счетов  " << std::endl;
		return;
	}
	else {
		std::cout << "Список Ваших депозитных счетов:" << std::endl;
	}
	for (size_t i = 0; i < result.size(); i++) {
		std::cout << '\n';
		std::cout << i + 1 << std::endl;
		std::cout << "id = " << result[i].id_ << std::endl;
		std::cout << "Баланс: " << result[i].balance_ / 100 << " руб. " <<
			result[i].balance_ % 100 << " коп." << std::endl;
		std::cout << "Дата открытия: " << time_utils::format_timestamp(result[i].start_timestamp_)
			<< std::endl;
		if (result[i].end_timestamp_) {
			std::cout << "[закрыт]" << std::endl;
		}
		else {
			Deposit_condition cond = managers.depos_m.get_condition(result[i].condition_id_);
			std::cout << "Условия по данному вкладу \"" << cond.name_condition_ 
				<< "\":" << std::endl;
			std::cout << "Срок: " << cond.duration_days_ << "дней" << std::endl;
			std::cout << "Ставка: " << cond.rate_percent_ << "% годовых" << std::endl;
			std::cout << "Минимальная сумма вклада: " << cond.min_amount_ / 100 << " руб. " << std::endl;
		}
	}
}

/*void run_main_menu() {
	clear_buffer();
	int64_t var = get_variant(5);
	switch (var)
	case (1):

}*/