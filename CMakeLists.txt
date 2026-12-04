cmake_minimum_required(VERSION 4.0)
project("masquerade"
    DESCRIPTION "Chess engine prototype"
    LANGUAGES CXX
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/lib")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(code)

include(CTest)
if(BUILD_TESTING)
    add_executable(masquerade_tests tests/regression.cpp)
    target_link_libraries(masquerade_tests PRIVATE masquerade_core)
    add_test(NAME masquerade_regression COMMAND masquerade_tests)
    add_test(NAME masquerade_uci_transcript COMMAND "${CMAKE_COMMAND}"
        "-DENGINE=$<TARGET_FILE:masquerade>" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/uci_transcript.cmake")
endif()
