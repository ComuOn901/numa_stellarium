set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Test REQUIRED)

add_executable(testNUMASiderealSnapshot
    testNUMASiderealSnapshot.cpp
)
target_link_libraries(testNUMASiderealSnapshot
    Qt${QT_VERSION_MAJOR}::Test
    NUMASiderealSnapshot-static
    stelMain
)
add_test(testNUMASiderealSnapshot testNUMASiderealSnapshot)
set_target_properties(testNUMASiderealSnapshot PROPERTIES
    FOLDER "plugins/NUMASiderealSnapshot/src/test"
)
