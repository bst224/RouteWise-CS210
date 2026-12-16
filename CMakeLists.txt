cmake_minimum_required(VERSION 3.16)
project(RouteWise CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Turn on compiler warnings so mistakes show up early
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Class files. main.cpp and test.cpp #include these, so they are listed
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
        src/UndoStack.cpp
        src/MergeSort.cpp
        src/BinarySearch.cpp
        src/DeliveryManager.cpp
        src/SampleData.cpp
        src/Application.cpp
)
set_source_files_properties(${CLASS_FILES} PROPERTIES HEADER_FILE_ONLY ON)

# The main program
add_executable(routewise src/main.cpp ${CLASS_FILES})

# The tests
add_executable(routewise_tests tests/test.cpp ${CLASS_FILES})
