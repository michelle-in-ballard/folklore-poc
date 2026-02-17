cmake_minimum_required(VERSION 3.22)

set(PACKAGE_NAME folklorescript-folklore-device-settings-manager-lib-1)
set(VERSION_MAJOR 1)

project(${PACKAGE_NAME}
        VERSION 1.0
        LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(NOT_KNBUILD "Not building with Folklore Native" OFF)

set(HEADERS
  folklore/turbo-modules/FolkloreScriptDeviceSettings.h
)
set(SOURCES
    folklore/turbo-modules/FolkloreScriptDeviceSettings.cpp
    folklore/AutoLinkInit.cpp
)

find_package(Apmf REQUIRED)
find_package(Folklore REQUIRED)
find_package(turbomoduleAPI CONFIG REQUIRED)

folklore_add_idl_import_library(
  idl_pkg
  PACKAGES
  com.amazon.apmf
  com.amazon.folklore.device.settings
)

folklore_add_library(${PROJECT_NAME} SHARED ${HEADERS} ${SOURCES})

set(LIBRARIES turbomoduleAPI::turbomoduleAPI)
target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBRARIES} idl_pkg)

set_target_properties(${PROJECT_NAME} PROPERTIES
  SOVERSION ${VERSION_MAJOR}
)

install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
