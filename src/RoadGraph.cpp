#pragma once

#include <string>
#include <vector>

// Weighted, undirected graph of the road map.
// Places (the warehouse and the towns) are vertices, roads are edges, and the weight is miles.
// Stored as an adjacency list: each place keeps a list of the roads that leave it.
class RoadGraph {
public:
    struct Road {
        int to;         // index of the place at the other end
        double miles;
    };

    // Adds a place and returns its index. If it's already there, returns the old index.
    int addPlace(const std::string& name) {
        int existing = indexOf(name);
        if (existing != -1) {
            return existing;
        }
        names.push_back(name);
        roads.push_back({});
        return static_cast<int>(names.size()) - 1;
    }

    // Adds a two-way road. Returns false if a place is missing or miles isn't positive.
    bool addRoad(const std::string& a, const std::string& b, double miles) {
        int from = indexOf(a);
        int to = indexOf(b);
        if (from == -1 || to == -1 || from == to || miles <= 0) {
            return false;
        }
        roads[from].push_back({to, miles});
        roads[to].push_back({from, miles});
        return true;
    }

    // Returns the index of a place, or -1 if it isn't on the map. O(V)
    int indexOf(const std::string& name) const {
        for (int i = 0; i < placeCount(); i++) {
            if (names[i] == name) {
                return i;
            }
        }
        return -1;
    }

    const std::string& nameOf(int index) const {
        return names[index];
    }

    const std::vector<Road>& roadsFrom(int index) const {
        return roads[index];
    }

    int placeCount() const {
        return static_cast<int>(names.size());
    }

private:
    std::vector<std::string> names;
    std::vector<std::vector<Road>> roads;
};
