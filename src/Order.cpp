#pragma once

#include <cctype>
#include <string>

// One delivery order.
struct Order {
    int id = 0;
    std::string customer;
    std::string destination;   // must be a town on the road map
    std::string product;
    int priority = 3;          // 1 = most urgent, 5 = least urgent
    std::string deadline;      // "HH:MM", 24-hour time
    bool delivered = false;

    // Prints the order on one line, for lists and search results.
    std::string toString() const {
        std::string line = "#" + std::to_string(id) + "  " + customer + "  ->  " + destination
                           + "  |  " + product
                           + "  |  priority " + std::to_string(priority)
                           + "  |  by " + deadline;
        if (delivered) {
            line += "  |  DELIVERED";
        }
        return line;
    }
};

// Returns true if text is a valid 24-hour time like "09:30" or "14:00".
bool isValidDeadline(const std::string& text) {
    // Expected format: two digits, a colon, two digits
    if (text.size() != 5 || text[2] != ':') {
        return false;
    }
    for (int i : {0, 1, 3, 4}) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }

    int hours = (text[0] - '0') * 10 + (text[1] - '0');
    int minutes = (text[3] - '0') * 10 + (text[4] - '0');
    return hours <= 23 && minutes <= 59;
}
