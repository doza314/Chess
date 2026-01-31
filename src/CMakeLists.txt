cmake_minimum_required(VERSION 3.23)

project(chess CXX)
add_executable(chess button.cpp chess.cpp functions.cpp game.cpp menu.cpp network.cpp piece.cpp)

#linking 
target_link_libraries(chess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../external/lib/libsfml-graphics.2.6.2.dylib)
target_link_libraries(chess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../external/lib/libsfml-window.2.6.2.dylib)
target_link_libraries(chess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../external/lib/libsfml-system.2.6.2.dylib)
target_link_libraries(chess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../external/lib/libsfml-network.2.6.2.dylib)

#include headers
target_include_directories(chess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../external/include/)
target_include_directories(chess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include/)