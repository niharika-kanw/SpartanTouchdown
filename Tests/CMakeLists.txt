project(Tests)

# Define test source files
#set(TEST_FILES
#    EmptyTest.cpp
#    FootBallTest.cpp
#    gtest_main.cpp
#)

# Get Google Tests
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG main
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Include Google Test directories
include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})

set(TEST_FILES
        EmptyTest.cpp
        FootBallTest.cpp
        LevelLoaderTest.cpp
        ScoreTest.cpp
        TimerTest.cpp
        CollisionTest.cpp
        gtest_main.cpp
        GoalPostTest.cpp
        SpartyTest.cpp
        EnemyTest.cpp
)


# adding the Tests_run target
add_executable(Tests_run ${TEST_FILES})

# linking Tests_run with library which will be tested and wxWidgets
target_link_libraries(Tests_run ${APPLICATION_LIBRARY} ${wxWidgets_LIBRARIES} )

# linking Tests_run with the Google Test libraries
target_link_libraries(Tests_run gtest)

target_precompile_headers(Tests_run PRIVATE ../${APPLICATION_LIBRARY}/pch.h)

# Test-only compile definition to enable private accessors for assertions
target_compile_definitions(Tests_run PRIVATE UNIT_TESTS)
