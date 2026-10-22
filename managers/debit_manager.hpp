#include "structures/structures.hpp"
#include "database/database.hpp"

class Debit_manager {
public:
	Debit_manager(const std::string& db)
		:storage_(initStorage(db))
	{
		storage_.sync_schema();
	}

	~Debit_manager();

	int64_t get_balance( int64_t id) {
		//что делать, если указатель nullptr
		auto deb = storage_.get_no_throw<Debit>(id); //вернет указатель на Debit или nullptr
		return deb->balance_;
	}

private:
	 using StorageType = decltype(initStorage(""));
	 StorageType storage_;
};