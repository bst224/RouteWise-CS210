#pragma once

#include "DeliveryManager.cpp"

#include <string>
#include <vector>

// Built-in data so the program always starts with something to work with.
// All customers and products are made up.

// The warehouse every route starts and ends at.
const std::string WAREHOUSE = "Warehouse";

// Towns on the road map. New orders must go to one of these.
std::vector<std::string> getTowns() {
    return {"Santee", "El Cajon", "Spring Valley", "Lakeside", "Lemon Grove", "La Mesa"};
}

// Loads the 6 sample orders (#1001 - #1006).
void loadSampleOrders(DeliveryManager& manager) {
    // id, customer, destination, product, priority, deadline
    manager.addExistingOrder({1001, "Customer A", "Santee", "Oak dining table", 2, "11:00"});
    manager.addExistingOrder({1002, "Customer B", "El Cajon", "Leather sofa", 1, "10:00"});
    manager.addExistingOrder({1003, "Customer C", "Spring Valley", "Queen bed frame", 3, "15:00"});
    manager.addExistingOrder({1004, "Customer D", "Lakeside", "Bookshelf", 3, "12:00"});
    manager.addExistingOrder({1005, "Customer E", "Lemon Grove", "Office chair", 4, "14:00"});
    manager.addExistingOrder({1006, "Customer F", "La Mesa", "Coffee table", 2, "12:00"});
}
