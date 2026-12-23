cmake_minimum_required(VERSION 4.3.0)

project(NotificationCat)

# Check that apiserver is installed
find_library(APISERVER_LIB apiserver REQUIRED)
find_path(APISERVER_HPP api/api.hpp REQUIRED)

# Check that httplib is installed
find_path(HTTPLIB_H httplib.h REQUIRED)

# Find nlohmann JSON
find_package(nlohmann_json 3.12.0 REQUIRED)

# Find OpenSSL
find_package(OpenSSL REQUIRED)

add_executable(NotificationCat src/main.cpp)

target_sources(NotificationCat PRIVATE
  src/endpoints/push_notification.cpp
  src/server.cpp
)

target_link_libraries(NotificationCat PUBLIC apiserver)
target_include_directories(NotificationCat PUBLIC
  include
)

target_link_libraries(NotificationCat PRIVATE
  nlohmann_json::nlohmann_json
  OpenSSL::SSL
  OpenSSL::Crypto
)


#
# Tests
#
project(test)
add_executable(test test/test.cpp)
target_include_directories(test PRIVATE include)
