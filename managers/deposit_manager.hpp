#pragma once
#include "database/database.hpp"
#include <expected>
#include <cstdint>


class Debit_manager;
//Бизнес-логика классов и их условий
class Deposit_manager {
public:
	using storage_type = decltype(init_storage(""));

	Deposit_manager(storage_type& storage)
		:storage_(storage){ }

	~Deposit_manager() = default;

	std::expected <int64_t, Error> open_deposit(
		Debit_manager& debit_manager,
		int64_t user_id,
		int64_t debit_id,
		int64_t amount,
		int condition_id);

	std::vector<Deposit> get_all_deposit_acc(int64_t user_id);

	//кинет исключение, если не найдет id в базе
	int64_t get_balance(int64_t id);

	Deposit_condition get_condition(int64_t condition_id);

	std::vector<Deposit_condition> get_all_condition();

private:
	storage_type& storage_;
};