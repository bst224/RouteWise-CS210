#pragma once

#include "DeliveryManager.cpp"
#include "SampleData.cpp"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

// The terminal menu. Reads input, calls the managers, prints results.
class Application {
public:
    Application() {
        loadSampleOrders(deliveries);
    }

    void run() {
        std::cout << "Welcome to RouteWise\n";
        std::cout << "Loaded " << deliveries.getOrders().size() << " sample orders.\n";

        while (true) {
            printMenu();
            int choice = readInt("Enter choice: ", 0, 13);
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
                case 0:
                    std::cout << "Goodbye!\n";
                    return;
                default: notBuiltYet(); break;
            }
        }
    }

private:
    DeliveryManager deliveries;

    void printMenu() const {
        std::cout << "\n===== RouteWise =====\n";
        std::cout << "Pending deliveries: " << deliveries.countPending()
                  << "   Completed: " << deliveries.countDelivered() << "\n\n";
        std::cout << " 1. Add order\n";
        std::cout << " 2. View all orders\n";
        std::cout << " 3. Search order by ID\n";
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
        std::cout << "--- Search Order ---\n";
        int id = readInt("Order ID: ", 0, 999999);
        const Order* order = deliveries.findOrder(id);
        if (order == nullptr) {
            std::cout << "No order with ID " << id << ".\n";
            return;
        }
        std::cout << order->toString() << "\n";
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
        std::vector<const Order*> orders = deliveries.ordersByPriority();
        if (orders.empty()) {
            std::cout << "No orders yet.\n";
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

    void notBuiltYet() const {
        std::cout << "This option is not built yet. It is coming in the next milestone.\n";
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
};
