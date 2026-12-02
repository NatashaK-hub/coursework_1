#pragma once
#include "managers/user_manager.hpp"
#include "managers/debit_manager.hpp"
#include "managers/deposit_manager.hpp"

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


//вспомогательные функции ввода/вывода
void clear_buffer();
//параметр count - максимальное число, которое можно ввести
int64_t get_variant(int64_t count);
// Вспомогательная функция для безопасного ввода суммы в рублях и перевода в копейки
int64_t input_amount_kopecks();


//отрисовка меню и списков
void show_auth_menu();
void show_main_menu();
void print_debits(const std::vector<Debit>& debits);
void show_condition_ui(const std::vector<Deposit_condition>& conds);

//авторизация и регистрация
std::expected<int64_t, Error> sign_in(Managers& manager);
std::expected<int64_t, Error> sign_up_ui(Managers& manager);


//просмотр счетов и вкладов
void show_debit_acc_ui(Managers& managers, int64_t user_id);
void show_deposit_acc_ui(Managers& managers, int64_t user_id);


//операции с дебетовыми счетами
void open_debit_ui(Managers& manager, int64_t user_id);
void top_up_ui(Managers& manager, int64_t user_id);
void withdraw_ui(Managers& manager, int64_t user_id);
void transfer_ui(Managers& manager, int64_t user_id);
void close_debit_ui(Managers& manager, int64_t user_id);


//операции с вкладами
void open_deposit_ui(Managers& manager, int64_t user_id);


int64_t run_auth_menu(Managers& manager);
void run_main_menu(Managers& manager, int64_t user_id);

