cmake_minimum_required(VERSION 3.20)
project(coursework_1)

# --- БЛОК СТАНДАРТА C++20 ---
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # Отключает нестандартные расширения компилятора

# Создаем исполняемый файл
add_executable(tests tests.cpp sqlite3.c)

# --- ГЛАВНОЕ ИСПРАВЛЕНИЕ ДЛЯ VISUAL STUDIO ---
# Этот блок принудительно заставляет MSVC включить честный стандарт C++20
if(MSVC)
    target_compile_options(tests PRIVATE 
        /std:c++20     # Жестко включаем C++20 для тестов
        /permissive-   # Включает строгую проверку соответствия стандарту (критично для IntelliSense)
    )
endif()

# Оставшаяся часть вашего CMakeLists...
add_compile_definitions(SQLITE_ORM_OPTIONAL_SUPPORTED)
set_source_files_properties(sqlite3.c PROPERTIES LANGUAGE C)
set_source_files_properties(tests.cpp PROPERTIES LANGUAGE CXX)

target_include_directories(tests PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/structures
    ${CMAKE_CURRENT_SOURCE_DIR}/database
)
