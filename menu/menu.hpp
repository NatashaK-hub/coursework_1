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
int get_variant(int64_t count) {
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
	std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===" << std::endl;
	std::cout << "1. Мои счета и вклады (обзор)" << std::endl;
	std::cout << "\n--- Дебетовые счета ---" << std::endl;
	std::cout << "2. Открыть дебетовый счет" << std::endl;
	std::cout << "3. Пополнить счет" << std::endl;
	std::cout << "4. Снять наличные" << std::endl;
	std::cout << "5. Перевести деньги" << std::endl;
	std::cout << "6. Закрыть дебетовый счет" << std::endl;
	std::cout << "\n--- Вклады (Депозиты) ---" << std::endl;
	std::cout << "7. Посмотреть тарифы и открыть вклад" << std::endl;
	std::cout << "\n0. Выйти из аккаунта" << std::endl;
	std::cout << "Выберите пункт: ";
}

void print_debits(const std::vector<Debit>& debits) {
	for (size_t i = 0; i < debits.size(); i++) {
		std::cout << '\n';
		std::cout << i + 1 << "." << std::endl;
		std::cout << "id = " << debits[i].id_ << std::endl;
		std::cout << "Баланс: " << debits[i].balance_ / 100 << " руб. "
			<< debits[i].balance_ % 100 << " коп." << std::endl;
		if (debits[i].end_timestamp_) {
			std::cout << "[закрыт]" << std::endl;
		}
	}
	std::cout << "--------------------------------" << std::endl;
}


void show_debit_acc_ui(Managers& managers, int64_t user_id) {
	std::vector<Debit> result = managers.debit_m.get_all_debit_acc(user_id);
	if (result.empty()) {
		std::cout << " У Вас пока нет дебетовых счетов  " << std::endl;
		return;
	}
	std::cout << "Список Ваших дебетовых счетов:" << std::endl;
	print_debits(result);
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
	std::cout << "--------------------------------" << std::endl;
}

void show_condition_ui(const std::vector<Deposit_condition>& conds) {//вернет количество доступных тарифов
	for (size_t i = 0; i < conds.size(); i++) {
		std::cout <<'\n' << i+1 << ". Тариф: \"" << conds[i].name_condition_
			<< "\":" << std::endl;
		std::cout << "Срок: " << conds[i].duration_days_ << "дней" << std::endl;
		std::cout << "Ставка: " << conds[i].rate_percent_ << "% годовых" << std::endl;
		std::cout << "Минимальная сумма вклада: " << conds[i].min_amount_ / 100 << " руб. " << std::endl;
	}
	std::cout << " 0. Отмена" << std::endl;
}

// Вспомогательная функция для безопасного ввода суммы в рублях и перевода в копейки
int64_t input_amount_kopecks() {
	int64_t rubles = 0;
	while (true) {
		std::cin >> rubles;
		if (std::cin.fail() || rubles <= 0 || rubles > 100'000'000) { // Ограничение до 100 млн руб.
			std::cin.clear();
			clear_buffer();
			std::cout << "Ошибка: введите корректную положительную сумму в рублях: ";
		}
		else {
			clear_buffer();
			return rubles * 100; // Сразу переводим в копейки!
		}
	}
}

void open_deposit_ui(Managers& manager, int64_t user_id) {
	// Отбираем только открытые дебетовые счета - можно сделать такую функцию в debit_manager
	std::vector<Debit> all_debits = manager.debit_m.get_all_debit_acc(user_id);
	std::vector<Debit> active_debits;
	for (size_t i = 0; i< all_debits.size(); i++) {
		if (all_debits[i].end_timestamp_) {
			active_debits.push_back(all_debits[i]);
		}
	}

	if (active_debits.empty()) {
		std::cout << "У Вас нет открытых дебетовых счетов. Сначала откройте дебетовый счет" << std::endl;
		return;
	}

	// Выбор тарифа
	std::vector<Deposit_condition> conds = manager.depos_m.get_all_condition();
	if (conds.empty()) {
		std::cout << "Нет доступных тарифов для открытия вклада" << std::endl;
		return;
	}

	show_condition_ui(conds);
	std::cout << "0. Отмена" << std::endl;
	std::cout << "Выберите тариф (введите его порядковый номер): ";
	int64_t cond_choice = get_variant(static_cast<int64_t>(conds.size()));
	if (cond_choice == 0) {
		return;
	}
	const Deposit_condition& selected_cond = conds[cond_choice - 1];

	// Выбор счета списания
	int64_t debit_id = 0;
	if (active_debits.size() == 1) {
		debit_id = active_debits[0].id_;
		std::cout << "Средства будут списаны с Вашего единственного открытого счета (id = "
			<< debit_id << ")" << std::endl;
	}
	else {
		print_debits(active_debits);
		std::cout << "0. Отмена" << std::endl;
		std::cout << "Выберите дебетовый счет для списания средств (порядковый номер): ";
		int debit_choice = get_variant(static_cast<int>(active_debits.size()));
		if (debit_choice == 0) {
			return;
		}
		debit_id = active_debits[debit_choice - 1].id_;
	}

	std::cout << "Введите сумму в рублях (Минимум " << selected_cond.min_amount_ / 100 << " руб.): ";
	int64_t amount_kopecks = input_amount_kopecks();

	// Вызов бизнес-логики менеджерао
	std::expected<int64_t, Error> result = manager.depos_m.open_deposit(
		manager.debit_m, user_id, debit_id, amount_kopecks, selected_cond.condition_id_);

	if (!result) {
		switch (result.error()) {
		case Error::amount_error:
			std::cout << "Ошибка: сумма должна быть положительной" << std::endl;
			break;
		case Error::amount_too_small:
			std::cout << "Ошибка: сумма меньше минимальной по выбранному тарифу" << std::endl;
			break;
		case Error::insufficient_funds:
			std::cout << "Ошибка: недостаточно средств на дебетовом счете" << std::endl;
			break;
		default:
			std::cout << "Не удалось открыть вклад" << std::endl;
			break;
		}
		return;
	}

	std::cout << "Вклад успешно открыт! Номер (id) вклада: " << *result << std::endl;
}


void run_main_menu(Managers& manager, int64_t user_id) {
	clear_buffer();
	int64_t var = get_variant(5);
	switch (var) {
	case (1):
		show_debit_acc_ui(manager, user_id);
		show_deposit_acc_ui(manager, user_id);
		break;
	case (2):
		show_debit_acc_ui(manager, user_id);
		//дописать
		break;
	case (3):
		show_deposit_acc_ui(manager, user_id);
		//дописать
		break;
	case (4):
		//дописать
		break;
	case (5):
		show_auth_menu();
		//дописать
		break;
	}

}

