cmake_minimum_required(VERSION 3.20)
project(coursework_1 LANGUAGES C CXX) # Явно указываем C и CXX, так как есть sqlite3.c

# --- БЛОК СТАНДАРТА C++23 ---
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Глобальное определение для sqlite_orm (чтобы действовало и на managers, и на tests)
add_compile_definitions(SQLITE_ORM_OPTIONAL_SUPPORTED)

# Подключаем папку с менеджерами
add_subdirectory(managers)

# Создаем исполняемый файл (менеджеры убрали отсюда, теперь они подключаются как библиотека)
add_executable(tests tests.cpp sqlite3.c "menu/menu.cpp")

# Прилинковываем библиотеку managers к исполняемому файлу tests
target_link_libraries(tests PRIVATE managers)

# --- НАСТРОЙКИ КОМПИЛЯТОРА И СВОЙСТВ ФАЙЛОВ ---
if(MSVC)
    target_compile_options(tests PRIVATE /permissive-)
endif()

set_source_files_properties(sqlite3.c PROPERTIES LANGUAGE C)
set_source_files_properties(tests.cpp PROPERTIES LANGUAGE CXX)

target_include_directories(tests PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/structures
    ${CMAKE_CURRENT_SOURCE_DIR}/database
)
