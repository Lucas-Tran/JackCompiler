cmake_minimum_required(VERSION 4.3)
project(Compiler)

set(CMAKE_CXX_STANDARD 20)

add_executable(Compiler main.cpp assembler.cpp
        virtual_machine.cpp
        jack_tokenizer.h
        jack_tokenizer.cpp
        compilation_engine.h
        compilation_engine.cpp)
