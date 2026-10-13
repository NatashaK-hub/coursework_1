#pragma once
#include<sqlite_orm.h>
#include "structures.hpp"

inline auto initStorage(const std::string& db_path) {
	return sqlite_orm::make_storage(db_path,
		sqlite_orm::make_table("users",
			sqlite_orm::make_column("user_id", &User::user_id_,
				sqlite_orm::primary_key().autoincrement()),
			sqlite_orm::make_column("family_name", &User::family_name_),
			sqlite_orm::make_column("name", &User::name_),
			sqlite_orm::make_column("patronymic", &User::patronymic_),
			sqlite_orm::make_column("passport", &User::passport_),
			sqlite_orm::make_column("INN", &User::INN_),
			sqlite_orm::make_column("snils", &User::snils_),
			sqlite_orm::make_column("role", &User::role_),
			sqlite_orm::make_column("password", &User::password_)));
}