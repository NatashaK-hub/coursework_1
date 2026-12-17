cmake_minimum_required(VERSION 3.20)
project(coursework_1 LANGUAGES C CXX)

# --- БЛОК СТАНДАРТА C++23 ---
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Глобальное определение для sqlite_orm (действует на весь проект и тесты)
add_compile_definitions(SQLITE_ORM_OPTIONAL_SUPPORTED)

# Подключаем вложенные модули
add_subdirectory(managers)
add_subdirectory(menu)
add_subdirectory(tests)

# 1. Главное приложение
add_executable(main main.cpp sqlite3.c)
target_link_libraries(main PRIVATE managers menu)

if(MSVC)
    target_compile_options(main PRIVATE /permissive-)
endif()

set_source_files_properties(sqlite3.c PROPERTIES LANGUAGE C)
set_source_files_properties(main.cpp PROPERTIES LANGUAGE CXX)

target_include_directories(main PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/structures
    ${CMAKE_CURRENT_SOURCE_DIR}/database
)
