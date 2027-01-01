include_directories(.)
link_directories(${CMAKE_BINARY_DIR}/src)

set(NUMASiderealSnapshot_SRCS
    NUMASiderealSnapshot.hpp
    NUMASiderealSnapshot.cpp
)

add_library(NUMASiderealSnapshot-static STATIC ${NUMASiderealSnapshot_SRCS})
set_target_properties(NUMASiderealSnapshot-static PROPERTIES OUTPUT_NAME "NUMASiderealSnapshot")
target_link_libraries(NUMASiderealSnapshot-static Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui)
set_target_properties(NUMASiderealSnapshot-static PROPERTIES COMPILE_FLAGS "-DQT_STATICPLUGIN")
add_dependencies(AllStaticPlugins NUMASiderealSnapshot-static)
set_target_properties(NUMASiderealSnapshot-static PROPERTIES FOLDER "plugins/NUMASiderealSnapshot")

if(ENABLE_TESTING)
    add_subdirectory(test)
endif()
