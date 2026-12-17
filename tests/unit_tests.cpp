#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "database/database.hpp"
#include "managers/user_manager.hpp"
#include "managers/debit_manager.hpp"
#include "managers/deposit_manager.hpp"

// Фикстура: автоматически поднимает чистую БД в памяти с тарифами и 3 клиентами перед каждым тестом
struct Bank_test_fixture {
	using storage_type = decltype(init_storage(""));
	storage_type test_storage;
	User_manager user_m;
	Debit_manager debit_m;
	Deposit_manager depos_m;

	Bank_test_fixture()
		: test_storage(init_storage(":memory:"))
		, user_m(test_storage)
		, debit_m(test_storage)
		, depos_m(test_storage)
	{
		test_storage.sync_schema();
		init_default_conditions(test_storage);

		std::vector<User> default_users = {
			User("Ivanov", "Ivan", "Ivanovich", "1111111111", "1111111111", "ex1@mail.ru", "1234"),
			User("Petrov", "Petr", "Petrovich", "2222222222", "2222222222", "ex2@mail.ru", "1234"),
			User("Pavlov", "Pavel", "Pavlovich", "3333333333", "3333333333", "ex3@mail.ru", "1234")
		};

		for (size_t i = 0; i < default_users.size(); ++i) {
			user_m.sign_up_database(default_users[i]);
		}
	}
};

TEST_CASE_FIXTURE(Bank_test_fixture, "1. Регистрация, дубликаты и авторизация с хешированием") {
	// Успешный вход предустановленного клиента
	auto login_ok = user_m.get_user("ex1@mail.ru", "1234");
	CHECK(login_ok.has_value());
	CHECK(login_ok->name_ == "Ivan");
	// Проверяем, что пароль в БД захеширован (содержит соль и разделитель '$'), а не равен "1234"
	CHECK(login_ok->password_ != "1234");
	CHECK(login_ok->password_.find('$') != std::string::npos);

	// Ошибка: неверный пароль
	auto bad_pass = user_m.get_user("ex1@mail.ru", "wrong_password");
	CHECK(!bad_pass.has_value());
	CHECK(bad_pass.error() == Error::password_error);

	// Ошибка: несуществующий email
	auto not_found = user_m.get_user("unknown@mail.ru", "1234");
	CHECK(!not_found.has_value());
	CHECK(not_found.error() == Error::user_not_found);

	// Ошибка: дубликат email при регистрации
	User dup_email("Sidorov", "Sidr", "Sidorovich", "9999999999", "9999999999", "ex1@mail.ru", "5555");
	auto res_email = user_m.sign_up_database(dup_email);
	CHECK(!res_email.has_value());
	CHECK(res_email.error() == Error::email_already_exists);

	// Ошибка: дубликат ИНН
	User dup_inn("Sidorov", "Sidr", "Sidorovich", "9999999999", "1111111111", "new@mail.ru", "5555");
	auto res_inn = user_m.sign_up_database(dup_inn);
	CHECK(!res_inn.has_value());
	CHECK(res_inn.error() == Error::INN_already_exists);
}

TEST_CASE_FIXTURE(Bank_test_fixture, "2. Дебетовые счета: пополнение, снятие и закрытие") {
	int64_t user_id = 1; // Ivanov
	int64_t acc_id = debit_m.open_debit(user_id);
    // Пополнение на 500 руб. (50 000 коп.)
	auto top_res = debit_m.top_up(acc_id, 500 * 100);
	CHECK(top_res.has_value());
	CHECK(*top_res == 500 * 100);

	// Ошибка: пополнение на отрицательную сумму
	auto bad_top = debit_m.top_up(acc_id, -100);
	CHECK(!bad_top.has_value());
	CHECK(bad_top.error() == Error::amount_error);

	// Ошибка: попытка закрыть счёт с ненулевым балансом
	auto close_fail = debit_m.close_debit(acc_id);
	CHECK(!close_fail.has_value());
	CHECK(close_fail.error() == Error::non_zero_balance);

	// Ошибка: снятие суммы больше остатка
	auto over_withdraw = debit_m.withdraw(acc_id, 1000 * 100);
	CHECK(!over_withdraw.has_value());
	CHECK(over_withdraw.error() == Error::insufficient_funds);

	// Успешное снятие всего остатка (500 руб.) и закрытие счёта
	auto ok_withdraw = debit_m.withdraw(acc_id, 500 * 100);
	CHECK(ok_withdraw.has_value());
	CHECK(*ok_withdraw == 0);

	auto close_ok = debit_m.close_debit(acc_id);
	CHECK(close_ok.has_value());

	// Проверяем, что список активных счетов теперь пуст, а в общем списке счёт остался
	CHECK(debit_m.get_active_debit_acc(user_id).empty());
	CHECK(debit_m.get_all_debit_acc(user_id).size() == 1);

	// Ошибка: пополнение закрытого счёта
	auto closed_top = debit_m.top_up(acc_id, 100 * 100);
	CHECK(!closed_top.has_value());
	CHECK(closed_top.error() == Error::acc_closed);
}

TEST_CASE_FIXTURE(Bank_test_fixture, "3. Переводы: между своими счетами и по email") {
	int64_t ivan_id = 1;
	int64_t petr_id = 2;

	int64_t ivan_acc1 = debit_m.open_debit(ivan_id);
	int64_t ivan_acc2 = debit_m.open_debit(ivan_id);
	debit_m.top_up(ivan_acc1, 1000 * 100); // 1000 руб.

	// Ошибка: перевод на тот же самый счёт
	auto same_res = debit_m.transfer(ivan_acc1, ivan_acc1, 100 * 100);
	CHECK(!same_res.has_value());
	CHECK(same_res.error() == Error::same_accounts);

	// Успешный перевод между своими счетами (300 руб.)
	auto self_tr = debit_m.transfer(ivan_acc1, ivan_acc2, 300 * 100);
	CHECK(self_tr.has_value());
	CHECK(*self_tr == 700 * 100);

	// Проверяем реальные балансы обоих счетов в базе данных
	auto ivan_debits = debit_m.get_active_debit_acc(ivan_id);
	REQUIRE(ivan_debits.size() == 2);
	CHECK(ivan_debits[0].balance_ == 700 * 100);
	CHECK(ivan_debits[1].balance_ == 300 * 100);

	// Ошибка: перевод по email получателю, у которого ещё нет открытого счёта
	auto no_acc_tr = debit_m.transfer(ivan_acc1, "ex2@mail.ru", 200 * 100);
	CHECK(!no_acc_tr.has_value());
	CHECK(no_acc_tr.error() == Error::active_acc_not_found);

	// Открываем счёт Петру и повторяем перевод по email (200 руб.)
	int64_t petr_acc = debit_m.open_debit(petr_id);
	auto email_tr = debit_m.transfer(ivan_acc1, "ex2@mail.ru", 200 * 100);
	CHECK(email_tr.has_value());
	CHECK(*email_tr == 500 * 100); // У Ивана осталось 500 руб.

	// Проверяем, что деньги реально дошли Петру
	auto petr_debits = debit_m.get_active_debit_acc(petr_id);
	CHECK(petr_debits[0].balance_ == 200 * 100);
}

TEST_CASE_FIXTURE(Bank_test_fixture, "4. Открытие вклада и откат транзакции при ошибках") {
	int64_t ivan_id = 1;
	int64_t ivan_acc = debit_m.open_debit(ivan_id);
	debit_m.top_up(ivan_acc, 20'000 * 100); // Кладем 20 000 руб.

	std::vector<Deposit_condition> conds = depos_m.get_all_condition();
	REQUIRE(!conds.empty()); // Тариф 0: "Быстрый старт" (минимум 10 000 руб.)

	// Ошибка: сумма меньше минимальной (5 000 руб. < 10 000 руб.)
	auto small_res = depos_m.open_deposit(debit_m, ivan_id, ivan_acc, 5'000 * 100, conds[0].condition_id_);
	CHECK(!small_res.has_value());
	CHECK(small_res.error() == Error::amount_too_small);

	// Успешное открытие вклада на 15 000 руб.
	auto ok_dep = depos_m.open_deposit(debit_m, ivan_id, ivan_acc, 15'000 * 100, conds[0].condition_id_);
	CHECK(ok_dep.has_value());

	// Проверяем, что с дебетового счёта списалось 15 000 и осталось 5 000 руб.
	auto debits = debit_m.get_active_debit_acc(ivan_id);
	CHECK(debits[0].balance_ == 5'000 * 100);

	// Проверяем, что вклад появился у клиента с балансом 15 000 руб.
	auto deposits = depos_m.get_all_deposit_acc(ivan_id);
	CHECK(deposits.size() == 1);
	CHECK(deposits[0].balance_ == 15'000 * 100);
}
