add_executable(tst_player_state_machine
  tst_player_state_machine.cpp
)

set_target_properties(tst_player_state_machine PROPERTIES WIN32_EXECUTABLE FALSE)

target_link_libraries(tst_player_state_machine PRIVATE
  flux_core
  Qt5::Test
)

add_test(NAME tst_player_state_machine COMMAND tst_player_state_machine)

add_executable(tst_subtitle_matcher
  tst_subtitle_matcher.cpp
)

set_target_properties(tst_subtitle_matcher PROPERTIES WIN32_EXECUTABLE FALSE)

target_link_libraries(tst_subtitle_matcher PRIVATE
  flux_core
  Qt5::Test
)

add_test(NAME tst_subtitle_matcher COMMAND tst_subtitle_matcher)

add_executable(tst_video_sink_selector
  tst_video_sink_selector.cpp
)

set_target_properties(tst_video_sink_selector PROPERTIES WIN32_EXECUTABLE FALSE)

target_link_libraries(tst_video_sink_selector PRIVATE
  flux_core
  Qt5::Test
)

add_test(NAME tst_video_sink_selector COMMAND tst_video_sink_selector)

add_executable(tst_fake_player_engine
  tst_fake_player_engine.cpp
)

set_target_properties(tst_fake_player_engine PROPERTIES WIN32_EXECUTABLE FALSE)

target_link_libraries(tst_fake_player_engine PRIVATE
  flux_core
  Qt5::Test
)

add_test(NAME tst_fake_player_engine COMMAND tst_fake_player_engine)

add_executable(tst_main_window
  tst_main_window.cpp
  ${CMAKE_SOURCE_DIR}/src/ui/MainWindow.cpp
  ${CMAKE_SOURCE_DIR}/src/ui/ControlBar.cpp
  ${CMAKE_SOURCE_DIR}/src/ui/VideoWidget.cpp
)

set_target_properties(tst_main_window PROPERTIES WIN32_EXECUTABLE FALSE)

target_include_directories(tst_main_window PRIVATE
  ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(tst_main_window PRIVATE
  flux_core
  Qt5::Widgets
  Qt5::Test
)

add_test(NAME tst_main_window COMMAND tst_main_window)
