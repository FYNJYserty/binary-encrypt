cmake_minimum_required(VERSION 3.16)

project(binary-encrypt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(binary-encrypt main.cpp
    config.h
    config.cpp
    file_utils.h
    file_utils.cpp
    modes.h
    modes.cpp
    README.md)

include(GNUInstallDirs)
install(TARGETS binary-encrypt
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
