# RouteWise

A delivery route planner for small businesses. CS 210 Data Structures final project, written in C++17.

## Problem

A lot of small businesses deliver orders in the same order customers placed them. The driver ends up going back and forth across town, which wastes gas and time, and customers with early deadlines can end up waiting.

RouteWise keeps track of delivery orders and figures out a shorter order to drive them in. The route starts and ends at the warehouse, and the program shows how many miles, minutes and dollars of gas the new route saves compared to the original order.

## Current status: scaffold (milestone 1)

Working now:
- Menu with all planned options
- **Add order**: customer, product, destination (picked from the map's towns), priority 1-5, deadline HH:MM, with input checking
- **View all orders**
- Starts with 6 built-in sample orders
- `Order` and `LinkedList` fully implemented, plus a test program

The other menu options print "not built yet". Their classes get added in the next milestones.

## Build and run

You need CMake 3.16+ and a C++17 compiler (GCC, Clang or MSVC).

**CLion:** open the folder, pick the `routewise` configuration and click Run. Pick `routewise_tests` to run the tests.

**Command line:**

```
cmake -S . -B build
cmake --build build
./build/routewise
./build/routewise_tests
```

On Windows the programs are `build\routewise.exe` and `build\routewise_tests.exe`.

## Planned data structures

All written by hand. Only `std::string` and `std::vector` come from the standard library.

| Structure | Class | Used for | Status |
|---|---|---|---|
| Linked list | `LinkedList` | Stores all the orders | Done |
| Hash table | `OrderHashTable` | Search for an order by ID (separate chaining) | Planned |
| Binary search tree | `DeadlineTree` | View orders sorted by deadline | Planned |
| Queue | `DeliveryQueue` | Driver schedule, front is the next stop | Planned |
| Weighted graph | `RoadGraph` | Road map: towns and roads with miles | Planned |
| Min-heap | `MinHeap` | Used by Dijkstra's algorithm | Planned |

Algorithms: Dijkstra's algorithm for the shortest path between two places, and nearest neighbor for the full route from the warehouse and back.

## Project layout

```
CMakeLists.txt
src/
  main.cpp              starts the program
  Application.cpp       menu and input
  DeliveryManager.cpp   order logic (the menu goes through this)
  Order.cpp             one delivery order
  LinkedList.cpp        list of all orders
  SampleData.cpp        built-in towns and sample orders
tests/
  test.cpp              small test runner
```

Each class is in its own `.cpp` file. `main.cpp` and `test.cpp` include the class files they need, so there are no separate header files.
