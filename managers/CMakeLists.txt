add_library(managers
    debit_manager.cpp
    debit_manager.hpp
    deposit_manager.cpp 
    deposit_manager.hpp 
    user_manager.cpp 
    user_manager.hpp)

### список поиска компилятора 
target_include_directories(managers PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/structures
    ${CMAKE_SOURCE_DIR}/database
)