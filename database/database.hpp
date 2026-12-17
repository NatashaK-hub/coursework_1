#pragma once
#include<optional>
#include<sqlite_orm.h>
#include "structures.hpp"

inline auto init_storage(const std::string& db_path) {
	return sqlite_orm::make_storage(db_path,
		sqlite_orm::make_table("users",
			sqlite_orm::make_column("user_id", &User::user_id_,
				sqlite_orm::primary_key().autoincrement()),
			sqlite_orm::make_column("family_name", &User::family_name_),
			sqlite_orm::make_column("name", &User::name_),
			sqlite_orm::make_column("patronymic", &User::patronymic_),
			sqlite_orm::make_column("passport", &User::passport_, sqlite_orm::unique()),
			sqlite_orm::make_column("INN", &User::INN_, sqlite_orm::unique()),
			sqlite_orm::make_column("email", &User::email_, sqlite_orm::unique()),
			sqlite_orm::make_column("role", &User::role_),
			sqlite_orm::make_column("password", &User::password_)),
		sqlite_orm::make_table("debit",
			sqlite_orm::make_column("id", &Debit::id_,
				sqlite_orm::primary_key().autoincrement()),
			sqlite_orm::make_column("user_id", &Debit::user_id_),
			sqlite_orm::make_column("balance", &Debit::balance_),
			sqlite_orm::make_column("start_timestamp", &Debit::start_timestamp_),
			sqlite_orm::make_column("end_timestamp", &Debit::end_timestamp_),
			sqlite_orm::foreign_key(&Debit::user_id_).references(&User::user_id_)),
		sqlite_orm::make_table("deposit_conditions",
			sqlite_orm::make_column("condition_id", &Deposit_condition::condition_id_,
				sqlite_orm::primary_key().autoincrement()),
			sqlite_orm::make_column("duration_days", &Deposit_condition::duration_days_),
			sqlite_orm::make_column("rate_percent", &Deposit_condition::rate_percent_),
			sqlite_orm::make_column("min_amount", &Deposit_condition::min_amount_),
			sqlite_orm::make_column("name_condition", &Deposit_condition::name_condition_),
			sqlite_orm::make_column("is_active", &Deposit_condition::is_active_)),
		sqlite_orm::make_table("deposit",
			sqlite_orm::make_column("id", &Deposit::id_,
				sqlite_orm::primary_key().autoincrement()),
			sqlite_orm::make_column("user_id", &Deposit::user_id_),
			sqlite_orm::make_column("balance", &Deposit::balance_),
			sqlite_orm::make_column("start_timestamp", &Deposit::start_timestamp_),
			sqlite_orm::make_column("end_timestamp", &Deposit::end_timestamp_),
			sqlite_orm::make_column("condition_id", &Deposit::condition_id_),
			sqlite_orm::foreign_key(&Deposit::user_id_).references(&User::user_id_),
			sqlite_orm::foreign_key(&Deposit::condition_id_).references(
				&Deposit_condition::condition_id_)));
}
template <typename Storage>
void init_default_conditions(Storage& storage) {
	if (storage.count<Deposit_condition>() > 0) {
		return;
	}
	std::vector<Deposit_condition> default_conditions = {
		Deposit_condition{
			.duration_days_ = 90,
			.rate_percent_ = 14.5,
			.min_amount_ = 10'000 * 100, //10 000 руб в копейки
			.name_condition_ = "Быстрый старт",
			.is_active_=true
        },
		Deposit_condition{
			.duration_days_ = 180,
			.rate_percent_ = 16.0,
			.min_amount_ = 50'000 * 100, // 50 000 руб в копейки
			.name_condition_ = "Оптимальный",
			.is_active_ = true
		},
		Deposit_condition{
			.duration_days_ = 365,
			.rate_percent_ = 18.5,
			.min_amount_ = 100'000 * 100,
			.name_condition_ = "Накопительный Максимум",
			.is_active_ = true
		},
		Deposit_condition{
			.duration_days_ = 730,
			.rate_percent_ = 15.0,
			.min_amount_ = 300'000 * 100,
			.name_condition_ = "Долгосрочный Премиум",
			.is_active_ = true
		}
	};
	auto guard = storage.transaction_guard();
	for (size_t i = 0; i < default_conditions.size(); i++) {
		storage.insert(default_conditions[i]);
	}
	guard.commit();
}
