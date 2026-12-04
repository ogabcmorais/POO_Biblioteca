cmake_minimum_required(VERSION 3.16)
project(biblioteca VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PORTAO_DE_AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

add_library(biblioteca
    src/item_acervo.cpp
    src/livro.cpp
    src/revista.cpp
    src/tese.cpp
    src/erros.cpp
    src/catalogacao.cpp)
target_include_directories(biblioteca PUBLIC include)
target_compile_options(biblioteca PRIVATE ${PORTAO_DE_AVISOS})

add_executable(biblioteca_demo src/main.cpp)
target_link_libraries(biblioteca_demo PRIVATE biblioteca)
# O template AcervoDe<T> e o contador CRTP vivem so em cabecalhos e sao
# instanciados no main: o portao vale tambem para ele, senao o template escaparia dos avisos.

target_compile_options(biblioteca_demo PRIVATE ${PORTAO_DE_AVISOS})
