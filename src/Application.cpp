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
            int choice = readInt("Enter choice: ", 0, 11);
            std::cout << "\n";

            switch (choice) {
                case 1:  addOrder(); break;
                case 2:  viewAllOrders(); break;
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
        std::cout << " 7. Shortest path between two places\n";
        std::cout << " 8. Build delivery route\n";
        std::cout << " 9. Driver schedule / complete next delivery\n";
        std::cout << "10. Cost report\n";
        std::cout << "11. Settings (gas price, MPG, speed)\n";
        std::cout << " 0. Exit\n";
    }

    void addOrder() {
        std::cout << "--- Add Order ---\n";
        std::string customer = readLine("Customer name: ");
        std::string product = readLine("Product: ");

        // Destination has to be a town on the map, so pick it from a list
        std::vector<std::string> towns = getTowns();
        std::cout << "Destination:\n";
        for (size_t i = 0; i < towns.size(); i++) {
            std::cout << "  " << (i + 1) << ". " << towns[i] << "\n";
        }
        int townChoice = readInt("Pick a town: ", 1, static_cast<int>(towns.size()));
        std::string destination = towns[townChoice - 1];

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

    void notBuiltYet() const {
        std::cout << "This option is not built yet. It is coming in the next milestone.\n";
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
