cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Still can't decide whether to call it "dpreader" or "dploader".
project(dploader)

add_library(hashlib thirdparty/src/hashlib/hl_md5.cpp)
target_include_directories(hashlib PUBLIC thirdparty/include)

add_executable(dploader main.cpp)
target_include_directories(dploader PUBLIC include thirdparty/include submodules/mclevel)