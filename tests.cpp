#include <iostream>
#include <clocale>
#include <string>
#include <optional>
#include "database.hpp" // Подключаем наш файл с таблицами базы данных
#include "managers/user_manager.hpp"
#include "menu/menu.hpp"

int main() {
    // Настройка корректного отображения русского языка в консоли
    std::setlocale(LC_ALL, "Russian");
    // 1. Инициализируем базу данных. На диске создается (или открывается) файл "bank_system.db"
    auto storage = initStorage("bank_system.db");

    // 2. Встроенная функция автоматического обновления схемы (миграции) при каждом запуске!
    // Она проверит ваши C++ структуры (User, Debit, CreditCard, Deposit) 
    // и сама создаст или обновит таблицы в файле .db, не стирая старые данные.
    storage.sync_schema();

    std::cout << "[СИСТЕМА] База данных успешно подключена и обновлена при старте!" << std::endl;
    init_default_conditions(storage);
    Managers manager(storage);

    run_main_menu(manager);
    return 0;
}