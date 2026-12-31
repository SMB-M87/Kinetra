cmake_minimum_required(VERSION 3.16)
project(Kinetra VERSION 0.1.0 LANGUAGES C CXX)

option(KINETRA_BUILD_RUNTIME "Build SDL2/OpenGL runtime" OFF)
if(EMSCRIPTEN)
    set(KINETRA_GLES3 ON)
endif()
option(KINETRA_GLES3 "Draw with OpenGL ES 3.0 instead of OpenGL 3.3 core (the browser's and Android's API)" OFF)
option(KINETRA_TEST_GRAPHICS "Enable graphics tests (requires OpenGL context)" OFF)
option(KINETRA_WARNINGS "Compile Kinetra targets with the extended warning set" OFF)
option(KINETRA_WARNINGS_AS_ERRORS "Treat Kinetra warnings as errors (requires KINETRA_WARNINGS)" OFF)
include(CTest)
include(cmake/KinetraWarnings.cmake)
include(cmake/KinetraIcon.cmake)
include(cmake/KinetraWeb.cmake)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

add_subdirectory(third_party/doctest)
include(cmake/KinetraTesting.cmake)

add_library(kinetra_simulation
    src/simulation/traffic.cpp
    src/simulation/assignment.cpp
    src/simulation/avoidance.cpp
    src/simulation/avoidance_guarantee.cpp
    src/simulation/box_route.cpp
    src/simulation/broad_phase.cpp
    src/simulation/collision_grid.cpp
    src/simulation/contacts.cpp
    src/simulation/distance_field.cpp
    src/simulation/geometry.cpp
    src/simulation/graph.cpp
    src/simulation/grid_areas.cpp
    src/simulation/heading_body.cpp
    src/simulation/occupancy_raster.cpp
    src/simulation/make_way.cpp
    src/simulation/navigation.cpp
    src/simulation/passing.cpp
    src/simulation/passing_coordinator.cpp
    src/simulation/path_smoothing.cpp
    src/simulation/physics.cpp
    src/simulation/progress_windows.cpp
    src/simulation/pursuit_game.cpp
    src/simulation/random.cpp
    src/simulation/reservations.cpp
    src/simulation/roadmap.cpp
    src/simulation/ridge_lines.cpp
    src/simulation/rolling_body.cpp
    src/simulation/rounded_ridge.cpp
    src/simulation/slot_tracking.cpp
    src/simulation/solid3.cpp
    src/simulation/solid_scene.cpp
    src/simulation/point_index.cpp
    src/simulation/clusters.cpp
    src/simulation/spatial_grid.cpp
    src/simulation/stall_detector.cpp
    src/simulation/state.cpp
    src/simulation/priority_steering.cpp
    src/simulation/right_of_way.cpp
    src/simulation/weighted_grid.cpp
    src/simulation/steering.cpp
    src/view/pixel_canvas.cpp
    src/view/sky_light.cpp
    src/view/surface_mesh.cpp
)
add_library(Kinetra::Simulation ALIAS kinetra_simulation)
target_compile_features(kinetra_simulation PUBLIC cxx_std_20)
target_include_directories(kinetra_simulation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
set_target_properties(kinetra_simulation PROPERTIES CXX_EXTENSIONS OFF)

add_library(kinetra_test_artifacts STATIC EXCLUDE_FROM_ALL tests/support/failure_artifacts.cpp)
add_library(Kinetra::TestArtifacts ALIAS kinetra_test_artifacts)
target_include_directories(kinetra_test_artifacts PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
target_link_libraries(kinetra_test_artifacts PUBLIC Kinetra::Simulation kinetra_doctest)
set_target_properties(kinetra_test_artifacts PROPERTIES CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
add_library(kinetra_experiment
    src/experiment/cma_es.cpp
    src/experiment/runner.cpp
    src/experiment/statistics.cpp
)
add_library(Kinetra::Experiment ALIAS kinetra_experiment)
target_compile_features(kinetra_experiment PUBLIC cxx_std_20)
target_include_directories(kinetra_experiment PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(kinetra_experiment PRIVATE Threads::Threads)
set_target_properties(kinetra_experiment PROPERTIES CXX_EXTENSIONS OFF)

add_library(kinetra_control src/control/episodes.cpp src/control/record.cpp src/control/socket.cpp)
add_library(Kinetra::Control ALIAS kinetra_control)
target_link_libraries(kinetra_control PUBLIC Kinetra::Simulation PRIVATE Kinetra::Experiment Kinetra::Network)
set_target_properties(kinetra_control PROPERTIES CXX_EXTENSIONS OFF)

add_library(kinetra_film src/film/gif.cpp)
add_library(Kinetra::Film ALIAS kinetra_film)
target_compile_features(kinetra_film PUBLIC cxx_std_20)
target_include_directories(kinetra_film PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
set_target_properties(kinetra_film PROPERTIES CXX_EXTENSIONS OFF)

add_library(kinetra_network
    src/network/mqtt_broker.cpp
    src/network/mqtt_client.cpp
    src/network/mqtt_memory.cpp
    src/network/mqtt_packet.cpp
    src/network/mqtt_topic.cpp
    src/network/tcp.cpp
)
add_library(Kinetra::Network ALIAS kinetra_network)
target_compile_features(kinetra_network PUBLIC cxx_std_20)
target_include_directories(kinetra_network PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(WIN32)
    target_link_libraries(kinetra_network PRIVATE ws2_32)
endif()
set_target_properties(kinetra_network PROPERTIES CXX_EXTENSIONS OFF)

if(KINETRA_BUILD_RUNTIME)
    if(NOT EMSCRIPTEN)
        find_package(SDL2 2.0.18 REQUIRED)
        find_package(OpenGL REQUIRED)
    endif()
    add_library(kinetra_runtime
        src/runtime/audio.cpp
        src/runtime/batch_renderer.cpp
        src/runtime/effects.cpp
        src/runtime/error_view.cpp
        src/runtime/file_dialog.cpp
        src/runtime/frame_history.cpp
        src/runtime/frame_loop.cpp
        src/runtime/frame_pacer.cpp
        src/runtime/frame_reader.cpp
        src/runtime/frame_ring.cpp
        src/runtime/inspector_view.cpp
        src/runtime/lit_renderer.cpp
        src/runtime/lit_scene.cpp
        src/runtime/mural_textures.cpp
        src/runtime/renderer.cpp
        src/runtime/runtime.cpp
        src/runtime/scene.cpp
        src/runtime/scene_target.cpp
        src/runtime/session.cpp
        src/runtime/shadow_map.cpp
        src/runtime/shader_program.cpp
        src/runtime/solid_renderer.cpp
        src/runtime/surface_shader.cpp
        src/runtime/solids.cpp
        src/runtime/settings_view.cpp
        src/runtime/ui/draw.cpp
        src/runtime/ui/explain_mode.cpp
        src/runtime/ui/grip.cpp
        src/runtime/ui/touch_controls.cpp
        src/runtime/ui/minimap.cpp
        src/runtime/ui/cards.cpp
        src/runtime/ui/end_screen.cpp
        src/runtime/ui/status_strip.cpp
        src/runtime/ui/widgets.cpp
        src/runtime/window.cpp
        src/glad.c)
    add_library(Kinetra::Runtime ALIAS kinetra_runtime)
    target_compile_features(kinetra_runtime PUBLIC cxx_std_20)
    target_include_directories(kinetra_runtime PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_link_libraries(kinetra_runtime PRIVATE SDL2::SDL2 OpenGL::GL ${CMAKE_DL_LIBS})
    if(WIN32)
        target_link_libraries(kinetra_runtime PRIVATE Threads::Threads ole32 uuid)
    endif()
    if(EMSCRIPTEN)
        target_link_libraries(kinetra_runtime INTERFACE SDL2::SDL2 OpenGL::GL)
    endif()
    if(KINETRA_GLES3)
        target_compile_definitions(kinetra_runtime PRIVATE KINETRA_GLES3)
    endif()
    add_library(kinetra_launcher src/runtime/attract.cpp src/runtime/launcher.cpp)
    add_library(Kinetra::Launcher ALIAS kinetra_launcher)
    target_compile_features(kinetra_launcher PUBLIC cxx_std_20)
    target_link_libraries(kinetra_launcher PUBLIC Kinetra::Runtime)
    if(BUILD_TESTING)
        kinetra_add_doctest(kinetra_launcher_tests PREFIX kinetra_launcher
            SOURCES tests/launcher_tests.cpp tests/attract_tests.cpp LIBRARIES Kinetra::Launcher)
        kinetra_add_doctest(kinetra_sound_tests PREFIX kinetra_sound
            SOURCES tests/sound_tests.cpp LIBRARIES Kinetra::Runtime)
        kinetra_add_doctest(kinetra_file_dialog_tests PREFIX kinetra_file_dialog
            SOURCES tests/file_dialog_tests.cpp LIBRARIES Kinetra::Runtime)
        kinetra_add_doctest(kinetra_frame_history_tests PREFIX kinetra_frame_history
            SOURCES tests/frame_history_tests.cpp LIBRARIES Kinetra::Runtime)
        kinetra_add_doctest(kinetra_video_driver_tests PREFIX kinetra_video_driver
            SOURCES tests/video_driver_tests.cpp LIBRARIES Kinetra::Runtime)
        kinetra_add_doctest(kinetra_settings_view_tests PREFIX kinetra_settings_view
            SOURCES tests/settings_view_tests.cpp tests/settings_choice_tests.cpp LIBRARIES Kinetra::Runtime)
        kinetra_add_doctest(kinetra_ui_widgets_tests PREFIX kinetra_ui_widgets
            SOURCES tests/ui_widgets_tests.cpp tests/ui_cards_tests.cpp tests/ui_grip_tests.cpp tests/ui_end_screen_tests.cpp
                    tests/ui_status_strip_tests.cpp LIBRARIES Kinetra::Runtime)
        kinetra_add_doctest(kinetra_ui_explain_tests PREFIX kinetra_ui_explain
            SOURCES tests/ui_explain_tests.cpp tests/ui_scene_tests.cpp
            LIBRARIES Kinetra::Runtime Kinetra::Simulation)
        kinetra_add_doctest(kinetra_ui_touch_controls_tests PREFIX kinetra_ui_touch_controls
            SOURCES tests/ui_touch_controls_tests.cpp LIBRARIES Kinetra::Runtime)
    endif()
    if(BUILD_TESTING)
        add_executable(kinetra_scene_benchmark EXCLUDE_FROM_ALL tests/scene_benchmark.cpp)
        target_link_libraries(kinetra_scene_benchmark PRIVATE Kinetra::Runtime SDL2::SDL2 OpenGL::GL)
        kinetra_web_executable(kinetra_scene_benchmark)
    endif()
    if(EMSCRIPTEN AND BUILD_TESTING)
        add_executable(kinetra_web_smoke tests/web_smoke.cpp)
        target_link_libraries(kinetra_web_smoke PRIVATE Kinetra::Launcher)
        kinetra_web_executable(kinetra_web_smoke)
    endif()
endif()

if(BUILD_TESTING)
    kinetra_add_doctest(kinetra_traffic_tests PREFIX kinetra_traffic
        SOURCES tests/traffic_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_pipeline_tests PREFIX kinetra_pipeline
        SOURCES tests/pipeline_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_diagnostic_record_tests PREFIX kinetra_diagnostic_record
        SOURCES tests/diagnostic_record_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_state_machine_tests PREFIX kinetra_state_machine
        SOURCES tests/state_machine_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_events_tests PREFIX kinetra_events
        SOURCES tests/events_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_log_tests PREFIX kinetra_log
        SOURCES tests/log_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_snapshot_tests PREFIX kinetra_snapshot
        SOURCES tests/snapshot_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_random_tests PREFIX kinetra_random
        SOURCES tests/random_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_state_tests PREFIX kinetra_state
        SOURCES tests/state_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_debug_steer_tests PREFIX kinetra_debug_steer
        SOURCES tests/debug_steer_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_control_tests PREFIX kinetra_control
        SOURCES tests/control_tests.cpp LIBRARIES Kinetra::Control)
    kinetra_add_doctest(kinetra_record_tests PREFIX kinetra_record
        SOURCES tests/record_tests.cpp LIBRARIES Kinetra::Control)
    kinetra_add_doctest(kinetra_episodes_tests PREFIX kinetra_episodes
        SOURCES tests/episodes_tests.cpp LIBRARIES Kinetra::Control)
    kinetra_add_doctest(kinetra_failure_artifacts_tests PREFIX kinetra_failure_artifacts
        SOURCES tests/failure_artifacts_tests.cpp LIBRARIES Kinetra::TestArtifacts)
    kinetra_add_doctest(kinetra_route_follower_tests PREFIX kinetra_route_follower
        SOURCES tests/route_follower_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_path_smoothing_tests PREFIX kinetra_path_smoothing
        SOURCES tests/path_smoothing_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_broad_phase_tests PREFIX kinetra_broad_phase
        SOURCES tests/broad_phase_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_point_index_tests PREFIX kinetra_point_index
        SOURCES tests/point_index_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_clusters_tests PREFIX kinetra_clusters
        SOURCES tests/clusters_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_cell_grid_tests PREFIX kinetra_cell_grid
        SOURCES tests/cell_grid_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_dead_end_tests PREFIX kinetra_dead_end
        SOURCES tests/dead_end_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_schedule_tests PREFIX kinetra_schedule
        SOURCES tests/schedule_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_flocking_tests PREFIX kinetra_flocking
        SOURCES tests/flocking_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_heading_body_tests PREFIX kinetra_heading_body
        SOURCES tests/heading_body_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_box_move_tests PREFIX kinetra_box_moves
        SOURCES tests/box_move_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_box_route_tests PREFIX kinetra_box_route
        SOURCES tests/box_route_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_chunk_cache_tests PREFIX kinetra_chunk_cache
        SOURCES tests/chunk_cache_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_undo_history_tests PREFIX kinetra_undo_history
        SOURCES tests/undo_history_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_presentation_tests PREFIX kinetra_presentation
        SOURCES tests/presentation_tests.cpp tests/slowdown_tests.cpp tests/pixel_canvas_tests.cpp
        LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_ui_layout_tests PREFIX kinetra_ui_layout
        SOURCES tests/ui_layout_tests.cpp tests/ui_tree_rows_tests.cpp tests/color_vision_tests.cpp
        LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_motion_tests PREFIX kinetra_motion
        SOURCES tests/motion_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_particles_tests PREFIX kinetra_particles
        SOURCES tests/particles_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_layer_set_tests PREFIX kinetra_layer_set
        SOURCES tests/layer_set_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_label_stack_tests PREFIX kinetra_label_stack
        SOURCES tests/label_stack_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_edge_mark_tests PREFIX kinetra_edge_mark
        SOURCES tests/edge_mark_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_scene_camera_tests PREFIX kinetra_scene_camera
        SOURCES tests/scene_camera_tests.cpp tests/solid_picker_tests.cpp
        LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_view_switch_tests PREFIX kinetra_view_switch
        SOURCES tests/view_switch_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_eye_camera_tests PREFIX kinetra_eye_camera
        SOURCES tests/eye_camera_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_camera_rig_tests PREFIX kinetra_camera_rig
        SOURCES tests/camera_rig_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_mesh_tests PREFIX kinetra_mesh
        SOURCES tests/mesh_tests.cpp LIBRARIES Kinetra::Simulation)
    add_test(NAME kinetra_label_stack:empty_filter_fails
        COMMAND kinetra_label_stack_tests "--test-case=no case has this name")
    set_tests_properties(kinetra_label_stack:empty_filter_fails
        PROPERTIES WILL_FAIL TRUE LABELS unit)
    if(NOT EMSCRIPTEN)
        add_executable(kinetra_doctest_guard_tests tests/doctest_guard_tests.cpp)
        target_link_libraries(kinetra_doctest_guard_tests PRIVATE kinetra_doctest_main)
        doctest_discover_tests(kinetra_doctest_guard_tests TEST_PREFIX "kinetra_doctest_guard:"
            PROPERTIES WILL_FAIL TRUE LABELS unit)
    endif()
    add_test(NAME kinetra_label_stack:empty_filter_names_the_cause
        COMMAND kinetra_label_stack_tests "--test-case=no case has this name")
    set_tests_properties(kinetra_label_stack:empty_filter_names_the_cause PROPERTIES
        PASS_REGULAR_EXPRESSION "no test case passes the filters"
        LABELS unit)
    add_test(NAME kinetra_label_stack:exclude_all_fails
        COMMAND kinetra_label_stack_tests "--test-case-exclude=*")
    set_tests_properties(kinetra_label_stack:exclude_all_fails
        PROPERTIES WILL_FAIL TRUE LABELS unit)
    add_test(NAME kinetra_label_stack:empty_filter_fails_under_junit
        COMMAND kinetra_label_stack_tests --reporters=junit "--test-case=no case has this name")
    set_tests_properties(kinetra_label_stack:empty_filter_fails_under_junit
        PROPERTIES WILL_FAIL TRUE LABELS unit)
    add_test(NAME kinetra_label_stack:list_query_with_empty_filter_passes
        COMMAND kinetra_label_stack_tests --list-test-cases "--test-case=no case has this name")
    set_tests_properties(kinetra_label_stack:list_query_with_empty_filter_passes
        PROPERTIES LABELS unit)
    add_test(NAME kinetra_label_stack:count_query_with_empty_filter_passes
        COMMAND kinetra_label_stack_tests --count "--test-case=no case has this name")
    set_tests_properties(kinetra_label_stack:count_query_with_empty_filter_passes
        PROPERTIES LABELS unit)
    kinetra_add_doctest(kinetra_synthetic_input_tests PREFIX kinetra_synthetic_input
        SOURCES tests/synthetic_input_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_action_tests PREFIX kinetra_actions
        SOURCES tests/action_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_avoidance_tests PREFIX kinetra_avoidance
        SOURCES tests/avoidance_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_avoidance_shape_tests PREFIX kinetra_avoidance_shapes
        SOURCES tests/avoidance_shape_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_avoidance_guarantee_tests PREFIX kinetra_avoidance_guarantee
        SOURCES tests/avoidance_guarantee_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_avoidance_guarantee_property_tests PREFIX kinetra_avoidance_guarantee_property
        SOURCES tests/avoidance_guarantee_property_tests.cpp LIBRARIES Kinetra::Simulation
        LABELS slow TIMEOUT 600)
    kinetra_add_doctest(kinetra_reciprocal_steering_tests PREFIX kinetra_reciprocal_steering
        SOURCES tests/reciprocal_steering_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_moving_contact_tests PREFIX kinetra_moving_contacts
        SOURCES tests/moving_contact_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_contact_response_tests PREFIX kinetra_contact_response
        SOURCES tests/contact_response_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_translation_sweep_tests PREFIX kinetra_translation_sweeps
        SOURCES tests/translation_sweep_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_sweep_tests PREFIX kinetra_sweeps
        SOURCES tests/sweep_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_polygon_tests PREFIX kinetra_polygons
        SOURCES tests/polygon_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_geometry_tests PREFIX kinetra_geometry
        SOURCES tests/geometry_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_quaternion_tests PREFIX kinetra_quaternion
        SOURCES tests/quaternion_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_ridge_lines_tests PREFIX kinetra_ridge_lines
        SOURCES tests/ridge_lines_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_rolling_body_tests PREFIX kinetra_rolling_body
        SOURCES tests/rolling_body_tests.cpp tests/rolling_body_contract_tests.cpp
            tests/rolling_body_inside_tests.cpp tests/rolling_body_board_tests.cpp
            tests/rolling_body_board_contract_tests.cpp
        LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_rolling_body_property_tests PREFIX kinetra_rolling_body_property
        SOURCES tests/rolling_body_property_tests.cpp LIBRARIES Kinetra::Simulation
        LABELS slow TIMEOUT 600)
    kinetra_add_doctest(kinetra_rounded_ridge_tests PREFIX kinetra_rounded_ridge
        SOURCES tests/rounded_ridge_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_solid3_tests PREFIX kinetra_solid3
        SOURCES tests/solid3_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_solid_scene_tests PREFIX kinetra_solid_scene
        SOURCES tests/solid_scene_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_surface_mesh_tests PREFIX kinetra_surface_mesh
        SOURCES tests/surface_mesh_tests.cpp tests/sky_light_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_graph_tests PREFIX kinetra_graph
        SOURCES tests/graph_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_assignment_tests PREFIX kinetra_assignment
        SOURCES tests/assignment_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_game_search_tests PREFIX kinetra_game_search
        SOURCES tests/game_search_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_monte_carlo_search_tests PREFIX kinetra_monte_carlo_search
        SOURCES tests/monte_carlo_search_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_pursuit_game_tests PREFIX kinetra_pursuit_game
        SOURCES tests/pursuit_game_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_distance_field_tests PREFIX kinetra_distance_field
        SOURCES tests/distance_field_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_grid_areas_tests PREFIX kinetra_grid_areas
        SOURCES tests/grid_areas_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_slot_tracking_tests PREFIX kinetra_slot_tracking
        SOURCES tests/slot_tracking_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_reservations_tests PREFIX kinetra_reservations
        SOURCES tests/reservations_tests.cpp tests/reservation_table_tests.cpp tests/reservation_ties_tests.cpp
        LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_weighted_navigation_tests PREFIX kinetra_weighted_navigation
        SOURCES tests/weighted_navigation_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_passing_coordinator_tests PREFIX kinetra_passing_coordinator
        SOURCES tests/passing_coordinator_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_make_way_tests PREFIX kinetra_make_way
        SOURCES tests/make_way_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_right_of_way_tests PREFIX kinetra_right_of_way
        SOURCES tests/right_of_way_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_stall_detector_tests PREFIX kinetra_stall_detector
        SOURCES tests/stall_detector_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_progress_windows_tests PREFIX kinetra_progress_windows
        SOURCES tests/progress_windows_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_navigation_tests PREFIX kinetra_navigation
        SOURCES tests/navigation_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_world_handles_tests PREFIX kinetra_world_handles
        SOURCES tests/world_handles_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_world_sleep_tests PREFIX kinetra_world_sleep
        SOURCES tests/world_sleep_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_convergence_tests PREFIX kinetra_convergence
        SOURCES tests/convergence_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_scaling_bodies_tests PREFIX kinetra_scaling_bodies
        SOURCES tests/scaling_bodies_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_scaling_motion_tests PREFIX kinetra_scaling_motion
        SOURCES tests/scaling_motion_tests.cpp LIBRARIES Kinetra::Simulation)
    kinetra_add_doctest(kinetra_scaling_bodies_relative_tests PREFIX kinetra_scaling_bodies_relative
        SOURCES tests/scaling_bodies_tests.cpp LIBRARIES Kinetra::Simulation)
    target_compile_definitions(kinetra_scaling_bodies_relative_tests PRIVATE KINETRA_SCALING_RELATIVE_GUARDS)
    kinetra_add_doctest(kinetra_scaling_motion_relative_tests PREFIX kinetra_scaling_motion_relative
        SOURCES tests/scaling_motion_tests.cpp LIBRARIES Kinetra::Simulation)
    target_compile_definitions(kinetra_scaling_motion_relative_tests PRIVATE KINETRA_SCALING_RELATIVE_GUARDS)
    kinetra_add_doctest(kinetra_runner_tests PREFIX kinetra_runner
        SOURCES tests/runner_tests.cpp LIBRARIES Kinetra::Experiment)
    kinetra_add_doctest(kinetra_statistics_tests PREFIX kinetra_statistics
        SOURCES tests/statistics_tests.cpp LIBRARIES Kinetra::Experiment)
    kinetra_add_doctest(kinetra_cma_es_tests PREFIX kinetra_cma_es
        SOURCES tests/cma_es_tests.cpp LIBRARIES Kinetra::Experiment)
    kinetra_add_doctest(kinetra_film_tests PREFIX kinetra_film
        SOURCES tests/film_tests.cpp LIBRARIES Kinetra::Film)
    kinetra_add_doctest(kinetra_mqtt_packet_tests PREFIX kinetra_mqtt_packet
        SOURCES tests/mqtt_packet_tests.cpp LIBRARIES Kinetra::Network)
    kinetra_add_doctest(kinetra_mqtt_client_tests PREFIX kinetra_mqtt_client
        SOURCES tests/mqtt_client_tests.cpp LIBRARIES Kinetra::Network)
    kinetra_add_doctest(kinetra_mqtt_broker_tests PREFIX kinetra_mqtt_broker
        SOURCES tests/mqtt_broker_tests.cpp LIBRARIES Kinetra::Network)
    if(UNIX AND NOT EMSCRIPTEN)
        kinetra_add_doctest(kinetra_mqtt_mosquitto_tests PREFIX kinetra_mqtt_mosquitto
            SOURCES tests/mqtt_mosquitto_tests.cpp LIBRARIES Kinetra::Network
            SKIP "left out: Mosquitto is not installed" TIMEOUT 120)
    else()
        add_custom_target(kinetra_mqtt_mosquitto_tests)
    endif()
    kinetra_add_doctest(kinetra_mqtt_memory_tests PREFIX kinetra_mqtt_memory
        SOURCES tests/mqtt_memory_tests.cpp LIBRARIES Kinetra::Network)
    kinetra_add_doctest(kinetra_tests PREFIX kinetra_behavior
        SOURCES tests/simulation_tests.cpp LIBRARIES Kinetra::Simulation)
endif()
if(BUILD_TESTING AND KINETRA_BUILD_RUNTIME AND KINETRA_TEST_GRAPHICS)
    set(shares_the_desktop)
    if(WIN32)
        set(shares_the_desktop ALONE)
    endif()
    kinetra_add_doctest(kinetra_engine_runtime_tests PREFIX kinetra_engine_graphics
        SOURCES tests/runtime_tests.cpp tests/frame_history_drawing_tests.cpp
        LIBRARIES Kinetra::Launcher Kinetra::Simulation Kinetra::Film SDL2::SDL2 OpenGL::GL
        LABELS graphics ${shares_the_desktop})
    kinetra_add_doctest(kinetra_scene_drawing_tests PREFIX kinetra_scene_graphics
        SOURCES tests/scene_drawing_tests.cpp tests/smooth_edges_tests.cpp tests/view_switch_drawing_tests.cpp
        tests/lit_scene_tests.cpp tests/cast_shadows_tests.cpp tests/surface_materials_tests.cpp
        LIBRARIES Kinetra::Runtime Kinetra::Simulation SDL2::SDL2 OpenGL::GL
        LABELS graphics)
    if(KINETRA_GLES3)
        target_compile_definitions(kinetra_engine_runtime_tests PRIVATE KINETRA_GLES3)
    endif()
endif()

if(KINETRA_WARNINGS)
    if(KINETRA_WARNINGS_AS_ERRORS)
        kinetra_directory_warnings(${CMAKE_CURRENT_SOURCE_DIR} AS_ERRORS)
    else()
        kinetra_directory_warnings(${CMAKE_CURRENT_SOURCE_DIR})
    endif()
endif()
