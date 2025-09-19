cmake_minimum_required(VERSION 3.23)
project(Ex4)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(Ex4
        Activation.cpp
        Activation.h
        Dense.cpp
        Dense.h
        Matrix.cpp
        Matrix.h
        MlpNetwork.cpp
        MlpNetwork.h
#        main.cpp
#        main_tests.cpp
        Tests/oh_tests_exceptions.cpp
#        oh_tests_const.cpp
        )
