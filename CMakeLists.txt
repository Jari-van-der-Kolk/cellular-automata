cmake_minimum_required(VERSION 3.10)
project(Application)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG")


file(GLOB_RECURSE GAME_FILES "src/*.cpp")
add_executable(Application ${GAME_FILES}
        src/Misc/SpatialHashgrid.h
        src/Loading/Loader.cpp
        src/Loading/Loader.h
        src/Misc/Timer.h
        src/Misc/Event.h
        src/Misc/DoOnce.h
        src/ecs/Components/Hexagon.h
        src/ecs/Components/Tick.h
        #[[ src/ecs/Scripts.cpp
         src/ecs/Scripts.h
         src/ecs/Systems.cpp
         src/ecs/Systems.h
         src/ecs/Components.h]])

# Add external library
add_subdirectory("C:/Users/Jari/Documents/Magique/magique-engine" magique)
# Link the library to the executable
target_link_libraries(Application PRIVATE magique)

target_include_directories(Application PRIVATE src)


# Include and build ImGui.
add_library(imgui STATIC
        thirdparty/imgui/imgui.cpp
        thirdparty/imgui/imgui_draw.cpp
        thirdparty/imgui/imgui_widgets.cpp
        thirdparty/imgui/imgui_tables.cpp
        thirdparty/imgui/imgui_demo.cpp
)
target_include_directories(imgui PUBLIC thirdparty/imgui/backends)
target_link_libraries(Application PRIVATE imgui)

# Windows requires extra dependencies.
if(WIN32)
    target_link_libraries(Application PRIVATE opengl32 gdi32 winmm)
endif()


