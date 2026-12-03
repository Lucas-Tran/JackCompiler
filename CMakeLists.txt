cmake_minimum_required(VERSION 4.3)
project(Compiler)

set(CMAKE_CXX_STANDARD 20)

add_executable(JackCompiler main.cpp assembler.cpp
        virtual_machine.cpp
        jack_tokenizer.h
        jack_tokenizer.cpp
        compilation_engine.h
        compilation_engine.cpp
        symbol_table.cpp
        symbol_table.h
        vm_writer.cpp
        vm_writer.h
        parser.cpp
        parser.h
        code_writer.cpp
        code_writer.h)
