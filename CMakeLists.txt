cmake_minimum_required(VERSION 3.16)
project(PositronIronSpectrometer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Geant4 (UI + Vis + Analysis live inside Geant4)
find_package(Geant4 REQUIRED ui_all vis_all)
include(${Geant4_USE_FILE})

include_directories(${PROJECT_SOURCE_DIR}/include)

set(SOURCES
  src/main.cc
  src/DetectorConstruction.cc
  src/PrimaryGeneratorAction.cc
  src/PrimaryGeneratorMessenger.cc
  src/GlobalSettings.cc
  src/Actions.cc
  src/SiSD.cc
  src/UserData.cc
)

add_executable(sim ${SOURCES})
target_link_libraries(sim ${Geant4_LIBRARIES})

install(TARGETS sim DESTINATION bin)
