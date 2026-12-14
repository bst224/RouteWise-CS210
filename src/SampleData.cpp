#pragma once

#include "DeliveryManager.cpp"
#include "RoadGraph.cpp"

#include <string>
#include <vector>

// Built-in data so the program always starts with something to work with.
// All customers and products are made up. The towns are real places in East County San Diego,
// and the miles are rounded.

// The warehouse every route starts and ends at.
const std::string WAREHOUSE = "Warehouse";

// Towns on the road map. New orders must go to one of these.
std::vector<std::string> getTowns() {
    return {"Santee", "El Cajon", "Spring Valley", "Lakeside", "Lemon Grove", "La Mesa"};
}

// Loads the warehouse, the 6 towns and the 11 roads between them.
void loadRoadMap(RoadGraph& graph) {
    graph.addPlace(WAREHOUSE);
    for (const std::string& town : getTowns()) {
        graph.addPlace(town);
    }

    graph.addRoad(WAREHOUSE, "La Mesa", 6);
    graph.addRoad(WAREHOUSE, "El Cajon", 9);
    graph.addRoad(WAREHOUSE, "Lemon Grove", 7.5);
    graph.addRoad("La Mesa", "Lemon Grove", 3.5);
    graph.addRoad("La Mesa", "El Cajon", 5);
    graph.addRoad("La Mesa", "Spring Valley", 4);
    graph.addRoad("Lemon Grove", "Spring Valley", 3);
    graph.addRoad("Spring Valley", "El Cajon", 8);
    graph.addRoad("El Cajon", "Santee", 6.5);
    graph.addRoad("El Cajon", "Lakeside", 7);
    graph.addRoad("Santee", "Lakeside", 4.5);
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
