cmake_minimum_required(VERSION 3.6)
project(ctr_native_android C)

if(NOT TARGET SDL3::SDL3)
    find_package(SDL3 CONFIG REQUIRED)
endif()

add_library(main SHARED main.c)
target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_definitions(main PRIVATE
    CTR_NATIVE
    CTR_INTERNAL
    CTR_NATIVE_VERSION=\"android-test\"
    CTR_NATIVE_BUILD_ID=\"android-test\")
target_compile_options(main PRIVATE -w)
target_link_libraries(main PRIVATE SDL3::SDL3 GLESv3 log android)
