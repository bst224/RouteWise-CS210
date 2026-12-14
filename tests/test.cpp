// Small test runner for RouteWise. No framework needed:
// each check prints PASS or FAIL, and the program returns 1 if anything failed.

#include "../src/DeadlineTree.cpp"
#include "../src/DeliveryManager.cpp"
#include "../src/LinkedList.cpp"
#include "../src/MergeSort.cpp"
#include "../src/Order.cpp"
#include "../src/OrderHashTable.cpp"
#include "../src/SampleData.cpp"
#include "../src/UndoStack.cpp"

#include <iostream>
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

    check(tree.remove(a), "remove a node with two children");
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

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
