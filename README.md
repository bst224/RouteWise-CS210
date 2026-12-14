# RouteWise

A delivery route planner for small businesses. CS 210 Data Structures final project, written in C++17.

## Problem

A lot of small businesses deliver orders in the same order customers placed them. The driver ends up going back and forth across town, which wastes gas and time, and customers with early deadlines can end up waiting.

RouteWise keeps track of delivery orders and figures out a shorter order to drive them in. The route starts and ends at the warehouse, and the program shows how many miles, minutes and dollars of gas the new route saves compared to the original order.

## Current status: build checkpoint (milestone 2)

### Completed work

- **Add order**: customer, product, destination (picked from the map's towns), priority 1-5, deadline HH:MM, with input checking
- **View all orders**
- **Search order by ID** with the hash table
- **Edit order**: change the customer, product, destination, priority or deadline
- **Delete order**, with a yes/no check first
- **View orders by deadline** with the binary search tree
- **View orders by priority** with merge sort
- **Undo last change**: undoes the last add, edit or delete, and can be used again to go further back
- Starts with 6 built-in sample orders
- Test program with checks for every data structure and feature

### Remaining work

- `RoadGraph`: the road map as a weighted graph
- `MinHeap` and Dijkstra's algorithm: shortest path between two places
- Build the full route from the warehouse and back (nearest neighbor), and compare it to the original order
- `DeliveryQueue`: driver schedule and "complete next delivery"
- Cost report (miles, minutes, gas cost and savings) and settings for gas price, MPG and speed
- More tests and a final sample run

Menu options 9 to 13 print "not built yet" until then.

### Known issues

- Orders are not saved. Everything resets to the 6 sample orders when the program restarts.
- Undoing a delete brings the order back at the end of the list, not in its old spot.
- The deadline tree is not self-balancing. If orders are added in deadline order, it gets lopsided and becomes O(n) instead of O(log n). With a day's worth of orders this doesn't matter.
- Order IDs are never reused, even after a delete or an undo.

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

## Data structures

All written by hand. Only `std::string` and `std::vector` come from the standard library.

| Structure | Class | Used for | Status |
|---|---|---|---|
| Linked list | `LinkedList` | Stores all the orders | Done |
| Hash table | `OrderHashTable` | Search for an order by ID (separate chaining, grows at 75% full) | Done |
| Binary search tree | `DeadlineTree` | View orders sorted by deadline | Done |
| Stack | `UndoStack` | Undo the last add, edit or delete | Done |
| Queue | `DeliveryQueue` | Driver schedule, front is the next stop | Planned |
| Weighted graph | `RoadGraph` | Road map: towns and roads with miles | Planned |
| Min-heap | `MinHeap` | Used by Dijkstra's algorithm | Planned |

The linked list owns the orders. The hash table and the tree only hold pointers to them, and `DeliveryManager` keeps all of them in sync on every add, edit, delete and undo.

## Algorithms

| Algorithm | Used for | Status |
|---|---|---|
| Hash table lookup | Search by ID, O(1) on average | Done |
| BST in-order traversal | Orders by deadline, O(n) | Done |
| Merge sort | Orders by priority, O(n log n) | Done |
| Dijkstra's algorithm | Shortest path between two places | Planned |
| Nearest neighbor | Full route from the warehouse and back | Planned |

## Time complexity

| Operation | Time |
|---|---|
| Add order | O(1) list + O(1) hash + O(log n) tree on average |
| Search by ID | O(1) on average |
| Edit order | O(log n) on average (the order moves in the tree) |
| Delete order | O(n) (the linked list has to find the node) |
| View by deadline | O(n) |
| View by priority | O(n log n) |
| Undo | Same as the add, edit or delete it reverses |

## Tests

`tests/test.cpp` prints PASS or FAIL for every check and returns 1 if anything fails. It covers each data structure on its own (empty cases, collisions in the hash table, removing a tree node with two children, the stack order, sorting ties) and then the full flow: search, edit, delete, add and undoing all three.

## Project layout

```
CMakeLists.txt
src/
  main.cpp              starts the program
  Application.cpp       menu and input
  DeliveryManager.cpp   order logic (the menu goes through this)
  Order.cpp             one delivery order
  LinkedList.cpp        list of all orders
  OrderHashTable.cpp    hash table for search by ID
  DeadlineTree.cpp      binary search tree sorted by deadline
  UndoStack.cpp         stack of changes for undo
  MergeSort.cpp         merge sort by priority
  SampleData.cpp        built-in towns and sample orders
tests/
  test.cpp              small test runner
```

Each class is in its own `.cpp` file. `main.cpp` and `test.cpp` include the class files they need, so there are no separate header files.
