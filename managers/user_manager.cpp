#include "user_manager.hpp"

std::expected<int64_t, Error> User_manager:: sign_up_database(const User& user_1) {
	try {
		int64_t user_id = storage_.insert(user_1);
		return user_id;
	}
	catch (const std::exception& err) {
		std::string err_msg = err.what();
		if (err_msg.find("UNIQUE") != std::string::npos) {
			if (err_msg.find("email") != std::string::npos) {
				return std::unexpected(Error::email_already_exists);
			}
			if (err_msg.find("INN") != std::string::npos) {
				return std::unexpected(Error::INN_already_exists);
			}
			if (err_msg.find("passport") != std::string::npos) {
				return std::unexpected(Error::passport_already_exists);
			}
		}
		return std::unexpected(Error::database_error);
	}
	catch (...) {
		return std::unexpected(Error::database_error);
	}
}


std::expected<User, Error> User_manager::get_user(const std::string& email, const std::string& password) {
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