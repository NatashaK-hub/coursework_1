#include <optional>
#include<variant>
#include "structures/structures.hpp"
#include "database/database.hpp"
#include <expected>


class User_manager {
public:
	User_manager(const std::string& db)
		:storage_(initStorage(db)) {
		storage_.sync_schema();//false - сотрет при обновлении все данные
		//storage_.sync_schema(true);//true - при обновлении не сотрет все данные
	}

	//регистрация
	//если такой юзер уже существует - отказ. Проверить почту, паспорт,ИНН,снилс
	void sign_up(const User& user_1) {
		storage_.insert(user_1);
	}

	//поймать в меню
	std::expected<User, Error> get_user(const std::string& email, const std::string& password) {
		std::vector<User> user = storage_.get_all<User>(sqlite_orm::where(
			sqlite_orm::c(&User::email_) == email));
		if (user.size() == 0) {
			return std::unexpected(Error::user_not_found);
		}
		if (password != user[0].password_) {
			return std::unexpected(Error::password_error);
		}
		return user[0];
	}

private:
	using StorageType = decltype(initStorage(""));
	StorageType storage_;
};