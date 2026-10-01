#include "account.hpp"
#include <stdexcept>

Account::Account(const Person& owner, int summa) 
    :owner_(owner)
    ,summa_(summa)
    ,id_(0)
{ }

void Account::deposit(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("amount must be positive");
    }
    else {
        summa_ += amount;
    }
}