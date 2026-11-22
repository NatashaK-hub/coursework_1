#pragma once
#include "database/database.hpp"
#include "time_utils/time_utils.hpp"
#include "debit_manager.hpp"
#include <expected>
#include <cstdint>

class Deposit_manager {
public:
	using StorageType = decltype(initStorage(""));

	Deposit_manager(StorageType& storage)
		:storage_(storage){ }

	~Deposit_manager() = default;

	//дописать. friend-класс, перевод с дебета на депозит
	std::expected <int64_t, Error> make_deposit(Debit_manager& debit_manager, int64_t user_id,
		int64_t debit_id, int64_t amount, int condition_id) {
		if (amount <= 0) {
			return std::unexpected(Error::amount_error);
		}
		Deposit_condition cond = storage_.get<Deposit_condition>(condition_id);
		if (cond.is_active_ == false) {
			return std::unexpected(Error::condition_inactive);
		}
		if (cond.min_amount_ > amount) {
			return std::unexpected(Error::amount_too_small);
		}
		auto guard = storage_.transaction_guard();
		std::expected<int64_t, Error> deb_balance = debit_manager.withdraw_private(debit_id, amount);
		if (!deb_balance) {
			return deb_balance;
		}
		Deposit new_deposit{
			.user_id_ = user_id,
			.balance_ = amount,
			.start_timestamp_ = time_utils::now_timestamp(),
			.condition_id_ = condition_id
		};
		int64_t deposit_id = storage_.insert(new_deposit);
		guard.commit();
		return deposit_id;
	}

private:
	StorageType& storage_;
};