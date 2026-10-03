#include <iostream>
#include <string>
#include "sqlite3.h" // Файл лежит в папке проекта
#include "sqlite_orm.h" // Файл лежит в папке проекта

using namespace sqlite_orm;

struct User {
    int id;
    std::string name;
};

int main() {
    std::setlocale(LC_ALL, "Russian");
    try {
        auto storage = make_storage("my_project_db.sqlite",
            make_table("users",
                make_column("id", &User::id, primary_key().autoincrement()),
                make_column("name", &User::name)
            )
        );

        storage.sync_schema();
        storage.insert(User{ -1, "Alex" });

        std::cout << "Ура! База данных успешно работает через CMake!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
    return 0;
}