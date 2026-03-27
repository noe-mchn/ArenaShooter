# Collect main sources
file(GLOB_RECURSE MAIN_SOURCES "src/*.cpp")
if(NOT MAIN_SOURCES)
    file(GLOB MAIN_SOURCES "*.cpp")
endif()

add_executable(MyGame WIN32 ${MAIN_SOURCES})

target_link_libraries(MyGame PRIVATE MyEngineLib)

# Set working directory automatically for Visual Studio
set_target_properties(MyGame PROPERTIES 
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:MyGame>"
)

# Copy DLLs
if(WIN32)
    set(OGRE_BIN_DIR "${CMAKE_SOURCE_DIR}/external/ogre-next/build/bin")
    if(EXISTS "${OGRE_BIN_DIR}")
        add_custom_command(TARGET MyGame POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${OGRE_BIN_DIR}/$<CONFIG>"
                $<TARGET_FILE_DIR:MyGame>
        )
    endif()
endif()

set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT MyGame)