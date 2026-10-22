cmake_minimum_required(VERSION 3.20)

project(coursework_1)

# Включение папок для визуального порядка в Solution Explorer (Visual Studio)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_property(GLOBAL PROPERTY PREDEFINED_TARGETS_FOLDER "cmake")

# пути вывода бинарников
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/bin.dbg")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/bin.rel")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_CURRENT_SOURCE_DIR}/bin.relwithdbg")

# Стандарт C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключение подпроектов
add_subdirectory(person)
add_subdirectory(account)

#для поддержки std::optional
add_compile_definitions(SQLITE_ORM_OPTIONAL_SUPPORTED)

add_executable(tests tests.cpp sqlite3.c)

# Явно разделяем языки для файлов
set_source_files_properties(sqlite3.c PROPERTIES LANGUAGE C)
set_source_files_properties(tests.cpp PROPERTIES LANGUAGE CXX)

# Явно задаем стандарт C++20 конкретно для таргета tests
set_target_properties(tests PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

# Передаем макрос поддержки std::optional конкретно для tests
target_compile_definitions(tests PRIVATE SQLITE_ORM_OPTIONAL_SUPPORTED)

target_link_libraries(tests PRIVATE account)
target_include_directories(tests PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/structures
    ${CMAKE_CURRENT_SOURCE_DIR}/database
)