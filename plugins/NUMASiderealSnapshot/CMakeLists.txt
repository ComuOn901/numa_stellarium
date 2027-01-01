set(NUMASIDEREALSNAPSHOT_VERSION "0.1.0")
add_subdirectory(src)

if(APPLE)
    set(CMAKE_INSTALL_PREFIX "$ENV{HOME}/Library/Application Support/Stellarium")
else()
    set(CMAKE_INSTALL_PREFIX "$ENV{HOME}/.stellarium")
endif()

install(FILES DESTINATION "modules/NUMASiderealSnapshot")
