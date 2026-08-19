include(${CMAKE_SOURCE_DIR}/cmake/FindGStreamer.cmake)
flux_find_gstreamer()

add_library(flux_core STATIC
  player/PlayerStateMachine.cpp
  player/VideoSinkSelector.cpp
  player/PlayerEngine.cpp
  player/FakePlayerEngine.cpp
  util/SubtitleMatcher.cpp
)

target_include_directories(flux_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(flux_core PUBLIC
  Qt5::Core
)

add_executable(Flux
  main.cpp
  app/Application.cpp
  ui/MainWindow.cpp
  ui/ControlBar.cpp
  ui/VideoWidget.cpp
  player/gst/GstPlaybinBackend.cpp
)

target_include_directories(Flux PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${GSTREAMER_INCLUDE_DIRS}
)

target_link_directories(Flux PRIVATE ${GSTREAMER_LIBRARY_DIRS})

target_link_libraries(Flux PRIVATE
  flux_core
  Qt5::Core
  Qt5::Gui
  Qt5::Widgets
  ${GSTREAMER_LIBRARIES}
)
