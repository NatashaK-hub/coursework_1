#include <optional>
#include<variant>
#include "structures/structures.hpp"
#include "database/database.hpp"


class User_manager {
public:
	User_manager(const std::string& db)
		:storage_(initStorage(db)) {
		storage_.sync_schema();//false - сотрет при обновлении все данные
		//storage_.sync_schema(true);//true - при обновлении не сотрет все данные
	}

	//регистрация
	void sign_up(const User& user_1) {
		storage_.insert(user_1);
	}

	//поймать в меню
	User get_user(const std::string& email, const std::string& password) {
		std::vector<User> user = storage_.get_all<User>(sqlite_orm::where(
			sqlite_orm::c(&User::email_) == email));
		if (user.size() == 0) {
			throw std::invalid_argument("Такого пользователя не существует");
		}
		if (password != user[0].password_) {
			throw std::domain_error("Неверный пароль");
		}

		return user[0];
	}

	int64_t get_id(const std::string& email, const std::string& password) {
		return get_user(email, password).user_id_;
	}

	std::vector<std::variant<Debit, Credit, Deposit>> get_all_accounts(int64_t user_id) {
		// 1. Создаем пустой вектор нужного типа

		std::vector<std::variant<Debit, Credit, Deposit>> all_accounts;

		storage_.get_all<Debit>(sqlite_orm::where(sqlite_orm::c(&Debit::user_id_) == user_id));

		// 2. Создаем временный пустой объект (например, дебетовый счет)
		Debit fake_debit;
		// fake_debit.balance_ = 1000; // можно заполнить поле, если нужно для теста

		// 3. Кладем его в вектор (variant сам поймет тип)
		all_accounts.push_back(fake_debit);

		// 4. Возвращаем вектор
		return all_accounts;
	}

private:
	using StorageType = decltype(initStorage(""));
	StorageType storage_;
};