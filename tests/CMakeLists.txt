set (TEST_SOURCES
    get_by_id.cpp
    get_by_name.cpp
    get_by_method.cpp
    set_by_id.cpp
    set_by_name.cpp
    set_by_method.cpp
    name.cpp
    size.cpp
)

create_test_sourcelist (COMMON_TESTS common_test.cpp ${TEST_SOURCES})

add_executable (common_test ${COMMON_TESTS})

target_include_directories(common_test PRIVATE ${PROJECT_SOURCE_DIR}/include/)

foreach (TEST ${TEST_SOURCES})
  get_filename_component (TEST_NAME ${TEST} NAME_WE)
  add_test (NAME ${TEST_NAME} COMMAND common_test ${TEST_NAME})
endforeach ()
