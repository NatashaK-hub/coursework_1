add_executable(unit_tests
    unit_tests.cpp
    doctest.h
    ${CMAKE_SOURCE_DIR}/sqlite3.c
)

# Настраиваем язык C для sqlite3.c и строгий стандарт для MSVC
set_source_files_properties(${CMAKE_SOURCE_DIR}/sqlite3.c PROPERTIES LANGUAGE C)
if(MSVC)
    target_compile_options(unit_tests PRIVATE /permissive-)
endif()

# Подключаем библиотеку менеджеров (пути к database, structures и security подтянутся сами)
target_link_libraries(unit_tests PRIVATE managers)
