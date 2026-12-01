cmake_minimum_required(VERSION 3.16)

project(libKuwagata LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(libKuwagataSource "${CMAKE_CURRENT_SOURCE_DIR}/src")

file(GLOB_RECURSE libKuwaSource "${libKuwagataSource}/*.cpp")
file(GLOB_RECURSE TestsSource "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp"  "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

add_library(libKuwagata SHARED ${libKuwaSource} )

set_target_properties(libKuwagata PROPERTIES
    OUTPUT_NAME "Kuwagata"
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(libKuwagata
    PUBLIC
        "${libKuwagataSource}"
        "${libKuwagataSource}/lib/jsonformatter/include"
)

target_compile_features(libKuwagata PUBLIC cxx_std_20)

target_compile_definitions(libKuwagata PRIVATE libKuwagataExports)

if (NOT MSVC)
    target_compile_definitions(libKuwagata PRIVATE "__declspec(x)=")
endif()

add_executable(libKuwagataTests ${TestsSource})

target_include_directories(libKuwagataTests
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/tests"
        "${libKuwagataSource}"
        "${libKuwagataSource}/lib/jsonformatter/include"
)

target_link_libraries(libKuwagataTests PRIVATE libKuwagata)

target_compile_features(libKuwagataTests PRIVATE cxx_std_20)

add_custom_command(TARGET libKuwagataTests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:libKuwagata>"
            "$<TARGET_FILE_DIR:libKuwagataTests>"
)
