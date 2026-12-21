
cmake_minimum_required(VERSION 3.15)

project(AlgoRhythm)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(AlgoRhythm
    main.cpp
    playlist.cpp
    SongBST.cpp
    stack.cpp
    PlaybackHistory.cpp
)
