add_executable(P1
    src/main.cpp
    src/CubeMesh.cpp 
    src/GpuMesh3D.cpp 
    src/InputRig.cpp 
    src/HouseScene.cpp)

project_apply_warnings(P1)


target_link_libraries(P1 PRIVATE common)

add_custom_command(TARGET P1 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:P1>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:P1>/assets"
)
