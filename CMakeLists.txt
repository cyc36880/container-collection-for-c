cmake_minimum_required(VERSION 3.16)
project(container_collection_c LANGUAGES C)

add_library(cc_objects OBJECT
    src/src/cc_array.c
    src/src/cc_array_chain.c
    src/src/cc_array_sort.c
    src/src/cc_array_stack.c
    src/src/cc_binary.c
    src/src/cc_common.c
    src/src/cc_hash_map.c
    src/src/cc_list.c
    src/src/cc_list_map.c
    src/src/cc_list_queue.c
    src/src/cc_list_stack.c
    src/src/cc_mem.c
    src/src/cc_ring.c
    src/src/cc_string_builder.c
)
target_compile_features(cc_objects PUBLIC c_std_99)
set_target_properties(cc_objects PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
add_library(cc STATIC $<TARGET_OBJECTS:cc_objects>)
add_library(cc::cc ALIAS cc)
target_compile_features(cc PUBLIC c_std_99)
target_include_directories(cc PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/src/inc")

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(CC_CONFIG_DIR "" CACHE PATH "Directory containing cc_conf.h")
    if(CC_CONFIG_DIR)
        target_include_directories(cc_objects PRIVATE "${CC_CONFIG_DIR}")
        target_compile_definitions(cc_objects PRIVATE CC_CONFIG_HEADER="cc_conf.h")
    endif()
endif()
