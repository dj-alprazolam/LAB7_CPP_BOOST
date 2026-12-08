cmake_minimum_required(VERSION 3.10)
project(bayan VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS filesystem program_options)

add_executable(bayan main.cpp scanner.cpp duplicates.cpp hash.cpp)
target_link_libraries(bayan PRIVATE Boost::filesystem Boost::program_options)

install(TARGETS bayan RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_CONTACT "student")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
include(CPack)
