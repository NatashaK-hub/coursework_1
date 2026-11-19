#pragma once
#include <string>
#include <cstdint>
#include <optional>

enum class Error {
	password_error,
	user_not_found,
	account_not_found,
	amount_error,
	email_already_exists,
	passport_already_exists,
	INN_already_exists,
	database_error,
	insufficient_funds,
	same_accounts,
	acc_closed
};

struct User {
	User() = default;
	User(const std::string& fam_name, const std::string& name, const std::string& patronymic, const std::string& passport,
		const std::string& INN, const std::string& email, const std::string& password)
		:family_name_(fam_name)
		, name_(name)
		, patronymic_(patronymic)
		, passport_(passport)
		, INN_(INN)
		, email_(email)
		, password_(password)
	{ }

	int64_t user_id_ =0;
	std::string family_name_;
	std::string name_;
	std::string patronymic_;
	std::string passport_;
	std::string INN_;
	std::string email_;
	bool role_ = false;//client=false; admin=true;
	std::string password_;
};

struct Debit {
	int64_t id_ = 0;
	int64_t user_id_ = 0;
	int64_t balance_ =0;//в копейках
	int64_t start_timestamp_ =0;
	//int64_t end_timestamp_ = 0;//счет открыт
	std::optional<std::int64_t> end_timestamp_ =std::nullopt;
	bool is_active_ = true;
};

struct Deposit_condition {
	int condition_id_ =0;
	int duration_days_ =0;
	double rate_percent_=0;
	int64_t min_amount_=0;//мин сумма вклада
	std::string name_condition_;
	bool is_active_ = true;
};

struct Deposit {
	int64_t id_=0;
	int64_t user_id_ = 0;
	int64_t balance_=0;//в копейках
	int64_t start_timestamp_=0;
//	int64_t end_timestamp_ = 0;//cчет открыт
	std::optional<int64_t> end_timestamp_ = std::nullopt;
	bool is_active_ = true;
	int condition_id_ =0;
};

struct Credit_condition {
	int condition_id_=0;
	int64_t limit_=0;
	double rate_percent_=0;
	int64_t monthly_pay_=0;
	double commission_percent=0;//комиссия
	std::string name_condition_;
	bool is_active_ = true;
};

struct Credit {
	int64_t id_=0;
	int64_t user_id_ = 0;
	int64_t balance_=0;//в копейках
	int64_t start_timestamp_=0;
//	int64_t end_timestamp_ = 0;
    std::optional<int64_t> end_timestamp_ = std::nullopt;
	bool is_active_=true;
	int condition_id_=0;
};