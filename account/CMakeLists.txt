add_library(account account.cpp account.hpp)
target_include_directories(account PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(account PUBLIC person)