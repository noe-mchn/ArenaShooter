# Collect sources
file(GLOB_RECURSE LIB_SOURCES "src/*.cpp")
file(GLOB_RECURSE LIB_HEADERS "include/*.h")

set(FBX_DIR ${CMAKE_CURRENT_SOURCE_DIR})
file(GLOB_RECURSE FBX_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/OpenFBX/*.h")
file(GLOB_RECURSE FBX_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/OpenFBX/*.cpp")
file(GLOB_RECURSE FBX_SOURCES_C "${CMAKE_CURRENT_SOURCE_DIR}/OpenFBX/*.c")

if(NOT LIB_SOURCES)
    file(GLOB LIB_SOURCES "*.cpp")
endif()
if(NOT LIB_HEADERS)
    file(GLOB LIB_HEADERS "*.h")
endif()
if(NOT FBX_SOURCES)
    file(GLOB FBX_SOURCES "*.cpp")
endif()
if(NOT FBX_HEADERS)
    file(GLOB FBX_HEADERS "*.h")
endif()
if(NOT FBX_SOURCES_C)
    file(GLOB FBX_SOURCES "*.c")
endif()

# Add ALL sample sources
set(OGRE_SAMPLE_DIR ${CMAKE_SOURCE_DIR}/external/ogre-next/Samples/2.0/Common)
file(GLOB_RECURSE OGRE_SAMPLE_SOURCES "${OGRE_SAMPLE_DIR}/src/*.cpp")
file(GLOB_RECURSE OGRE_SAMPLE_HEADERS "${OGRE_SAMPLE_DIR}/include/*.h")

add_library(MyEngineLib STATIC
    ${LIB_SOURCES}
    ${LIB_HEADERS}
    ${FBX_HEADERS}
    ${FBX_SOURCES}
    ${FBX_SOURCES_C}
    ${OGRE_SAMPLE_SOURCES}
    ${OGRE_SAMPLE_HEADERS}
 )

# Includes
target_include_directories(MyEngineLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/OpenFBX
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/external/ogre-next/OgreMain/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/build/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Samples/2.0/Common/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Samples/2.0/Common/include/System
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Components/Overlay/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Components/Hlms/Common/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Components/Hlms/Pbs/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Components/Hlms/Unlit/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Components/MeshLodGenerator/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Components/Atmosphere/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/RenderSystems/Direct3D11/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/RenderSystems/GL3Plus/include
    ${CMAKE_SOURCE_DIR}/external/ogre-next/Dependencies/include/SDL2
)

# Ogre libs
set(OGRE_BUILD ${CMAKE_SOURCE_DIR}/external/ogre-next/build)
target_link_libraries(MyEngineLib PUBLIC 
    debug ${OGRE_BUILD}/lib/Debug/OgreMain_d.lib
    optimized ${OGRE_BUILD}/lib/Release/OgreMain.lib
    debug ${OGRE_BUILD}/lib/Debug/OgreHlmsPbs_d.lib
    optimized ${OGRE_BUILD}/lib/Release/OgreHlmsPbs.lib
    debug ${OGRE_BUILD}/lib/Debug/OgreHlmsUnlit_d.lib
    optimized ${OGRE_BUILD}/lib/Release/OgreHlmsUnlit.lib
    debug ${OGRE_BUILD}/lib/Debug/OgreOverlay_d.lib
    optimized ${OGRE_BUILD}/lib/Release/OgreOverlay.lib
)

# Atmosphere optional
if(EXISTS ${OGRE_BUILD}/lib/Debug/OgreAtmosphere_d.lib)
    target_link_libraries(MyEngineLib PUBLIC 
        debug ${OGRE_BUILD}/lib/Debug/OgreAtmosphere_d.lib
        optimized ${OGRE_BUILD}/lib/Release/OgreAtmosphere.lib
    )
endif()

# Find SDL2 automatically
find_library(SDL2_LIB_DEBUG NAMES SDL2d SDL2 
    PATHS 
        ${CMAKE_SOURCE_DIR}/external/ogre-next-deps/build/ogredeps/lib
        ${CMAKE_SOURCE_DIR}/external/ogre-next/Dependencies/lib
        ${CMAKE_SOURCE_DIR}/external/ogre-next/build/Dependencies/lib
    PATH_SUFFIXES Debug
    NO_DEFAULT_PATH
)

find_library(SDL2_LIB_RELEASE NAMES SDL2 
    PATHS 
        ${CMAKE_SOURCE_DIR}/external/ogre-next-deps/build/ogredeps/lib
        ${CMAKE_SOURCE_DIR}/external/ogre-next/Dependencies/lib
        ${CMAKE_SOURCE_DIR}/external/ogre-next/build/Dependencies/lib
    PATH_SUFFIXES Release
    NO_DEFAULT_PATH
)

if(SDL2_LIB_DEBUG)
    message(STATUS "Found SDL2 Debug: ${SDL2_LIB_DEBUG}")
    target_link_libraries(MyEngineLib PUBLIC debug ${SDL2_LIB_DEBUG})
endif()

if(SDL2_LIB_RELEASE)
    message(STATUS "Found SDL2 Release: ${SDL2_LIB_RELEASE}")
    target_link_libraries(MyEngineLib PUBLIC optimized ${SDL2_LIB_RELEASE})
endif()

if(NOT SDL2_LIB_DEBUG AND NOT SDL2_LIB_RELEASE)
    message(WARNING "SDL2 not found - GraphicsSystem may not link")
endif()

source_group("OgreNext Samples" FILES ${OGRE_SAMPLE_SOURCES} ${OGRE_SAMPLE_HEADERS})
source_group(
    TREE "${CMAKE_CURRENT_SOURCE_DIR}/OpenFBX"
    PREFIX "OpenFBX"
    FILES ${FBX_HEADERS} ${FBX_SOURCES} ${FBX_SOURCES_C}
)
