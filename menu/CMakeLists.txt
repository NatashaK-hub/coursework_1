add_library(menu
    menu.cpp
    menu.hpp
)

# Открываем доступ к заголовочным файлам самой папки menu, корню проекта (time_utils) и папке managers
target_include_directories(menu PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)

# Связываем menu с библиотекой managers (PUBLIC автоматически передаст пути к structures и database)
target_link_libraries(menu PUBLIC managers)
