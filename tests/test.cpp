// Small test runner for RouteWise. No framework needed:
// each check prints PASS or FAIL, and the program returns 1 if anything failed.

#include "../src/DeliveryManager.cpp"
#include "../src/LinkedList.cpp"
#include "../src/Order.cpp"
#include "../src/SampleData.cpp"

#include <iostream>
#include <string>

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

int main() {
    std::cout << "RouteWise tests\n";
    testLinkedList();
    testDeadline();
    testDeliveryManager();

    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
