#pragma once

#include "GuiStyle.cpp"
#include "RoadGraph.cpp"
#include "SampleData.cpp"

#include <sstream>
#include <string>
#include <vector>

// Draws the road map. The roads and miles come from the RoadGraph.
// Only the spot where each place is drawn is set here.
class MapView {
public:
    std::vector<std::string> routeLine;   // every place the planned route drives through (blue)
    std::vector<std::string> pathLine;    // the shortest path the user asked for (orange)
    std::vector<std::string> stops;       // the planned stops in order, to number them
    int stopsDone = 0;                    // how many of those stops are delivered (green)

    void draw(const RoadGraph& graph) {
        // Fit the map in the space that's left, but never make it too small to read
        ImVec2 space = ImGui::GetContentRegionAvail();
        zoom = space.x / WIDTH < space.y / HEIGHT ? space.x / WIDTH : space.y / HEIGHT;
        float smallest = em() / 26;
        if (zoom < smallest) {
            zoom = smallest;
        }
        corner = ImGui::GetCursorScreenPos();
        if (space.x > WIDTH * zoom) {
            corner.x += (space.x - WIDTH * zoom) / 2;   // center it
        }
        ImGui::Dummy(ImVec2(WIDTH * zoom, HEIGHT * zoom));

        drawRoads(graph);
        drawLine(routeLine, BLUE);
        drawLine(pathLine, ORANGE);
        drawMiles(graph);
        drawPlaces(graph);
    }

private:
    static constexpr float WIDTH = 680;
    static constexpr float HEIGHT = 360;

    // Where a place goes on the map, and where its name goes next to it.
    struct Spot {
        const char* name;
        float x, y;
        float nameX, nameY;
    };

    const std::vector<Spot> spots = {
        {"Warehouse", 70, 190, 0, 30},      {"La Mesa", 250, 225, 4, -28},
        {"Lemon Grove", 190, 310, 0, 30},   {"Spring Valley", 390, 300, 0, 30},
        {"El Cajon", 440, 160, 56, 4},      {"Santee", 410, 50, 0, -28},
        {"Lakeside", 590, 75, 0, -28},
    };

    ImVec2 corner;     // top left of the map on the screen
    float zoom = 1;

    const Spot* findSpot(const std::string& name) const {
        for (const Spot& spot : spots) {
            if (name == spot.name) {
                return &spot;
            }
        }
        return nullptr;
    }

    ImVec2 onScreen(float x, float y) const {
        return ImVec2(corner.x + x * zoom, corner.y + y * zoom);
    }

    // Text with its middle at this point. The background keeps it easy to read over a line.
    void centerText(ImVec2 middle, const std::string& words, const ImVec4& color, bool background) const {
        ImVec2 size = ImGui::CalcTextSize(words.c_str());
        ImVec2 start(middle.x - size.x / 2, middle.y - size.y / 2);
        ImDrawList* pen = ImGui::GetWindowDrawList();
        if (background) {
            pen->AddRectFilled(ImVec2(start.x - 4, start.y), ImVec2(start.x + size.x + 4, start.y + size.y),
                               ImGui::GetColorU32(WINDOW_COLOR), 4);
        }
        pen->AddText(start, ImGui::GetColorU32(color), words.c_str());
    }

    void connect(const std::string& from, const std::string& to, const ImVec4& color, float width) const {
        const Spot* a = findSpot(from);
        const Spot* b = findSpot(to);
        if (a != nullptr && b != nullptr) {
            ImGui::GetWindowDrawList()->AddLine(onScreen(a->x, a->y), onScreen(b->x, b->y),
                                                ImGui::GetColorU32(color), width * zoom);
        }
    }

    void drawRoads(const RoadGraph& graph) const {
        for (int i = 0; i < graph.placeCount(); i++) {
            for (const RoadGraph::Road& road : graph.roadsFrom(i)) {
                if (i < road.to) {   // each road is stored both ways, so draw it once
                    connect(graph.nameOf(i), graph.nameOf(road.to), ROAD_COLOR, 1.2f);
                }
            }
        }
    }

    void drawLine(const std::vector<std::string>& places, const ImVec4& color) const {
        for (size_t i = 0; i + 1 < places.size(); i++) {
            connect(places[i], places[i + 1], color, 4);
        }
    }

    // The miles in the middle of each road
    void drawMiles(const RoadGraph& graph) const {
        for (int i = 0; i < graph.placeCount(); i++) {
            for (const RoadGraph::Road& road : graph.roadsFrom(i)) {
                const Spot* a = findSpot(graph.nameOf(i));
                const Spot* b = findSpot(graph.nameOf(road.to));
                if (i < road.to && a != nullptr && b != nullptr) {
                    std::ostringstream miles;
                    miles << road.miles;
                    centerText(onScreen((a->x + b->x) / 2, (a->y + b->y) / 2), miles.str(), DIM_COLOR, true);
                }
            }
        }
    }

    void drawPlaces(const RoadGraph& graph) const {
        for (int i = 0; i < graph.placeCount(); i++) {
            const Spot* spot = findSpot(graph.nameOf(i));
            if (spot == nullptr) {
                continue;
            }
            int number = stopNumber(spot->name);
            ImVec4 color = STOP_BLUE;
            std::string label = number > 0 ? std::to_string(number) : "";
            if (spot->name == WAREHOUSE) {
                color = ROAD_COLOR;
                label = "W";
            } else if (number > 0 && number <= stopsDone) {
                color = STOP_GREEN;
            }

            ImVec2 middle = onScreen(spot->x, spot->y);
            centerText(onScreen(spot->x + spot->nameX, spot->y + spot->nameY), spot->name, TEXT_COLOR, true);
            ImGui::GetWindowDrawList()->AddCircleFilled(middle, 15 * zoom, ImGui::GetColorU32(color));
            centerText(middle, label, WHITE, false);
        }
    }

    // 1 for the first stop, 2 for the second. 0 if this place isn't a stop.
    int stopNumber(const std::string& name) const {
        for (size_t i = 1; i + 1 < stops.size(); i++) {
            if (stops[i] == name) {
                return static_cast<int>(i);
            }
        }
        return 0;
    }
};
