cmake_minimum_required(VERSION 3.16)
project(pacman-cpp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(pacman
    main.cpp
    Pacman.cpp
    Ghost.cpp
    GhostManager.cpp
    PomocneFunkcije.cpp
    DetekcijaKolizije.cpp
)
target_link_libraries(pacman sfml-graphics sfml-window sfml-system)

# The game loads its sprites and font from the working directory.
foreach(asset Ghost16.png Map16.png Pacman16.png)
    configure_file(${asset} ${CMAKE_CURRENT_BINARY_DIR}/${asset} COPYONLY)
endforeach()

# The font is not part of the repository (see README); copy it if it has been added.
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/INVASION2000.TTF)
    configure_file(INVASION2000.TTF ${CMAKE_CURRENT_BINARY_DIR}/INVASION2000.TTF COPYONLY)
else()
    message(WARNING "INVASION2000.TTF not found - text will not be shown (see README)")
endif()
