#pragma once

#include "MinHeap.cpp"
#include "RoadGraph.cpp"

#include <limits>
#include <string>
#include <vector>

// Shortest paths (Dijkstra) and the delivery route (nearest neighbor).

const double NO_PATH = -1;

// The shortest way between two places.
struct Path {
    double miles = NO_PATH;            // NO_PATH if there is no way to get there
    std::vector<std::string> places;   // start, the towns in between, end
};

// A full delivery route: starts and ends at the warehouse.
struct Route {
    std::vector<std::string> stops;    // warehouse, each town once, warehouse
    double miles = 0;
};

// Dijkstra's algorithm from one place.
// Fills distance[i] with the shortest miles to place i, and previous[i] with the place
// right before it on that path. O((V + E) log V) with the min-heap.
void dijkstra(const RoadGraph& graph, int start, std::vector<double>& distance, std::vector<int>& previous) {
    const double infinity = std::numeric_limits<double>::infinity();
    distance.assign(graph.placeCount(), infinity);
    previous.assign(graph.placeCount(), -1);

    MinHeap heap;
    distance[start] = 0;
    heap.push({0, start});

    while (!heap.isEmpty()) {
        HeapItem closest = heap.pop();
        if (closest.distance > distance[closest.place]) {
            continue;   // an old, longer entry for a place we already finished
        }
        for (const RoadGraph::Road& road : graph.roadsFrom(closest.place)) {
            double newDistance = closest.distance + road.miles;
            if (newDistance < distance[road.to]) {
                distance[road.to] = newDistance;
                previous[road.to] = closest.place;
                heap.push({newDistance, road.to});
            }
        }
    }
}

Path shortestPath(const RoadGraph& graph, const std::string& from, const std::string& to) {
    Path path;
    int start = graph.indexOf(from);
    int end = graph.indexOf(to);
    if (start == -1 || end == -1) {
        return path;
    }

    std::vector<double> distance;
    std::vector<int> previous;
    dijkstra(graph, start, distance, previous);
    if (distance[end] == std::numeric_limits<double>::infinity()) {
        return path;
    }

    // Walk back from the end using previous[], then flip it so it reads start -> end
    std::vector<std::string> backwards;
    for (int place = end; place != -1; place = previous[place]) {
        backwards.push_back(graph.nameOf(place));
    }
    for (int i = static_cast<int>(backwards.size()) - 1; i >= 0; i--) {
        path.places.push_back(backwards[i]);
    }
    path.miles = distance[end];
    return path;
}

double milesBetween(const RoadGraph& graph, const std::string& from, const std::string& to) {
    return shortestPath(graph, from, to).miles;
}

// Visits the towns in the order given, starting and ending at home.
Route routeInOrder(const RoadGraph& graph, const std::string& home, const std::vector<std::string>& towns) {
    Route route;
    route.stops.push_back(home);
    for (const std::string& town : towns) {
        route.stops.push_back(town);
    }
    route.stops.push_back(home);

    for (size_t i = 0; i + 1 < route.stops.size(); i++) {
        route.miles += milesBetween(graph, route.stops[i], route.stops[i + 1]);
    }
    return route;
}

// Nearest neighbor: from where the driver is, always go to the closest town not visited yet.
// It's a greedy algorithm, so it's fast but not always the best possible route.
Route nearestNeighborRoute(const RoadGraph& graph, const std::string& home, const std::vector<std::string>& towns) {
    std::vector<std::string> left = towns;
    std::vector<std::string> order;
    std::string current = home;

    while (!left.empty()) {
        int closest = 0;
        double closestMiles = milesBetween(graph, current, left[0]);
        for (int i = 1; i < static_cast<int>(left.size()); i++) {
            double miles = milesBetween(graph, current, left[i]);
            if (miles < closestMiles) {
                closest = i;
                closestMiles = miles;
            }
        }
        current = left[closest];
        order.push_back(current);
        left.erase(left.begin() + closest);
    }
    return routeInOrder(graph, home, order);
}

// The planned route: nearest neighbor, unless the original order happens to be shorter.
Route bestRoute(const RoadGraph& graph, const std::string& home, const std::vector<std::string>& towns) {
    Route greedy = nearestNeighborRoute(graph, home, towns);
    Route original = routeInOrder(graph, home, towns);
    return greedy.miles <= original.miles ? greedy : original;
}
