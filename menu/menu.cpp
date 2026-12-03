#include "menu.hpp"

#include <iostream>
#include <limits>
#include "time_utils/time_utils.hpp"


void clear_buffer() {
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void show_auth_menu() {
	std::cout << "\n=== Вход в систему ===" << std::endl;
	std::cout << "0. зарегистрироваться" << std::endl;
	std::cout << "1. авторизоваться" << std::endl;
	std::cout << "Выберите пункт:" << std::endl;
}

//параметр count - максимальное число, которое можно ввести
int64_t get_variant(int64_t count) {
	int64_t variant = 0;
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
			clear_buffer();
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
		}
		return std::unexpected(us_id.error());
	}
	std::cout << "Регистрация прошла успешно" << std::endl;
	std::cout << "Добро пожаловать, " << name << std::endl;
	return us_id;
}

void print_debits(const std::vector<Debit>& debits) {
	for (size_t i = 0; i < debits.size(); i++) {
		std::cout << '\n';
		std::cout << i + 1 << "." << std::endl;
		std::cout << "id = " << debits[i].id_ << std::endl;
		std::cout << "Баланс: " << debits[i].balance_ / 100 << " руб. "
			<< debits[i].balance_ % 100 << " коп." << std::endl;
		std::cout << "Дата открытия: " << time_utils::format_timestamp(debits[i].start_timestamp_)
			<< std::endl;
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
		std::cout << '\n' << i + 1 << ". Тариф: \"" << conds[i].name_condition_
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
		if (std::cin.fail() || rubles > 100'000'000) { // Ограничение до 100 млн руб.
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


void open_debit_ui(Managers& manager, int64_t user_id) {
	int64_t id = manager.debit_m.open_debit(user_id);
	std::cout << "Дебетовый счёт успешно открыт. Номер (id) счёта: " << id << std::endl;
}

void top_up_ui(Managers& manager, int64_t user_id) {

	std::vector<Debit> active_debits = manager.debit_m.get_active_debit_acc(user_id);
	if (active_debits.empty()) {
		std::cout << "У Вас нет открытых дебетовых счетов." << std::endl;
		return;
	}

	print_debits(active_debits);
	std::cout << "0. Отмена" << std::endl;
	std::cout << "Выберите счёт для пополнения (введите порядковый номер): ";

	int64_t choice = get_variant(static_cast<int64_t>(active_debits.size()));
	if (choice == 0) {
		return;
	}
	int64_t debit_id = active_debits[choice - 1].id_;
	std::cout << "Введите сумму пополнения (в рублях): " << std::endl;
	int64_t amount = input_amount_kopecks();
	std::expected <int64_t, Error> result = manager.debit_m.top_up(debit_id, amount);
	if (!result) {
		switch (result.error()) {
		case(Error::amount_error):
			std::cout << "Ошибка: сумма должна быть положительной " << std::endl;
			break;
		default:
			std::cout << "Операция не выполнена (счёт недоступен или закрыт)" << std::endl;
			break;
		}
	}
	else {
		std::cout << "Пополнение успешно выполнено. Текущий баланс: " << *result / 100 << " руб. " <<
			*result % 100 << " коп." << std::endl;
	}
}

void withdraw_ui(Managers& manager, int64_t user_id) {
	std::vector<Debit> active_debits = manager.debit_m.get_active_debit_acc(user_id);
	if (active_debits.empty()) {
		std::cout << "У Вас нет открытых дебетовых счетов." << std::endl;
		return;
	}

	print_debits(active_debits);
	std::cout << "0. Отмена" << std::endl;
	std::cout << "Выберите счёт для снятия средств (введите порядковый номер): ";

	int64_t choice = get_variant(static_cast<int64_t>(active_debits.size()));
	if (choice == 0) {
		return;
	}
	int64_t debit_id = active_debits[choice - 1].id_;
	std::cout << "Введите сумму, которую хотите снять (в рублях): " << std::endl;
	int64_t amount = input_amount_kopecks();
	std::expected <int64_t, Error> result = manager.debit_m.withdraw(debit_id, amount);
	if (!result) {
		switch (result.error()) {
		case(Error::amount_error):
			std::cout << "Ошибка: сумма должна быть положительной " << std::endl;
			break;
		case(Error::insufficient_funds):
			std::cout << "Ошибка: недостаточно средств" << std::endl;
			break;
		default:
			std::cout << "Операция не выполнена (счёт недоступен или закрыт)" << std::endl;
			break;
		}
	}
	else {
		std::cout << " Снятие средств успешно выполнено.Текущий баланс: " << *result / 100 <<
			" руб. " << *result % 100 << " коп." << std::endl;
	}
}

void transfer_ui(Managers& manager, int64_t user_id) {
	//счёт для снятия
	std::vector<Debit> active_debits = manager.debit_m.get_active_debit_acc(user_id);
	if (active_debits.empty()) {
		std::cout << "У Вас нет открытых дебетовых счетов." << std::endl;
		return;
	}

	print_debits(active_debits);
	std::cout << "0. Отмена" << std::endl;
	std::cout << "Выберите счет, с которого хотите перевести средства (введите порядковый номер): ";

	int64_t choice = get_variant(static_cast<int64_t>(active_debits.size()));
	if (choice == 0) {
		return;
	}

	int64_t id_from = active_debits[choice - 1].id_;

	std::cout << "\nКуда перевести средства?" << std::endl;
	std::cout << "1. Между своими счетами" << std::endl;
	std::cout << "2. Другому клиенту по email" << std::endl;
	std::cout << "0. Отмена" << std::endl;
	std::cout << "Выберите пункт: ";
	int64_t mode = get_variant(2);
	if (mode == 0) {
		return;
	}

	std::expected<int64_t, Error> result = 0;

	if (mode == 1) {
		// Проверка: если счёт всего один, между своими перевести нельзя
		if (active_debits.size() < 2) {
			std::cout << "У Вас только один открытый счёт. Перевод между своими счетами невозможен." << std::endl;
			return;
		}

		print_debits(active_debits);
		std::cout << "0. Отмена" << std::endl;
		std::cout << "Выберите счёт зачисления (порядковый номер): ";
		int64_t choice_to = get_variant(static_cast<int64_t>(active_debits.size()));
		if (choice_to == 0) {
			return;
		}
		int64_t id_to = active_debits[choice_to - 1].id_;

		std::cout << "Введите сумму перевода (в рублях): ";
		int64_t amount = input_amount_kopecks();
		result = manager.debit_m.transfer(id_from, id_to, amount);
	}
	else {
		//перевод другому клиенту по email
		std::cout << "Введите email клиента, которому хотите перевести " << std::endl;
		std::string email;
		std::cin >> email;
		clear_buffer();
		std::cout << "Введите сумму перевода (в рублях): " << std::endl;
		int64_t amount = input_amount_kopecks();
		result = manager.debit_m.transfer(id_from, email, amount);
	}
	if (!result) {
		switch (result.error()) {
		case(Error::amount_error):
			std::cout << "Ошибка: сумма должна быть положительной " << std::endl;
			break;
		case(Error::insufficient_funds):
			std::cout << "Ошибка: недостаточно средств " << std::endl;
			break;
		case(Error::user_not_found):
			std::cout << "Ошибка: отсутствует получатель с данным email " << std::endl;
			break;
		case(Error::active_acc_not_found):
			std::cout << "Ошибка: у получателя с данным email нет активного дебетового счета "
				<< std::endl;
			break;
		case(Error::same_accounts):
			std::cout << "Нельзя перевести средства на этот же самый счет " << std::endl;
			break;
		default:
			std::cout << "Операция не выполнена (счёт недоступен или закрыт)" << std::endl;
			break;
		}
	}
	else {
		std::cout << "Перевод успешно выполнен. Текущий баланс: " << *result / 100 << " руб. " <<
			*result % 100 << " коп." << std::endl;
	}
}

void close_debit_ui(Managers& manager, int64_t user_id) {
	std::vector<Debit> active_debits = manager.debit_m.get_active_debit_acc(user_id);
	if (active_debits.empty()) {
		std::cout << "У Вас нет открытых дебетовых счетов." << std::endl;
		return;
	}

	print_debits(active_debits);
	std::cout << "0. Отмена" << std::endl;
	std::cout << "Выберите счёт для закрытия (введите порядковый номер): ";

	int64_t choice = get_variant(static_cast<int64_t>(active_debits.size()));
	if (choice == 0) {
		return;
	}

	int64_t debit_id = active_debits[choice - 1].id_;
	std::expected<void, Error> res = manager.debit_m.close_debit(debit_id);

	if (!res) {
		switch (res.error()) {
		case Error::non_zero_balance:
			std::cout << "Ошибка: невозможно закрыть счёт с ненулевым балансом. Сначала снимите или переведите средства." << std::endl;
			break;
		case Error::acc_closed:
			std::cout << "Ошибка: этот счёт уже закрыт." << std::endl;
			break;
		default:
			std::cout << "Не удалось закрыть счёт." << std::endl;
			break;
		}
		return;
	}

	std::cout << "Дебетовый счёт (id = " << debit_id << ") успешно закрыт." << std::endl;
}


void open_deposit_ui(Managers& manager, int64_t user_id) {
	// Отбираем только открытые дебетовые счета - можно сделать такую функцию в debit_manager

	std::vector<Debit> active_debits = manager.debit_m.get_active_debit_acc(user_id);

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
		int64_t debit_choice = get_variant(static_cast<int>(active_debits.size()));
		if (debit_choice == 0) {
			return;
		}
		debit_id = active_debits[debit_choice - 1].id_;
	}

	std::cout << "Введите сумму в рублях (Минимум " << selected_cond.min_amount_ / 100 << " руб.): ";
	int64_t amount_kopecks = input_amount_kopecks();

	// Вызов бизнес-логики менеджера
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

int64_t run_auth_menu(Managers& manager) {
	std::expected<int64_t, Error> result = std::unexpected(Error::database_error);
	while (!result) {
		show_auth_menu();
		int64_t choice = get_variant(1);
		switch (choice) {
		case(0):
			result = sign_up_ui(manager);
			break;
		case(1):
			result = sign_in(manager);
			break;
		default:
			break;
		}
	}
	return (*result);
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

void run_main_menu(Managers& manager) {
	bool is_authorized = false;
	int64_t user_id = 0;
	while (true) {
		try {
			if (!is_authorized) {
				user_id = run_auth_menu(manager);
				is_authorized = true;
			}
			show_main_menu();
			int64_t var = get_variant(7);
			switch (var) {
			case (0):
				is_authorized = false;
				break;
			case (1):
				show_debit_acc_ui(manager, user_id);
				show_deposit_acc_ui(manager, user_id);
				break;
			case (2):
				open_debit_ui(manager, user_id);
				break;
			case (3):
				top_up_ui(manager, user_id);
				break;
			case (4):
				withdraw_ui(manager, user_id);
				break;
			case (5):
				transfer_ui(manager, user_id);
				break;
			case (6):
				close_debit_ui(manager, user_id);
				break;
			case (7):
				open_deposit_ui(manager, user_id);
				break;
			default:
				return;
			}
		}
		catch (const std::exception& e) {
			std::cout << "Сбой в работе (" << e.what() << "). Попробуйте позже" << std::endl;
		}
		catch (...) {
			std::cout << "Неизвестный сбой в работе. Попробуйте позже" << std::endl;
		}
	}
}

