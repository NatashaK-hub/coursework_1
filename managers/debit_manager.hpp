#pragma once
#include "structures/structures.hpp"
#include "database/database.hpp"
#include <expected>

class Deposit_manager;

class Debit_manager {
	friend class Deposit_manager;
public:

	using storage_type = decltype(init_storage(""));

	Debit_manager(storage_type& storage)
		:storage_(storage){}

	~Debit_manager() = default;


	std::vector<Debit> get_all_debit_acc(int64_t user_id);


	int64_t get_balance( int64_t id) {
        return storage_.get<Debit>(id).balance_; //вернет баланс или бросит std::system_error
	}
	//создать счет функция

	std::vector<Debit> get_active_debit_acc(int64_t user_id);

	int64_t open_debit(int64_t user_id);

	std::expected<int64_t, Error> top_up(int64_t id, int64_t amount);

	std::expected<int64_t, Error> withdraw(int64_t id, int64_t amount);

	std::expected<int64_t, Error> transfer(int64_t id_from, int64_t id_to, int64_t amount);

	std::expected<int64_t, Error> transfer(int64_t id_from, const std::string& email_to,
		int64_t amount);

	std::expected<void, Error> close_debit(int64_t id);

private:
	 storage_type& storage_;

	 std::expected<int64_t, Error> top_up_private(int64_t id, int64_t amount);

	 std::expected<int64_t, Error> withdraw_private(int64_t id, int64_t amount);
};