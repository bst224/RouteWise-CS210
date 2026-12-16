// Small test runner for RouteWise. No framework needed:
// each check prints PASS or FAIL, and the program returns 1 if anything failed.

#include "../src/ArrivalTimes.cpp"
#include "../src/BinarySearch.cpp"
#include "../src/CostCalculator.cpp"
#include "../src/CustomerTreap.cpp"
#include "../src/DeadlineTree.cpp"
#include "../src/DeliveryHistory.cpp"
#include "../src/DeliveryManager.cpp"
#include "../src/DeliveryQueue.cpp"
#include "../src/LinkedList.cpp"
#include "../src/MergeSort.cpp"
#include "../src/MinHeap.cpp"
#include "../src/Order.cpp"
#include "../src/OrderHashTable.cpp"
#include "../src/RoadGraph.cpp"
#include "../src/RoutePlanner.cpp"
#include "../src/SampleData.cpp"
#include "../src/UndoStack.cpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "PASS  " << name << "\n";
        passed++;
    } else {
        std::cout << "FAIL  " << name << "\n";
        failed++;
    }
}

Order makeOrder(int id, const std::string& town) {
    Order order;
    order.id = id;
    order.customer = "Test Customer";
    order.destination = town;
    order.product = "Chair";
    order.priority = 3;
    order.deadline = "12:00";
    return order;
}

void testLinkedList() {
    std::cout << "\n[LinkedList]\n";
    LinkedList list;
    check(list.isEmpty() && list.size() == 0, "new list is empty");
    check(list.findById(1) == nullptr, "find on empty list returns nullptr");
    check(!list.removeById(1), "remove on empty list returns false");

    list.append(makeOrder(1, "Santee"));
    list.append(makeOrder(2, "El Cajon"));
    list.append(makeOrder(3, "La Mesa"));
    check(list.size() == 3, "append three orders");
    check(list.getHead()->data.id == 1, "first order stays at the head");

    Order* found = list.findById(2);
    check(found != nullptr && found->destination == "El Cajon", "find order in the middle");
    check(list.findById(99) == nullptr, "find missing id returns nullptr");

    check(list.removeById(3), "remove the tail");
    list.append(makeOrder(4, "Lakeside"));
    check(list.size() == 3 && list.findById(4) != nullptr, "append still works after removing the tail");

    check(list.removeById(1), "remove the head");
    check(list.getHead()->data.id == 2, "head moves to the next order");
    check(!list.removeById(1), "removing the same id twice fails");

    list.clear();
    check(list.isEmpty() && list.getHead() == nullptr, "clear empties the list");
}

void testDeadline() {
    std::cout << "\n[Deadline format]\n";
    check(isValidDeadline("09:30"), "09:30 is valid");
    check(isValidDeadline("23:59"), "23:59 is valid");
    check(!isValidDeadline("24:00"), "24:00 is rejected");
    check(!isValidDeadline("12:60"), "12:60 is rejected");
    check(!isValidDeadline("9:30"), "9:30 (missing zero) is rejected");
    check(!isValidDeadline("ab:cd"), "letters are rejected");
    check(!isValidDeadline(""), "empty text is rejected");
}

void testDeliveryManager() {
    std::cout << "\n[DeliveryManager]\n";
    DeliveryManager manager;
    loadSampleOrders(manager);
    check(manager.getOrders().size() == 6, "6 sample orders load");
    check(manager.countPending() == 6, "all sample orders start pending");

    int id = manager.addOrder("Customer G", "La Mesa", "Lamp", 2, "13:00");
    check(id == 1007, "new order gets the next id (1007)");
    check(manager.getOrders().size() == 7, "order count goes up to 7");

    Order duplicate = makeOrder(1001, "Santee");
    check(!manager.addExistingOrder(duplicate), "duplicate id is rejected");
    check(manager.getOrders().size() == 7, "count unchanged after duplicate");
}

// Turns a list of orders into "1002 1001 ..." so the order is easy to check.
template <typename T>
std::string idList(const std::vector<T>& orders) {
    std::string text;
    for (const Order* order : orders) {
        if (!text.empty()) {
            text += " ";
        }
        text += std::to_string(order->id);
    }
    return text;
}

void testHashTable() {
    std::cout << "\n[OrderHashTable]\n";
    OrderHashTable table(5);
    Order a = makeOrder(1001, "Santee");
    Order b = makeOrder(1006, "La Mesa");   // 1001 and 1006 land in the same bucket of 5
    check(table.find(1001) == nullptr, "find on empty table returns nullptr");

    check(table.insert(&a) && table.insert(&b), "insert two orders that collide");
    check(table.find(1001) == &a && table.find(1006) == &b, "both colliding orders are found");
    check(!table.insert(&a), "duplicate id is rejected");

    Order more[10];
    for (int i = 0; i < 10; i++) {
        more[i] = makeOrder(2000 + i, "Lakeside");
        table.insert(&more[i]);
    }
    check(table.size() == 12 && table.bucketCount() > 5, "table grows when it gets full");
    check(table.find(2007) == &more[7] && table.find(1006) == &b, "orders still found after growing");

    check(table.remove(1001), "remove an order");
    check(table.find(1001) == nullptr && table.find(1006) == &b, "removed order is gone, its neighbor stays");
    check(!table.remove(1001), "removing a missing id fails");
}

void testDeadlineTree() {
    std::cout << "\n[DeadlineTree]\n";
    DeadlineTree tree;
    check(tree.isEmpty() && tree.inOrder().empty(), "new tree is empty");

    Order a = makeOrder(1, "Santee");      a.deadline = "14:00";
    Order b = makeOrder(2, "El Cajon");    b.deadline = "09:00";
    Order c = makeOrder(3, "La Mesa");     c.deadline = "12:00"; c.priority = 4;
    Order d = makeOrder(4, "Lakeside");    d.deadline = "12:00"; d.priority = 1;
    Order e = makeOrder(5, "Lemon Grove"); e.deadline = "16:30";
    tree.insert(&a);
    tree.insert(&b);
    tree.insert(&c);
    tree.insert(&d);
    tree.insert(&e);
    check(idList(tree.inOrder()) == "2 4 3 1 5", "in-order gives deadline order, ties by priority");
    check(idList(tree.dueBy("12:00")) == "2 4 3", "dueBy returns orders due by 12:00");

    check(tree.remove(a), "remove an order from the tree");
    check(idList(tree.inOrder()) == "2 4 3 5", "order is still sorted after removing");
    check(tree.remove(b), "remove the earliest order");
    check(!tree.remove(b), "removing it again fails");
    check(tree.size() == 3, "size is 3 after two removes");
}

void testUndoStack() {
    std::cout << "\n[UndoStack]\n";
    UndoStack stack;
    check(stack.isEmpty() && stack.size() == 0, "new stack is empty");

    stack.push({UndoAction::ADD, makeOrder(1, "Santee")});
    stack.push({UndoAction::DELETE, makeOrder(2, "El Cajon")});
    check(stack.size() == 2 && stack.peek().before.id == 2, "peek shows the newest change");

    UndoAction last = stack.pop();
    check(last.type == UndoAction::DELETE && last.before.id == 2, "pop returns the newest change first");
    check(stack.pop().before.id == 1 && stack.isEmpty(), "then the older one, and the stack is empty");
}

void testMergeSort() {
    std::cout << "\n[MergeSort]\n";
    std::vector<const Order*> empty;
    sortByPriority(empty);
    check(empty.empty(), "sorting an empty list works");

    Order a = makeOrder(1, "Santee");      a.priority = 3;
    Order b = makeOrder(2, "El Cajon");    b.priority = 1;
    Order c = makeOrder(3, "La Mesa");     c.priority = 3; c.deadline = "09:00";
    Order d = makeOrder(4, "Lakeside");    d.priority = 5;
    Order e = makeOrder(5, "Lemon Grove"); e.priority = 1;
    std::vector<const Order*> orders = {&a, &b, &c, &d, &e};
    sortByPriority(orders);
    check(idList(orders) == "2 5 3 1 4", "sorted by priority, then deadline, then id");

    std::vector<const Order*> one = {&a};
    sortByPriority(one);
    check(one.size() == 1 && one[0] == &a, "a single order stays the same");
}

void testEditDeleteUndo() {
    std::cout << "\n[Search, edit, delete and undo]\n";
    DeliveryManager manager;
    loadSampleOrders(manager);

    const Order* found = manager.findOrder(1003);
    check(found != nullptr && found->destination == "Spring Valley", "search finds order 1003");
    check(manager.findOrder(9999) == nullptr, "search for a missing id returns nullptr");
    check(!manager.canUndo() && manager.undo().empty(), "nothing to undo at the start");

    check(idList(manager.ordersByDeadline()) == "1002 1001 1006 1004 1005 1003", "sample orders by deadline");
    check(idList(manager.ordersByPriority()) == "1002 1001 1006 1004 1003 1005", "sample orders by priority");

    Order changed = *manager.findOrder(1003);
    changed.deadline = "08:00";
    changed.customer = "Customer Z";
    check(manager.editOrder(1003, changed), "edit order 1003");
    check(manager.findOrder(1003)->customer == "Customer Z", "edit changes the customer");
    check(manager.ordersByDeadline().front()->id == 1003, "edited order moves to the front by deadline");
    check(!manager.editOrder(9999, changed), "editing a missing id fails");

    check(manager.deleteOrder(1002), "delete order 1002");
    check(manager.findOrder(1002) == nullptr && manager.getOrders().size() == 5, "deleted order is gone everywhere");
    check(!manager.deleteOrder(1002), "deleting it again fails");

    int id = manager.addOrder("Customer G", "Lakeside", "Desk", 1, "10:30");
    check(manager.getOrders().size() == 6, "add a new order");

    manager.undo();
    check(manager.findOrder(id) == nullptr && manager.getOrders().size() == 5, "undo removes the added order");
    manager.undo();
    check(manager.findOrder(1002) != nullptr && manager.getOrders().size() == 6, "undo brings back the deleted order");
    manager.undo();
    check(manager.findOrder(1003)->customer == "Customer C" && manager.findOrder(1003)->deadline == "15:00",
          "undo puts back the old details");
    check(idList(manager.ordersByDeadline()) == "1002 1001 1006 1004 1005 1003", "deadline view is back to normal");
    check(!manager.canUndo(), "undo stack is empty again");

    DeliveryManager emptyManager;
    check(emptyManager.ordersByDeadline().empty() && emptyManager.ordersByPriority().empty(),
          "views of an empty manager are empty");
    int only = emptyManager.addOrder("Solo", "Santee", "Lamp", 3, "12:00");
    check(emptyManager.deleteOrder(only) && emptyManager.getOrders().isEmpty(), "delete the only order");
}

bool closeTo(double a, double b) {
    return a - b < 0.001 && b - a < 0.001;
}

void testAvlBalance() {
    std::cout << "\n[DeadlineTree balancing]\n";
    // 15 orders added already sorted by deadline: a plain BST would be 15 levels tall
    DeadlineTree tree;
    Order orders[15];
    for (int i = 0; i < 15; i++) {
        orders[i] = makeOrder(i + 1, "Santee");
        orders[i].deadline = (i + 8 < 10 ? "0" : "") + std::to_string(i + 8) + ":00";
        tree.insert(&orders[i]);
    }
    check(tree.height() == 4, "15 sorted inserts give a tree only 4 levels tall");
    check(tree.inOrder().front()->id == 1 && tree.inOrder().back()->id == 15, "still in deadline order");

    for (int i = 0; i < 10; i++) {
        tree.remove(orders[i]);
    }
    check(tree.size() == 5 && tree.height() <= 3, "stays balanced after removing 10 orders");
    check(idList(tree.inOrder()) == "11 12 13 14 15", "the right 5 orders are left");
}

void testRoadGraph() {
    std::cout << "\n[RoadGraph]\n";
    RoadGraph graph;
    loadRoadMap(graph);
    check(graph.placeCount() == 7, "warehouse and 6 towns are loaded");
    check(graph.roadsFrom(graph.indexOf("El Cajon")).size() == 5, "El Cajon has 5 roads");
    check(graph.indexOf("Tijuana") == -1, "a town not on the map returns -1");
    check(graph.addPlace("La Mesa") == graph.indexOf("La Mesa") && graph.placeCount() == 7,
          "adding a place twice doesn't make a copy");
    check(!graph.addRoad("La Mesa", "Tijuana", 5), "road to a missing place is rejected");
    check(!graph.addRoad("La Mesa", "Santee", 0), "road with 0 miles is rejected");
    check(!graph.addRoad("La Mesa", "La Mesa", 2), "road from a place to itself is rejected");
}

void testMinHeap() {
    std::cout << "\n[MinHeap]\n";
    MinHeap heap;
    check(heap.isEmpty(), "new heap is empty");
    double values[] = {7.5, 3, 9, 1, 4.5, 3, 12};
    for (int i = 0; i < 7; i++) {
        heap.push({values[i], i});
    }
    check(heap.size() == 7, "push seven items");

    std::string popped;
    while (!heap.isEmpty()) {
        std::ostringstream text;
        text << heap.pop().distance;
        popped += text.str() + " ";
    }
    check(popped == "1 3 3 4.5 7.5 9 12 ", "pops come out smallest first");
}

void testShortestPath() {
    std::cout << "\n[Dijkstra]\n";
    RoadGraph graph;
    loadRoadMap(graph);

    Path path = shortestPath(graph, "Warehouse", "Spring Valley");
    check(closeTo(path.miles, 10), "Warehouse to Spring Valley is 10.0 miles");
    check(path.places.size() == 3 && path.places[1] == "La Mesa", "it goes through La Mesa");
    check(closeTo(shortestPath(graph, "Lakeside", "Lemon Grove").miles, 15.5), "Lakeside to Lemon Grove is 15.5 miles");
    check(closeTo(shortestPath(graph, "Santee", "Warehouse").miles, 15.5), "Santee to Warehouse is 15.5 miles");

    Path same = shortestPath(graph, "La Mesa", "La Mesa");
    check(closeTo(same.miles, 0) && same.places.size() == 1, "same start and end is 0 miles");
    check(shortestPath(graph, "Warehouse", "Tijuana").miles == NO_PATH, "unknown place has no path");

    graph.addPlace("Island");
    check(shortestPath(graph, "Warehouse", "Island").miles == NO_PATH, "place with no roads has no path");
}

void testRoutes() {
    std::cout << "\n[Routes]\n";
    RoadGraph graph;
    loadRoadMap(graph);
    DeliveryManager manager;
    loadSampleOrders(manager);
    std::vector<std::string> towns = manager.pendingTowns();

    Route original = routeInOrder(graph, WAREHOUSE, towns);
    check(closeTo(original.miles, 70), "original order is 70.0 miles");

    Route planned = bestRoute(graph, WAREHOUSE, towns);
    check(closeTo(planned.miles, 47.5), "planned route is 47.5 miles");
    std::string stops;
    for (const std::string& stop : planned.stops) {
        stops += stop + ", ";
    }
    check(stops == "Warehouse, La Mesa, Lemon Grove, Spring Valley, El Cajon, Santee, Lakeside, Warehouse, ",
          "planned route visits the towns in the right order");

    std::vector<std::string> one = {"El Cajon"};
    check(closeTo(bestRoute(graph, WAREHOUSE, one).miles, 18), "one stop is there and back (18.0 miles)");
    std::vector<std::string> none;
    Route empty = bestRoute(graph, WAREHOUSE, none);
    check(closeTo(empty.miles, 0) && empty.stops.size() == 2, "no stops is 0 miles");

    // Two orders to the same town only make one stop
    manager.addOrder("Customer G", "La Mesa", "Lamp", 3, "16:00");
    check(manager.pendingTowns().size() == 6, "two orders to La Mesa are one stop");
}

void testDeliveryQueue() {
    std::cout << "\n[DeliveryQueue]\n";
    DeliveryQueue queue;
    check(queue.isEmpty() && queue.size() == 0, "new queue is empty");

    queue.enqueue("La Mesa");
    queue.enqueue("Lemon Grove");
    queue.enqueue("Santee");
    check(queue.size() == 3 && queue.peek() == "La Mesa", "first stop added is at the front");
    check(queue.dequeue() == "La Mesa" && queue.dequeue() == "Lemon Grove", "stops come out first in, first out");

    queue.enqueue("Lakeside");
    check(queue.stops().size() == 2 && queue.stops()[1] == "Lakeside", "new stop goes to the back");
    queue.clear();
    check(queue.isEmpty(), "clear empties the queue");
    queue.enqueue("El Cajon");
    check(queue.peek() == "El Cajon" && queue.size() == 1, "queue still works after clear");
}

void testDeliveries() {
    std::cout << "\n[Completing deliveries]\n";
    DeliveryManager manager;
    loadSampleOrders(manager);
    manager.addOrder("Customer G", "La Mesa", "Lamp", 3, "16:00");

    check(manager.markDeliveredAt("La Mesa") == 2, "both La Mesa orders are delivered");
    check(manager.countPending() == 5 && manager.countDelivered() == 2, "pending and completed counts update");
    check(manager.markDeliveredAt("La Mesa") == 0, "delivering La Mesa again marks nothing");
    check(manager.pendingTowns().size() == 5, "La Mesa is no longer a pending stop");

    const char* rest[] = {"Santee", "El Cajon", "Spring Valley", "Lakeside", "Lemon Grove"};
    for (const char* town : rest) {
        manager.markDeliveredAt(town);
    }
    check(manager.countPending() == 0 && manager.pendingTowns().empty(), "after all stops nothing is pending");
}

void testCosts() {
    std::cout << "\n[CostCalculator]\n";
    CostCalculator costs;
    check(closeTo(costs.gasCost(70), 15.75) && closeTo(costs.gasCost(47.5), 10.6875), "gas cost of both routes");
    check(closeTo(costs.minutes(70) - costs.minutes(47.5), 45), "planned route saves 45 minutes");
    check(closeTo(costs.gasCost(70) - costs.gasCost(47.5), 5.0625), "planned route saves $5.06");
    check(closeTo(costs.gasCost(0), 0), "0 miles costs nothing");

    check(!costs.setGasPrice(0) && !costs.setMpg(-5) && !costs.setSpeed(0), "0 and negative settings are rejected");
    check(closeTo(costs.getGasPrice(), 4.50) && closeTo(costs.getMpg(), 20), "rejected settings keep the old values");
    check(costs.setGasPrice(5) && costs.setMpg(25), "valid settings are saved");
    check(closeTo(costs.gasCost(50), 10), "new settings are used (50 mi / 25 MPG * $5)");
}

void testCustomerTreap() {
    std::cout << "\n[CustomerTreap]\n";
    CustomerTreap treap;
    check(treap.size() == 0 && treap.findByName("Ana").empty(), "new treap is empty");

    Order a = makeOrder(1, "Santee");      a.customer = "Maria Lopez";
    Order b = makeOrder(2, "El Cajon");    b.customer = "Ben";
    Order c = makeOrder(3, "La Mesa");     c.customer = "mark";
    Order d = makeOrder(4, "Lakeside");    d.customer = "Zoe";
    Order e = makeOrder(5, "Lemon Grove"); e.customer = "Maria Lopez";
    for (Order* order : {&e, &d, &c, &b, &a}) {
        treap.insert(order);
    }
    check(idList(treap.findByName("Maria Lopez")) == "1 5", "finds both orders from the same customer");
    check(idList(treap.findByName("mar")) == "1 5 3", "start of a name works in any case, in name order");
    check(treap.findByName("Maria Lopez Jr").empty() && treap.findByName("Nina").empty(), "missing names find nothing");
    check(idList(treap.findByName("")) == "2 1 5 3 4", "the whole treap is in name order");

    check(treap.remove(a) && idList(treap.findByName("Maria")) == "5", "removing one keeps the other with the same name");
    check(!treap.remove(a) && treap.size() == 4, "removing it again fails");

    // 1000 customers added already sorted: a plain BST would be 1000 levels tall
    CustomerTreap big;
    std::vector<Order> orders;
    for (int i = 0; i < 1000; i++) {
        orders.push_back(makeOrder(10000 + i, "Santee"));
        orders[i].customer = "Customer " + std::to_string(10000 + i);
    }
    for (Order& order : orders) {
        big.insert(&order);
    }
    check(big.height() < 40, "1000 sorted inserts stay under 40 levels");
    check(big.isHeap(), "bigger random numbers are on top");

    bool allRemoved = true;
    for (int i = 0; i < 1000; i += 2) {
        allRemoved = big.remove(orders[i]) && allRemoved;
    }
    check(allRemoved && big.size() == 500 && big.isHeap(), "still a heap after removing 500");
    bool rightOnes = true;
    for (int i = 0; i < 1000; i++) {
        bool found = !big.findByName(orders[i].customer).empty();
        rightOnes = rightOnes && found == (i % 2 == 1);
    }
    check(rightOnes, "the other 500 are still found");
}

void testDeliveryHistory() {
    std::cout << "\n[DeliveryHistory]\n";
    DeliveryHistory history;
    check(history.isEmpty() && history.height() == 0 && history.find(1) == nullptr, "new history is empty");

    for (int id : {3, 1, 2}) {
        history.insert(makeOrder(id, "Santee"));
    }
    check(history.height() == 1 && idList(history.inOrder()) == "1 2 3", "3 orders fit in one node, sorted");
    history.insert(makeOrder(4, "Santee"));
    check(history.height() == 2 && idList(history.inOrder()) == "1 2 3 4", "the 4th order splits the root");
    check(!history.insert(makeOrder(2, "La Mesa")) && history.size() == 4, "duplicate id is rejected");

    // 1000 orders in a mixed-up order (7 and 1000 share no factors, so every id comes up once)
    DeliveryHistory big;
    for (int i = 0; i < 1000; i++) {
        big.insert(makeOrder(i * 7 % 1000 + 1, "Lakeside"));
    }
    bool sorted = big.size() == 1000;
    std::vector<const Order*> all = big.inOrder();
    for (int i = 0; i < 1000; i++) {
        sorted = sorted && all[i]->id == i + 1 && big.find(i + 1) == all[i];
    }
    check(sorted, "1000 orders are all found and sorted by id");
    check(big.height() <= 10, "1000 orders take 10 levels or less");
    check(big.find(0) == nullptr && big.find(1001) == nullptr, "missing ids are not found");
}

void testBinarySearch() {
    std::cout << "\n[BinarySearch]\n";
    std::vector<const Order*> sorted;
    check(firstWithPriority(sorted, 1) == 0, "empty list returns 0");

    Order orders[5];
    int priorities[] = {1, 2, 2, 2, 5};
    for (int i = 0; i < 5; i++) {
        orders[i].priority = priorities[i];
        sorted.push_back(&orders[i]);
    }
    check(firstWithPriority(sorted, 1) == 0, "priority 1 starts at the front");
    check(firstWithPriority(sorted, 2) == 1, "finds the first of three priority 2 orders");
    check(firstWithPriority(sorted, 3) == 4, "a missing priority gives the next one");
    check(firstWithPriority(sorted, 6) == 5, "past the end gives the size");
}

void testNewSearches() {
    std::cout << "\n[Customer search, priority filter and history together]\n";
    DeliveryManager manager;
    loadSampleOrders(manager);
    check(idList(manager.findByCustomer("customer b")) == "1002", "finds Customer B");
    check(idList(manager.ordersWithPriority(2)) == "1001 1006", "priority 2 orders, earliest deadline first");
    check(manager.ordersWithPriority(5).empty(), "no priority 5 orders");

    Order changed = *manager.findOrder(1002);
    changed.customer = "Nina";
    manager.editOrder(1002, changed);
    check(idList(manager.findByCustomer("Nina")) == "1002" && manager.findByCustomer("Customer B").empty(),
          "customer search follows an edit");

    check(manager.getHistory().isEmpty(), "history starts empty");
    manager.markDeliveredAt("El Cajon");
    check(manager.getHistory().size() == 1 && manager.getHistory().find(1002)->delivered, "a delivery is saved in the history");

    manager.undo();
    check(manager.findOrder(1002)->customer == "Customer B" && manager.findOrder(1002)->delivered,
          "undoing an edit doesn't undo the delivery");
    check(idList(manager.findByCustomer("Customer B")) == "1002", "customer search follows the undo");

    manager.deleteOrder(1002);
    check(manager.findByCustomer("Customer B").empty() && manager.getHistory().find(1002) != nullptr,
          "a deleted order leaves the search but stays in the history");
    manager.undo();
    check(idList(manager.findByCustomer("Customer B")) == "1002", "undoing the delete brings it back to the search");
}

void testArrivalTimes() {
    std::cout << "\nArrival times\n";
    check(toMinutes("00:00") == 0 && toMinutes("09:30") == 570, "clock text turns into minutes");
    check(toClock(570) == "09:30" && toClock(1439) == "23:59", "minutes turn back into clock text");
    check(toClock(1445) == "00:05 (+1 day)", "a time past midnight shows the next day");

    RoadGraph graph;
    loadRoadMap(graph);
    DeliveryManager manager;
    loadSampleOrders(manager);
    CostCalculator costs;
    check(arrivalTimes(graph, {}, costs).empty(), "no stops means no arrival times");

    Route route = bestRoute(graph, WAREHOUSE, manager.pendingTowns());
    std::vector<int> times = arrivalTimes(graph, route.stops, costs);
    check(times.size() == route.stops.size() && toClock(times[0]) == "09:00", "the driver leaves at 09:00");
    check(toClock(times[1]) == "09:12" && toClock(times[6]) == "10:03", "first stop at 09:12, last stop at 10:03");

    costs.setSpeed(15);
    check(toClock(arrivalTimes(graph, route.stops, costs)[1]) == "09:24", "half the speed takes twice as long");

    check(!isLate(toMinutes("10:00"), "10:00"), "arriving right at the deadline is on time");
    check(isLate(toMinutes("10:01"), "10:00"), "one minute after the deadline is late");
}

int main() {
    std::cout << "RouteWise tests\n";
    testLinkedList();
    testDeadline();
    testDeliveryManager();
    testHashTable();
    testDeadlineTree();
    testUndoStack();
    testMergeSort();
    testEditDeleteUndo();
    testAvlBalance();
    testRoadGraph();
    testMinHeap();
    testShortestPath();
    testRoutes();
    testDeliveryQueue();
    testDeliveries();
    testCosts();
    testCustomerTreap();
    testDeliveryHistory();
    testBinarySearch();
    testNewSearches();
    testArrivalTimes();

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
