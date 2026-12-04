file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

list(REMOVE_ITEM SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
add_library(masquerade_core STATIC ${SRC_FILES})
target_include_directories(masquerade_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(masquerade main.cpp)
target_link_libraries(masquerade PRIVATE masquerade_core)
