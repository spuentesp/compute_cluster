cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# paquete de hilos para sistema
find_package(Threads REQUIRED)

include_directories(include)

#ejecutable del master
add_executable(master src/master.cpp)
target_link_libraries(master Threads::Threads)

#ejecutable del worker
add_executable(worker src/worker.cpp)
target_link_libraries(master Threads::Threads)

