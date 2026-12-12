cmake_minimum_required(VERSION 3.16)
project(MangaManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


list(APPEND CMAKE_PREFIX_PATH "C:/msys64/ucrt64")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)
find_package(nlohmann_json REQUIRED)

add_executable(MangaManager
    main.cpp
    apli.cpp
    bibli.cpp
    manga.cpp
    media_manager.cpp
)

target_link_libraries(MangaManager PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    nlohmann_json::nlohmann_json
)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/mangas.json ${CMAKE_CURRENT_BINARY_DIR}/mangas.json COPYONLY)
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})


