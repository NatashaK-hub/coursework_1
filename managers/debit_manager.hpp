#include "structures/structures.hpp"
#include "database/database.hpp"
#include<expected>


class Debit_manager {
public:
	Debit_manager(const std::string& db)
		:storage_(initStorage(db))
	{
		storage_.sync_schema();
	}

	~Debit_manager() = default;

	std::vector<Debit> get_all_debit_acc(int64_t user_id) {
		return(storage_.get_all<Debit>(sqlite_orm::where(sqlite_orm::c(&Debit::user_id_) == user_id)));
	}



	int64_t get_balance( int64_t id) {
		//что делать, если указатель nullptr
		auto deb = storage_.get_no_throw<Debit>(id); //вернет указатель на Debit или nullptr
		assert(deb != nullptr && "указатель на debit не должен быть null");
		return deb->balance_;
	}

	int64_t get_balance(const Debit& deb) {
		return deb.balance_;
	}

	std::expected<int64_t, Error> top_up(int64_t id, int64_t amount) {
		if (amount < 0) {
			return std::unexpected(Error::amount_error);
		}
		auto deb = storage_.get_no_throw<Debit>(id);
		if (!deb) {
			return std::unexpected(Error::account_not_found);
		}
		int64_t deb_balance = deb->balance_;
		int64_t new_balance = deb_balance + amount;
		storage_.update_all(sqlite_orm::set(sqlite_orm::c(&Debit::balance_) = new_balance),
			sqlite_orm::where(sqlite_orm::c(&Debit::id_) == id));
		return (new_balance);
	}

private:
	 using StorageType = decltype(initStorage(""));
	 StorageType storage_;
};