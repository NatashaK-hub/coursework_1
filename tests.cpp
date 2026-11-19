#include <iostream>
#include <clocale>
#include <string>
#include <optional>
#include "database.hpp" // Подключаем наш файл с таблицами базы данных
#include "managers/user_manager.hpp"
#include "menu/menu.hpp"
#include <windows.h>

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

    Managers manager(storage);

    show_auth_menu();
    int var = get_variant(2);
    if (var) {
       switch (var) {
       case (1):
           sign_up_ui(manager);
           break;
       case (2):
           sign_in(manager);
           break;
       }
    }

    // 3. Сюда позже добавим вызов главного меню:
    // runMainMenu(storage);

    return 0;
}