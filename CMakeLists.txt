cmake_minimum_required(VERSION 3.15)
project(Bank_Management_System_With_Users)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bank_management_with_users main.cpp)

foreach(DATA_FILE Clients.txt Users.txt)
    configure_file(${DATA_FILE} ${DATA_FILE} COPYONLY)
endforeach()
