cmake_minimum_required(VERSION 3.15)
project(bayan VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(POLICY CMP0167)
  cmake_policy(SET CMP0167 NEW)
endif()

if(POLICY CMP0091)
  cmake_policy(SET CMP0091 NEW)
endif()

find_package(Boost REQUIRED COMPONENTS filesystem program_options regex)

add_executable(bayan main.cpp scanner.cpp duplicates.cpp hash.cpp)

target_link_libraries(bayan PRIVATE
  Boost::filesystem
  Boost::program_options
  Boost::regex
)

install(TARGETS bayan RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_CONTACT "student")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
include(CPack)