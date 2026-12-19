#----------------------------------------------------------------------------
# Setup the project
cmake_minimum_required(VERSION 3.16...3.21)
project(example)

#----------------------------------------------------------------------------
# Find Geant4 package, activating all available UI and Vis drivers by default
# You can set WITH_GEANT4_UIVIS to OFF via the command line or ccmake/cmake-gui
# to build a batch mode only executable
#
option(WITH_GEANT4_UIVIS "Build example with Geant4 UI and Vis drivers" ON)
if(WITH_GEANT4_UIVIS)
  find_package(Geant4 REQUIRED ui_all vis_all)
else()
  find_package(Geant4 REQUIRED)
endif()
find_package(PNG 1.6 REQUIRED)

#----------------------------------------------------------------------------
# Setup Geant4 include directories and compile definitions
#
include(${Geant4_USE_FILE})

#----------------------------------------------------------------------------
# Copy all scripts to the build directory, i.e. the directory in which we
# build example. This is so that we can run the executable directly because it
# relies on these scripts being in the current working directory.
#
set(TESTexample_SCRIPTS
  init_invis.mac
  init_vis.mac
  show_detector.mac
  vis.mac
  run.mac
  )

foreach(_script ${TESTexample_SCRIPTS})
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    ${PROJECT_BINARY_DIR}/${_script}
    COPYONLY
    )
endforeach()

configure_file(docs/speaki-3.png docs/speaki-3.png COPYONLY)
configure_file(docs/speaki-3.matrix docs/speaki-3.matrix COPYONLY)
configure_file(docs/speaki-3.png docs/pump-1.png COPYONLY)

#----------------------------------------------------------------------------
# Add the executable, and link it to the Geant4 libraries
#
# Locate sources and headers for this project
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Add the executable, and link it to the Geant4 libraries
#
add_executable(example example.cc ${sources} ${headers})
target_include_directories(example PRIVATE include)
target_compile_definitions(example PRIVATE TEM_TARGET_DATA_DIR="${PROJECT_BINARY_DIR}/docs")
target_link_libraries(example PRIVATE ${Geant4_LIBRARIES} PNG::PNG)
