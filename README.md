# RouteWise

A delivery route planner for small businesses of many kinds with delivery options. CS 210 Data Structures final project, written in C++17.

## Problem

A lot of small businesses deliver orders in the same order customers placed them. The driver ends up going back and forth across town, which wastes gas and time, and customers with early deadlines can end up waiting.

RouteWise keeps track of a day's delivery orders and plans a shorter route that starts and ends at the warehouse. It shows how many miles, minutes and dollars of gas the planned route saves compared to driving the orders in their original order.

## Features

- Runs in a window with buttons and a map, or in the terminal with a menu
- Add, view, edit and delete orders, and undo the last change
- Search by order ID, or by customer name (the start of the name is enough)
- View orders by deadline or by priority, or show just one priority
- Find the shortest path between two places on the road map
- Build a delivery route that starts and ends at the warehouse
- Driver schedule that shows the next stop and marks it delivered
- Arrival time for every stop, with an On time or Late label (window only)
- Delivery history that keeps every completed delivery, even if the order is deleted later
- Cost report that compares miles, minutes and gas cost, with settings for gas price, MPG and speed
- Input checking, so a wrong menu number, time or setting asks again instead of crashing

## Build and run

You need CMake 3.16+ and a C++17 compiler (GCC, Clang or MSVC).

**CLion:** open the folder, pick a configuration at the top and click Run:

- `routewise_gui` opens the window
- `routewise` runs the terminal version
- `routewise_tests` runs the tests

**Command line:**

```
cmake -S . -B build
cmake --build build
./build/routewise_gui
./build/routewise
./build/routewise_tests
```

On Windows the programs end in `.exe`, like `build\routewise_gui.exe`.

The first build needs internet, because CMake downloads the two libraries that draw the window: [Dear ImGui](https://github.com/ocornut/imgui) and [GLFW](https://www.glfw.org). They are only used for the window. All the data structures and algorithms are our own. To build without the window and without downloading anything, use `cmake -S . -B build -DROUTEWISE_GUI=OFF`.

The program starts with a built-in road map (the warehouse and 6 towns in East County San Diego) and 6 sample orders, so every option works right away.

## The window

| Tab | What it does |
|---|---|
| Orders | Search, sort, show one priority, add, edit and delete |
| Route Map | Build the route, see it on the map, and find the shortest path between two places |
| Driver | Next stop, arrival times, and the Mark delivered button |
| Delivery History | Every completed delivery |
| Costs and Settings | Cost report, gas price, MPG and speed |

Undo is always at the top right. The bottom of the window says what just happened and which data structure did it.

The window and the menu use the same classes, so they give the same results.

**Arrival times:** the driver always leaves at 09:00. It doesn't use the computer's clock. Arrival is 09:00 plus the miles driven so far divided by the average speed. A stop is late if the driver gets there after an order's deadline.

## Terminal menu

```
 1. Add order                              8. Undo last change
 2. View all orders                        9. Shortest path between two places
 3. Search orders (by ID or customer)     10. Build delivery route
 4. Edit order                            11. Driver schedule / complete next delivery
 5. Delete order                          12. Cost report
 6. View orders by deadline               13. Settings (gas price, MPG, speed)
 7. View orders by priority               14. Delivery history
                                           0. Exit
```

## Where and why each data structure is used

All of them are written by hand. Only `std::string` and `std::vector` come from the standard library.

| Structure | Class | Where it's used | Why this one |
|---|---|---|---|
| Linked list | `LinkedList` | Stores every order (add, view all) | Orders get added and deleted all day. A tail pointer makes adding O(1), and deleting doesn't shift anything. |
| Hash table | `OrderHashTable` | Search by ID, and finding the order to edit or delete | Looking up an ID is O(1) on average instead of walking the whole list. Uses separate chaining and grows when it's 75% full. |
| AVL tree (balanced BST) | `DeadlineTree` | View orders by deadline, and finding orders at a town when a stop is completed | An in-order walk gives the orders already sorted by deadline. Rotations keep it balanced, so it stays O(log n) even if orders come in deadline order. |
| Treap | `CustomerTreap` | Search by customer name | Customers call without knowing their order number. The treap keeps names in order, so typing just the start of a name finds every match without checking all the orders. Random priorities keep it balanced on average, with simpler code than the AVL tree. |
| B-tree | `DeliveryHistory` | Delivery history, and searching for an order that was deleted after it was delivered | The history only grows. A B-tree holds several records in each node, so it stays short as it grows. Real companies use them for records on disk; this is a small version in memory, with up to 3 orders per node. |
| Stack | `UndoStack` | Undo last change | Undo should reverse the newest change first, which is exactly last in, first out. |
| Queue | `DeliveryQueue` | Driver schedule | The driver does the stops in route order: first in, first out. The front is always the next stop. |
| Weighted graph | `RoadGraph` | The road map | Towns are vertices and roads are edges with miles. An adjacency list fits because each town only has a few roads. |
| Min-heap | `MinHeap` | Inside Dijkstra's algorithm | Dijkstra keeps needing the closest unvisited place. The heap gives it in O(log n) instead of searching every place. |

`DeliveryManager` owns the orders. The linked list holds them, and the hash table, AVL tree and treap just point to them. Every add, edit, delete and undo updates all four, so the searches and sorted views always match. The delivery history is separate: it keeps its own copy of each delivered order, so the record stays even if the order is deleted.

The AVL tree and the treap are both balanced trees, but they sort by different things (deadline and customer name), so one can't do the other's job.

## Algorithms

| Algorithm | Where | Time |
|---|---|---|
| Hash lookup (search) | Search by ID | O(1) average |
| Binary search | Finding where one priority starts and ends in the sorted list (option 7) | O(log n), after the sort |
| Linear search | Linked list remove, finding a place on the map | O(n) |
| Merge sort | View orders by priority (ties go to the earlier deadline) | O(n log n) |
| AVL insert/remove with rotations | Deadline tree | O(log n) |
| Treap insert/remove/search | Customer names | O(log n) average, plus the number of matches for search |
| B-tree insert/search | Delivery history | O(log n) |
| Dijkstra's algorithm | Shortest path between two places, and the miles between stops | O((V + E) log V) |
| Nearest neighbor (greedy) | Building the route: always drive to the closest town not visited yet | O(k² · Dijkstra) for k stops |

Nearest neighbor is fast but not always the best possible route, so RouteWise also checks the original order and keeps whichever is shorter.

## Sample run

Building the route for the 6 sample orders:

```
--- Build Delivery Route ---
Original order (as the orders came in):
  Warehouse -> Santee -> El Cajon -> Spring Valley -> Lakeside -> Lemon Grove -> La Mesa -> Warehouse
  70.0 miles

Planned route (nearest neighbor):
  Warehouse -> La Mesa -> Lemon Grove -> Spring Valley -> El Cajon -> Santee -> Lakeside -> Warehouse
  47.5 miles

You save 22.5 miles.
Driver schedule is ready with 6 stops (option 11).
```

Cost report with the default settings:

```
--- Cost Report ---
Settings: $4.50/gallon, 20.00 MPG, 30.00 mph
Comparing the 6 stops that are still pending.

                 Miles   Minutes    Gas cost
Original          70.0       140      $15.75
Planned           47.5        95      $10.69
Saved             22.5        45       $5.06

The planned route drives 32.14% fewer miles.
```

Shortest path:

```
From: 1
To: 4

Warehouse -> La Mesa -> Spring Valley
10.0 miles, about 20 minutes
```

## Tests

`tests/test.cpp` prints PASS or FAIL for every check and returns 1 if anything fails. There are 158 checks, all passing. They cover:

- each data structure on its own, including empty cases, hash collisions, the tree staying balanced after 15 sorted inserts, stack and queue order, and the heap popping smallest first
- Dijkstra's paths and miles, unknown places and a place with no roads
- the full route: 70.0 miles in the original order and 47.5 miles planned
- search, edit, delete, add and undoing all three
- completing deliveries until nothing is pending
- the treap and the B-tree with 1000 orders each, and binary search with missing priorities
- a delivered order staying in the history after it's deleted, and undoing an edit not undoing a delivery
- arrival times, and what counts as on time or late
- the cost math ($5.06 and 45 minutes saved), and rejecting settings of 0 or less

## Known issues and limits

- Orders aren't saved. The program goes back to the 6 sample orders every time it starts.
- Delivery history is kept in memory too, so it starts empty every time.
- If you change orders after building the route, build it again so the driver schedule matches. The window clears the old route for you. In the terminal, use option 10.
- Arrival times don't count traffic or the time it takes to unload. A late stop only shows a warning. It doesn't change the route.
- Undoing a delete puts the order back at the end of the list, not in its old spot.
- Nearest neighbor is a greedy algorithm, so on other maps it might not find the shortest possible route.
- The road map is built in. Towns and roads can't be added in the program.

## Project layout

```
CMakeLists.txt
src/
  main.cpp              starts the terminal version
  gui_main.cpp          opens the window
  Gui.cpp               the window: tabs, buttons and forms
  GuiStyle.cpp          colors, fonts and small pieces of the window
  MapView.cpp           draws the road map
  Application.cpp       menu and input
  DeliveryManager.cpp   order logic (the menu and the window go through this)
  Order.cpp             one delivery order
  LinkedList.cpp        list of all orders
  OrderHashTable.cpp    hash table for search by ID
  DeadlineTree.cpp      AVL tree sorted by deadline
  CustomerTreap.cpp     treap for search by customer name
  DeliveryHistory.cpp   B-tree of delivered orders
  UndoStack.cpp         stack of changes for undo
  MergeSort.cpp         merge sort by priority
  BinarySearch.cpp      finds one priority in the sorted list
  DeliveryQueue.cpp     queue for the driver schedule
  RoadGraph.cpp         weighted graph of the road map
  MinHeap.cpp           min-heap used by Dijkstra
  RoutePlanner.cpp      Dijkstra and nearest neighbor
  CostCalculator.cpp    miles to minutes and gas cost
  ArrivalTimes.cpp      arrival time at each stop
  SampleData.cpp        built-in road map and sample orders
tests/
  test.cpp              small test runner
```

Each class is in its own `.cpp` file. `main.cpp`, `gui_main.cpp` and `test.cpp` include the class files they need, so there are no separate header files.
