cmake_minimum_required(VERSION 3.16)
project(RouteWise CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Turn this off to build only the terminal version and the tests (nothing is downloaded)
option(ROUTEWISE_GUI "Build the RouteWise window" ON)

# Turn on compiler warnings so mistakes show up early
if (MSVC)
    set(WARNINGS /W4)
else()
    set(WARNINGS -Wall -Wextra -Wpedantic)
endif()

# Class files. main.cpp, gui_main.cpp and test.cpp #include these, so they are listed
# here only so the IDE knows about them. They are not compiled on their own.
set(CLASS_FILES
        src/Order.cpp
        src/LinkedList.cpp
        src/OrderHashTable.cpp
        src/DeadlineTree.cpp
        src/CustomerTreap.cpp
        src/DeliveryHistory.cpp
        src/DeliveryQueue.cpp
        src/RoadGraph.cpp
        src/MinHeap.cpp
        src/RoutePlanner.cpp
        src/CostCalculator.cpp
        src/ArrivalTimes.cpp
        src/UndoStack.cpp
        src/MergeSort.cpp
        src/BinarySearch.cpp
        src/DeliveryManager.cpp
        src/SampleData.cpp
        src/Application.cpp
)
set(GUI_FILES
        src/GuiStyle.cpp
        src/MapView.cpp
        src/Gui.cpp
)
set_source_files_properties(${CLASS_FILES} ${GUI_FILES} PROPERTIES HEADER_FILE_ONLY ON)

# The terminal version
add_executable(routewise src/main.cpp ${CLASS_FILES})
target_compile_options(routewise PRIVATE ${WARNINGS})

# The tests
add_executable(routewise_tests tests/test.cpp ${CLASS_FILES})
target_compile_options(routewise_tests PRIVATE ${WARNINGS})

# The window. Dear ImGui and GLFW are outside libraries used only to draw it.
# CMake downloads them the first time, so the first build needs internet.
if (ROUTEWISE_GUI)
    if (POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    enable_language(C)
    include(FetchContent)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(glfw URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip)
    FetchContent_Declare(imgui URL https://github.com/ocornut/imgui/archive/refs/tags/v1.92.9b.zip)
    FetchContent_MakeAvailable(glfw imgui)
    find_package(OpenGL REQUIRED)

    add_library(imgui_library STATIC
            ${imgui_SOURCE_DIR}/imgui.cpp
            ${imgui_SOURCE_DIR}/imgui_draw.cpp
            ${imgui_SOURCE_DIR}/imgui_tables.cpp
            ${imgui_SOURCE_DIR}/imgui_widgets.cpp
            ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
            ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )
    target_include_directories(imgui_library SYSTEM PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
    target_link_libraries(imgui_library PUBLIC glfw OpenGL::GL)

    add_executable(routewise_gui src/gui_main.cpp ${CLASS_FILES} ${GUI_FILES})
    target_compile_options(routewise_gui PRIVATE ${WARNINGS})
    target_link_libraries(routewise_gui PRIVATE imgui_library)
    # With MinGW the .exe needs these files, so copy them next to it
    if (MINGW)
        get_filename_component(COMPILER_FOLDER "${CMAKE_CXX_COMPILER}" DIRECTORY)
        foreach (DLL libstdc++-6.dll libgcc_s_seh-1.dll libwinpthread-1.dll)
            if (EXISTS "${COMPILER_FOLDER}/${DLL}")
                add_custom_command(TARGET routewise_gui POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${COMPILER_FOLDER}/${DLL}" $<TARGET_FILE_DIR:routewise_gui>)
            endif()
        endforeach()
    endif()
endif()
