
cmake_minimum_required(VERSION 3.16)

project(BananaChess VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(BananaChess
    src/main.cpp
    src/board.cpp
    src/movegen.cpp
    src/engine.cpp
)

if(EMSCRIPTEN)
    set_target_properties(BananaChess PROPERTIES
        OUTPUT_NAME "banana"
        SUFFIX ".js"
    )

    target_link_options(BananaChess PRIVATE
        "-O3"
        "-sWASM=1"
        "-sMODULARIZE=1"
        "-sEXPORT_NAME=createBananaChess"
        "-sENVIRONMENT=web,worker"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sEXPORTED_FUNCTIONS=['_main','_banana_best_move']"
        "-sEXPORTED_RUNTIME_METHODS=['ccall']"
    )
else()
    target_compile_options(BananaChess PRIVATE -O2)
endif()

