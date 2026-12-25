cmake_minimum_required(VERSION 3.20)
project(HolidayBot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Network System REQUIRED)

add_executable(HolidayBot
    main.cpp
    Fetcher.cpp
    Parser.cpp
    BotFacade.cpp
)

target_link_libraries(HolidayBot PRIVATE SFML::Network SFML::System)

if(MSVC)
    target_compile_options(HolidayBot PRIVATE /utf-8)
endif()
