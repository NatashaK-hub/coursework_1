#include "person.hpp"

class Account {
public:
	Account()=delete;
	Account(const Person& owner, int summa = 0);
	Account(const Account& src) = delete;
	//менять(?) для person
	virtual ~Account() = default;
	int get_balance() const;
	//пополнение счета
	void deposit(int amount);
	//снятие со счета
	virtual void withdrawal()=0;

private:
	int id_ = 0;//id счета
	Person owner_;
	//кол-во рублей на счету; пока int
	int summa_ = 0;
};