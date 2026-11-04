cmake_minimum_required(VERSION 3.20)
project(coursework_1)

# --- БЛОК СТАНДАРТА C++23 ---
set(CMAKE_CXX_STANDARD 23) # CMake сам подставит /std:c++23 для вашей Visual Studio 2022
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) 

# Создаем исполняемый файл
add_executable(tests tests.cpp sqlite3.c)

# --- ИСПРАВЛЕНИЕ ДЛЯ СТРОГОГО СООТВЕТСТВИЯ СТАНДАРТУ ---
# Флаг стандарта убран, оставлен только /permissive- для правильной работы IntelliSense
if(MSVC)
    target_compile_options(tests PRIVATE 
        /permissive-   # Включает строгую проверку соответствия стандарту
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
