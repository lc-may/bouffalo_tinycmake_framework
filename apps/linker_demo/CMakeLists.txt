# ============================================================================
# apps/linker_demo/CMakeLists.txt - linker_demo application entry point
# ============================================================================

cmake_minimum_required(VERSION 3.15)

if(NOT DEFINED MY_SDK_BASE)
    set(MY_SDK_BASE ${CMAKE_CURRENT_SOURCE_DIR}/../..)
endif()

include(${MY_SDK_BASE}/cmake/MySDKConfig.cmake)

# Add local include directory for linker_sections.h
sdk_add_global_include_directories(${CMAKE_CURRENT_SOURCE_DIR})

sdk_set_main_file(main.c)

my_project(linker_demo)

# Link against libdl for dladdr(), dl_iterate_phdr()
target_link_libraries(linker_demo PRIVATE ${CMAKE_DL_LIBS})
