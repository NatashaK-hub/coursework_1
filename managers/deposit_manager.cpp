#include "deposit_manager.hpp"
#include "time_utils/time_utils.hpp"
#include "debit_manager.hpp"


std::expected <int64_t, Error> Deposit_manager:: make_deposit(Debit_manager& debit_manager, int64_t user_id,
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


std::vector<Deposit> Deposit_manager:: get_all_deposit_acc(int64_t user_id) {
	return storage_.get_all<Deposit>(sqlite_orm::where(sqlite_orm::c(&Deposit::user_id_) == user_id));
}

int64_t Deposit_manager:: get_balance(int64_t id) {
	return storage_.get<Deposit>(id).balance_;
}

Deposit_condition Deposit_manager:: get_condition(int64_t condition_id) {
	return storage_.get<Deposit_condition>(condition_id);
}

std::vector<Deposit_condition> Deposit_manager::get_all_condition() {
	return storage_.get_all<Deposit_condition>(sqlite_orm::where(
		sqlite_orm::c(&Deposit_condition::is_active_) == true));
}