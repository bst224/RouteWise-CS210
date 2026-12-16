#pragma once

#include "CostCalculator.cpp"
#include "DeliveryManager.cpp"
#include "DeliveryQueue.cpp"
#include "RoadGraph.cpp"
#include "RoutePlanner.cpp"
#include "SampleData.cpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

// The terminal menu. Reads input, calls the managers, prints results.
class Application {
public:
    Application() {
        loadSampleOrders(deliveries);
        loadRoadMap(roads);
    }

    void run() {
        std::cout << "Welcome to RouteWise\n";
        std::cout << "Loaded " << deliveries.getOrders().size() << " sample orders.\n";

        while (true) {
            printMenu();
            int choice = readInt("Enter choice: ", 0, 14);
            std::cout << "\n";

            switch (choice) {
                case 1:  addOrder(); break;
                case 2:  viewAllOrders(); break;
                case 3:  searchOrder(); break;
                case 4:  editOrder(); break;
                case 5:  deleteOrder(); break;
                case 6:  viewByDeadline(); break;
                case 7:  viewByPriority(); break;
                case 8:  undoLastChange(); break;
                case 9:  showShortestPath(); break;
                case 10: buildRoute(); break;
                case 11: driverSchedule(); break;
                case 12: costReport(); break;
                case 13: settings(); break;
                case 14: deliveryHistory(); break;
                case 0:
                    std::cout << "Goodbye!\n";
                    return;
            }
        }
    }

private:
    DeliveryManager deliveries;
    RoadGraph roads;
    DeliveryQueue schedule;
    CostCalculator costs;

    void printMenu() const {
        std::cout << "\n===== RouteWise =====\n";
        std::cout << "Pending deliveries: " << deliveries.countPending()
                  << "   Completed: " << deliveries.countDelivered() << "\n\n";
        std::cout << " 1. Add order\n";
        std::cout << " 2. View all orders\n";
        std::cout << " 3. Search orders (by ID or customer)\n";
        std::cout << " 4. Edit order\n";
        std::cout << " 5. Delete order\n";
        std::cout << " 6. View orders by deadline\n";
        std::cout << " 7. View orders by priority\n";
        std::cout << " 8. Undo last change\n";
        std::cout << " 9. Shortest path between two places\n";
        std::cout << "10. Build delivery route\n";
        std::cout << "11. Driver schedule / complete next delivery\n";
        std::cout << "12. Cost report\n";
        std::cout << "13. Settings (gas price, MPG, speed)\n";
        std::cout << "14. Delivery history\n";
        std::cout << " 0. Exit\n";
    }

    void addOrder() {
        std::cout << "--- Add Order ---\n";
        std::string customer = readLine("Customer name: ");
        std::string product = readLine("Product: ");
        std::string destination = pickTown();
        int priority = readInt("Priority (1 = most urgent, 5 = least): ", 1, 5);
        std::string deadline = readDeadline("Deadline (HH:MM, 24-hour): ");

        int id = deliveries.addOrder(customer, destination, product, priority, deadline);
        std::cout << "Order #" << id << " added.\n";
    }

    void viewAllOrders() const {
        std::cout << "--- All Orders ---\n";
        const LinkedList& orders = deliveries.getOrders();
        if (orders.isEmpty()) {
            std::cout << "No orders yet.\n";
            return;
        }
        for (const LinkedList::Node* node = orders.getHead(); node != nullptr; node = node->next) {
            std::cout << node->data.toString() << "\n";
        }
        std::cout << "Total: " << orders.size() << " orders\n";
    }

    void searchOrder() const {
        std::cout << "--- Search Orders ---\n";
        std::cout << "  1. By order ID\n";
        std::cout << "  2. By customer name\n";
        std::cout << "  0. Back\n";
        int choice = readInt("Pick one: ", 0, 2);
        if (choice == 1) {
            searchById();
        } else if (choice == 2) {
            searchByCustomer();
        }
    }

    void searchById() const {
        int id = readInt("Order ID: ", 0, 999999);
        const Order* order = deliveries.findOrder(id);
        if (order != nullptr) {
            std::cout << order->toString() << "\n";
            return;
        }

        // It may have been deleted after it was delivered, so check the history too
        const Order* record = deliveries.getHistory().find(id);
        if (record != nullptr) {
            std::cout << "This order was deleted, but it is in the delivery history:\n";
            std::cout << record->toString() << "\n";
            return;
        }
        std::cout << "No order with ID " << id << ".\n";
    }

    // For when a customer calls and doesn't know their order number.
    void searchByCustomer() const {
        std::string name = readLine("Customer name (or the start of it): ");
        std::vector<const Order*> found = deliveries.findByCustomer(name);
        if (found.empty()) {
            std::cout << "No orders for \"" << name << "\".\n";
            return;
        }
        for (const Order* order : found) {
            std::cout << order->toString() << "\n";
        }
        std::cout << "Found " << found.size() << " order(s).\n";
    }

    void editOrder() {
        std::cout << "--- Edit Order ---\n";
        int id = readInt("Order ID: ", 0, 999999);
        const Order* order = deliveries.findOrder(id);
        if (order == nullptr) {
            std::cout << "No order with ID " << id << ".\n";
            return;
        }
        std::cout << order->toString() << "\n\n";

        Order updated = *order;
        std::cout << "What do you want to change?\n";
        std::cout << "  1. Customer name\n";
        std::cout << "  2. Product\n";
        std::cout << "  3. Destination\n";
        std::cout << "  4. Priority\n";
        std::cout << "  5. Deadline\n";
        std::cout << "  0. Cancel\n";
        int field = readInt("Pick one: ", 0, 5);

        switch (field) {
            case 1: updated.customer = readLine("New customer name: "); break;
            case 2: updated.product = readLine("New product: "); break;
            case 3: updated.destination = pickTown(); break;
            case 4: updated.priority = readInt("New priority (1 to 5): ", 1, 5); break;
            case 5: updated.deadline = readDeadline("New deadline (HH:MM): "); break;
            default:
                std::cout << "Nothing changed.\n";
                return;
        }

        deliveries.editOrder(id, updated);
        std::cout << "Order #" << id << " updated:\n";
        std::cout << deliveries.findOrder(id)->toString() << "\n";
    }

    void deleteOrder() {
        std::cout << "--- Delete Order ---\n";
        int id = readInt("Order ID: ", 0, 999999);
        const Order* order = deliveries.findOrder(id);
        if (order == nullptr) {
            std::cout << "No order with ID " << id << ".\n";
            return;
        }
        std::cout << order->toString() << "\n";

        int confirm = readInt("Delete this order? (1 = yes, 0 = no): ", 0, 1);
        if (confirm == 0) {
            std::cout << "Nothing deleted.\n";
            return;
        }
        deliveries.deleteOrder(id);
        std::cout << "Order #" << id << " deleted. (You can undo this with option 8.)\n";
    }

    void viewByDeadline() const {
        std::cout << "--- Orders by Deadline ---\n";
        std::vector<Order*> orders = deliveries.ordersByDeadline();
        if (orders.empty()) {
            std::cout << "No orders yet.\n";
            return;
        }
        for (const Order* order : orders) {
            std::cout << order->toString() << "\n";
        }
    }

    void viewByPriority() const {
        std::cout << "--- Orders by Priority ---\n";
        int priority = readInt("Which priority? (1 to 5, 0 = all): ", 0, 5);
        std::vector<const Order*> orders = priority == 0 ? deliveries.ordersByPriority()
                                                         : deliveries.ordersWithPriority(priority);
        if (orders.empty()) {
            std::cout << "No orders to show.\n";
            return;
        }
        for (const Order* order : orders) {
            std::cout << order->toString() << "\n";
        }
    }

    void undoLastChange() {
        std::cout << "--- Undo ---\n";
        std::string message = deliveries.undo();
        if (message.empty()) {
            std::cout << "Nothing to undo.\n";
        } else {
            std::cout << message << "\n";
        }
    }

    void showShortestPath() const {
        std::cout << "--- Shortest Path ---\n";
        for (int i = 0; i < roads.placeCount(); i++) {
            std::cout << "  " << (i + 1) << ". " << roads.nameOf(i) << "\n";
        }
        std::string from = roads.nameOf(readInt("From: ", 1, roads.placeCount()) - 1);
        std::string to = roads.nameOf(readInt("To: ", 1, roads.placeCount()) - 1);

        Path path = shortestPath(roads, from, to);
        if (path.miles == NO_PATH) {
            std::cout << "There is no road between " << from << " and " << to << ".\n";
            return;
        }
        std::cout << "\n" << joinStops(path.places) << "\n";
        std::cout << std::fixed << std::setprecision(1) << path.miles << " miles, about "
                  << std::setprecision(0) << costs.minutes(path.miles) << " minutes\n";
    }

    void buildRoute() {
        std::cout << "--- Build Delivery Route ---\n";
        std::vector<std::string> towns = deliveries.pendingTowns();
        if (towns.empty()) {
            std::cout << "There are no pending deliveries, so there's nothing to plan.\n";
            return;
        }

        Route original = routeInOrder(roads, WAREHOUSE, towns);
        Route planned = bestRoute(roads, WAREHOUSE, towns);

        std::cout << std::fixed << std::setprecision(1);
        std::cout << "Original order (as the orders came in):\n";
        std::cout << "  " << joinStops(original.stops) << "\n";
        std::cout << "  " << original.miles << " miles\n\n";
        std::cout << "Planned route (nearest neighbor):\n";
        std::cout << "  " << joinStops(planned.stops) << "\n";
        std::cout << "  " << planned.miles << " miles\n\n";
        std::cout << "You save " << (original.miles - planned.miles) << " miles.\n";

        // The driver's schedule is every town on the route, without the warehouse at each end
        schedule.clear();
        for (size_t i = 1; i + 1 < planned.stops.size(); i++) {
            schedule.enqueue(planned.stops[i]);
        }
        std::cout << "Driver schedule is ready with " << schedule.size() << " stops (option 11).\n";
    }

    void driverSchedule() {
        std::cout << "--- Driver Schedule ---\n";
        if (schedule.isEmpty()) {
            std::cout << "No stops scheduled. Build the route first (option 10).\n";
            return;
        }

        std::vector<std::string> stops = schedule.stops();
        for (size_t i = 0; i < stops.size(); i++) {
            std::cout << "  " << (i + 1) << ". " << stops[i] << (i == 0 ? "   <- next stop" : "") << "\n";
        }

        int confirm = readInt("Mark " + schedule.peek() + " as delivered? (1 = yes, 0 = no): ", 0, 1);
        if (confirm == 0) {
            return;
        }
        std::string town = schedule.dequeue();
        int delivered = deliveries.markDeliveredAt(town);
        std::cout << "Delivered " << delivered << " order(s) in " << town << ".\n";
        if (schedule.isEmpty()) {
            std::cout << "All stops are done. The driver heads back to the " << WAREHOUSE << ".\n";
        } else {
            std::cout << "Next stop: " << schedule.peek() << "\n";
        }
    }

    // Every delivery completed so far, even if the order was deleted later.
    void deliveryHistory() const {
        std::cout << "--- Delivery History ---\n";
        const DeliveryHistory& history = deliveries.getHistory();
        if (history.isEmpty()) {
            std::cout << "Nothing has been delivered yet.\n";
            return;
        }
        for (const Order* order : history.inOrder()) {
            std::cout << order->toString() << "\n";
        }
        std::cout << "Total: " << history.size() << " delivered\n";
    }

    void costReport() const {
        std::cout << "--- Cost Report ---\n";
        std::vector<std::string> towns = deliveries.pendingTowns();
        if (towns.empty()) {
            std::cout << "There are no pending deliveries, so there's nothing to compare.\n";
            return;
        }

        double before = routeInOrder(roads, WAREHOUSE, towns).miles;
        double after = bestRoute(roads, WAREHOUSE, towns).miles;

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Settings: $" << costs.getGasPrice() << "/gallon, "
                  << costs.getMpg() << " MPG, " << costs.getSpeed() << " mph\n";
        std::cout << "Comparing the " << towns.size() << " stops that are still pending.\n\n";
        std::cout << std::left << std::setw(12) << "" << std::right
                  << std::setw(10) << "Miles" << std::setw(10) << "Minutes" << std::setw(12) << "Gas cost" << "\n";
        printCostRow("Original", before, costs.minutes(before), costs.gasCost(before));
        printCostRow("Planned", after, costs.minutes(after), costs.gasCost(after));
        printCostRow("Saved", before - after, costs.minutes(before) - costs.minutes(after),
                     costs.gasCost(before) - costs.gasCost(after));

        double percent = (before - after) / before * 100;
        std::cout << "\nThe planned route drives " << std::setprecision(2) << percent << "% fewer miles.\n";
    }

    static void printCostRow(const std::string& label, double miles, double minutes, double cost) {
        std::ostringstream money;
        money << "$" << std::fixed << std::setprecision(2) << cost;

        std::cout << std::left << std::setw(12) << label << std::right << std::fixed
                  << std::setw(10) << std::setprecision(1) << miles
                  << std::setw(10) << std::setprecision(0) << minutes
                  << std::setw(12) << money.str() << "\n";
    }

    void settings() {
        std::cout << "--- Settings ---\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "  1. Gas price ($ per gallon): " << costs.getGasPrice() << "\n";
        std::cout << "  2. Miles per gallon:         " << costs.getMpg() << "\n";
        std::cout << "  3. Average speed (mph):      " << costs.getSpeed() << "\n";
        std::cout << "  0. Back\n";
        int choice = readInt("Pick one to change: ", 0, 3);
        if (choice == 0) {
            return;
        }

        double value = readPositive("New value: ");
        if (choice == 1) {
            costs.setGasPrice(value);
        } else if (choice == 2) {
            costs.setMpg(value);
        } else {
            costs.setSpeed(value);
        }
        std::cout << "Saved.\n";
    }

    // "Warehouse -> La Mesa -> Lemon Grove"
    static std::string joinStops(const std::vector<std::string>& stops) {
        std::string text;
        for (size_t i = 0; i < stops.size(); i++) {
            text += (i == 0 ? "" : " -> ") + stops[i];
        }
        return text;
    }

    // Destination has to be a town on the map, so the user picks it from a list.
    static std::string pickTown() {
        std::vector<std::string> towns = getTowns();
        std::cout << "Destination:\n";
        for (size_t i = 0; i < towns.size(); i++) {
            std::cout << "  " << (i + 1) << ". " << towns[i] << "\n";
        }
        int choice = readInt("Pick a town: ", 1, static_cast<int>(towns.size()));
        return towns[choice - 1];
    }

    // Keeps asking until the user types a whole number from min to max.
    static int readInt(const std::string& prompt, int min, int max) {
        while (true) {
            std::cout << prompt;
            int value;
            if (std::cin >> value && value >= min && value <= max) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            if (std::cin.eof()) {
                std::cout << "\nInput closed. Exiting.\n";
                std::exit(0);
            }
            std::cout << "Please enter a number from " << min << " to " << max << ".\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    // Keeps asking until the user types something that isn't empty.
    static std::string readLine(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (!std::getline(std::cin, line)) {
                std::cout << "\nInput closed. Exiting.\n";
                std::exit(0);
            }
            if (!line.empty()) {
                return line;
            }
            std::cout << "This can't be empty.\n";
        }
    }

    // Keeps asking until the user types a valid HH:MM time.
    static std::string readDeadline(const std::string& prompt) {
        while (true) {
            std::string text = readLine(prompt);
            if (isValidDeadline(text)) {
                return text;
            }
            std::cout << "Please use the HH:MM format, like 09:30 or 14:00.\n";
        }
    }

    // Keeps asking until the user types a number above 0, like 4.50.
    static double readPositive(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            double value;
            if (std::cin >> value && value > 0) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            if (std::cin.eof()) {
                std::cout << "\nInput closed. Exiting.\n";
                std::exit(0);
            }
            std::cout << "Please enter a number bigger than 0.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
};
