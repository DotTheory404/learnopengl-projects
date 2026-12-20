add_executable(P0
    src/main.cpp
    src/StarMesh.cpp 
    src/GpuMesh.cpp)

project_apply_warnings(P0)


target_link_libraries(P0 PRIVATE common)

add_custom_command(TARGET P0 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:P0>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:P0>/assets"
)
