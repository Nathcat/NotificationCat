cmake_minimum_required(VERSION 4.3.0)

project(NotificationCat)

# Check that apiserver is installed
find_path(APISERVER_LIB libapiserver.a)
find_path(APISERVER_HPP api.hpp)

# Check that httplib is installed
find_path(HTTPLIB_H httplib.h)

add_executable(NotificationCat src/main.cpp)

target_link_libraries(NotificationCat PUBLIC apiserver)
target_include_directories(NotificationCat PUBLIC
  include
)
