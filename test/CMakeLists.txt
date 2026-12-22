set(target ${MP2_TESTS})

file(GLOB hdrs CONFIGURE_DEPENDS "*.h*")
file(GLOB srcs CONFIGURE_DEPENDS "*.c*")

add_executable(${target} ${srcs} ${hdrs})
target_link_libraries(${target} PRIVATE GTest::gtest ${MP2_LIBRARY})
add_test(NAME ${target} COMMAND ${target})
