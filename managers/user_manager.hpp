#pragma once
#include <optional>
#include "structures/structures.hpp"
#include "database/database.hpp"
#include <expected>


class User_manager {
public:
	using StorageType = decltype(initStorage(""));
	User_manager(StorageType& storage)
		:storage_(storage) {
	}

	//регистрация
	//если такой юзер уже существует - отказ. Проверить почту, паспорт,ИНН,снилс
	std::expected<int64_t, Error> sign_up_database(const User& user_1);

	//поймать в меню
	std::expected<User, Error> get_user(const std::string& email, const std::string& password);

private:
	StorageType& storage_;
};