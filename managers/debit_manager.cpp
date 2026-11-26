#include "debit_manager.hpp"
#include "time_utils/time_utils.hpp"


std::vector<Debit> Debit_manager:: get_all_debit_acc(int64_t user_id) {
	return(storage_.get_all<Debit>(sqlite_orm::where(sqlite_orm::c(&Debit::user_id_) == user_id)));
}

std::expected<int64_t, Error> Debit_manager::top_up(int64_t id, int64_t amount) {
	if (amount <= 0) {
		return std::unexpected(Error::amount_error);
	}
	auto guard = storage_.transaction_guard();
	std::expected<int64_t, Error> result = top_up_private(id, amount);
	//при ненайденном Debit по id летит исключение
	if (result) {
		guard.commit();
	}
	return result;
}


std::expected<int64_t, Error> Debit_manager:: withdraw(int64_t id, int64_t amount) {
	if (amount <= 0) {
		return std::unexpected(Error::amount_error);
	}
	auto guard = storage_.transaction_guard();
	//при ненайденном Debit по id летит исключение
	std::expected<int64_t, Error> result = withdraw_private(id, amount);
	if (result) {
		guard.commit();
	}
	return result;
}

std::expected<int64_t, Error> Debit_manager:: transfer(int64_t id_from, int64_t id_to, int64_t amount) {
	if (amount <= 0) {
		return std::unexpected(Error::amount_error);
	}
	if (id_from == id_to) {
		return std::unexpected(Error::same_accounts);
	}
	auto external_guard = storage_.transaction_guard();
	std::expected<int64_t, Error> first = withdraw_private(id_from, amount);
	if (!first) {
		return first;
	}
	std::expected<int64_t, Error> second = top_up_private(id_to, amount);
	if (!second) {
		return second;
	}
	external_guard.commit();
	return first;
}

std::expected<void, Error> Debit_manager:: close_debit(int64_t id) {
	Debit deb = storage_.get<Debit>(id);
	if (deb.balance_ != 0) {
		return std::unexpected(Error::non_zero_balance);
	}
	if (deb.end_timestamp_) {
		return std::unexpected(Error::acc_closed);
	}
	deb.end_timestamp_ = time_utils::now_timestamp();
	storage_.update(deb);
	return {};
}

std::expected<int64_t, Error> Debit_manager:: top_up_private(int64_t id, int64_t amount) {
	//при ненайденном Debit по id летит исключение
	Debit deb = storage_.get<Debit>(id);
	if (deb.end_timestamp_) {
		return std::unexpected(Error::acc_closed);
	}
	deb.balance_ += amount;
	storage_.update(deb);
	return (deb.balance_);
}

std::expected<int64_t, Error> Debit_manager::withdraw_private(int64_t id, int64_t amount) {
	//при ненайденном Debit по id летит исключение
	Debit deb = storage_.get<Debit>(id);
	if (deb.end_timestamp_) {
		return std::unexpected(Error::acc_closed);
	}
	if (deb.balance_ < amount) {
		return std::unexpected(Error::insufficient_funds);
	}
	deb.balance_ -= amount;
	storage_.update(deb);
	return (deb.balance_);
}