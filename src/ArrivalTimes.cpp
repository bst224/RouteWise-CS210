#pragma once

#include "CostCalculator.cpp"
#include "RoutePlanner.cpp"

#include <cmath>
#include <string>
#include <vector>

// Works out what time the driver gets to each stop.
// Times are kept as minutes since midnight, so 09:00 is 540.
// The start time is fixed. It does not look at the computer's clock.

const int START_TIME = 9 * 60;   // the driver leaves at 09:00

// "09:30" -> 570. The text must already be a valid deadline.
int toMinutes(const std::string& time) {
    int hours = (time[0] - '0') * 10 + (time[1] - '0');
    int minutes = (time[3] - '0') * 10 + (time[4] - '0');
    return hours * 60 + minutes;
}

// 570 -> "09:30". Adds the number of days if it goes past midnight.
std::string toClock(int totalMinutes) {
    int days = totalMinutes / (24 * 60);
    int hours = totalMinutes / 60 % 24;
    int minutes = totalMinutes % 60;

    std::string text = (hours < 10 ? "0" : "") + std::to_string(hours) + ":"
                       + (minutes < 10 ? "0" : "") + std::to_string(minutes);
    if (days > 0) {
        text += " (+" + std::to_string(days) + " day)";
    }
    return text;
}

// Arrival time for every stop on a route, in the same order as the stops.
// arrival = start time + (miles driven so far / speed) * 60
std::vector<int> arrivalTimes(const RoadGraph& graph, const std::vector<std::string>& stops,
                              const CostCalculator& costs) {
    std::vector<int> times;
    double miles = 0;
    for (size_t i = 0; i < stops.size(); i++) {
        if (i > 0) {
            miles += milesBetween(graph, stops[i - 1], stops[i]);
        }
        times.push_back(static_cast<int>(std::lround(START_TIME + costs.minutes(miles))));
    }
    return times;
}

// Arriving exactly at the deadline still counts as on time.
bool isLate(int arrival, const std::string& deadline) {
    return arrival > toMinutes(deadline);
}
