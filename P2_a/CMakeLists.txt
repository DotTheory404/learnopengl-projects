add_executable(P2_a
    src/main.cpp
    src/CorridorScene.cpp
    src/Geometry.cpp
    src/GpuMesh.cpp
    src/InputRig.cpp
    src/Lighting.cpp
)

project_apply_warnings(P2_a)


target_link_libraries(P2_a PRIVATE common)

add_custom_command(TARGET P2_a POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:P2_a>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:P2_a>/assets"
)
