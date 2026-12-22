set(target ${MP2_LIBRARY})

# All data structures and the sorting algorithm are templates, so the library
# is header-only. CMake still exports one named target to its consumers.
add_library(${target} INTERFACE)
target_include_directories(${target} INTERFACE "${MP2_INCLUDES}")
target_compile_features(${target} INTERFACE cxx_std_17)

if(MSVC)
  target_compile_options(${target} INTERFACE /utf-8 /W4 /permissive-)
else()
  target_compile_options(${target} INTERFACE -Wall -Wextra -Wpedantic)
endif()

file(GLOB hdrs CONFIGURE_DEPENDS "*.h*")
add_custom_target(${target}_headers SOURCES ${hdrs})
