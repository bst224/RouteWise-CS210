#pragma once

#include "ArrivalTimes.cpp"
#include "CostCalculator.cpp"
#include "DeliveryManager.cpp"
#include "DeliveryQueue.cpp"
#include "GuiStyle.cpp"
#include "MapView.cpp"
#include "RoadGraph.cpp"
#include "RoutePlanner.cpp"
#include "SampleData.cpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

// The window. It does the same jobs as the menu in Application.cpp, but with buttons.
// It has no data structures of its own. Every button calls the same classes the menu uses.
//
// ImGui draws the whole window again many times per second by calling draw().
// So the functions are in two groups:
//   draw...  show something on the screen, and call an action when a button is clicked
//   the rest are the actions. They do the work once, then save what the screen needs.
class Gui {
public:
    Gui() {
        loadSampleOrders(deliveries);
        loadRoadMap(roads);
        fillSettings();
        showAll();
        updateNumbers();
        say("Loaded " + std::to_string(deliveries.getOrders().size()) + " sample orders.",
            "linked list, in the order they were added");
    }

    // Draws one picture of the window.
    void draw() {
        const ImGuiViewport* screen = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(screen->WorkPos);
        ImGui::SetNextWindowSize(screen->WorkSize);
        ImGui::Begin("RouteWise", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
                                           | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus);
        drawTopBar();
        drawCards();

        // The page gets all the space except the status bar at the bottom
        float statusHeight = ImGui::GetTextLineHeightWithSpacing() * 2 + ImGui::GetStyle().ItemSpacing.y;
        ImGui::BeginChild("page", ImVec2(0, -statusHeight));
        switch (page) {
            case ORDERS:  drawOrders(); break;
            case MAP:     drawRouteMap(); break;
            case DRIVER:  drawDriver(); break;
            case HISTORY: drawHistory(); break;
            case COSTS:   drawCosts(); break;
        }
        ImGui::EndChild();

        ImGui::Separator();
        text(status);
        colorText(DIM_COLOR, "Behind the scenes: " + behindTheScenes);
        ImGui::End();
    }

private:
    enum Page { ORDERS, MAP, DRIVER, HISTORY, COSTS };
    enum Sort { BY_ADDED, BY_DEADLINE, BY_PRIORITY };

    // One stop on the driver page.
    struct DriverStop {
        std::string town;
        std::string arrival;
        bool late = false;
        std::vector<std::string> orders;   // one line of text for each order
    };

    // The same four objects the terminal version has
    DeliveryManager deliveries;
    RoadGraph roads;
    DeliveryQueue schedule;
    CostCalculator costs;

    // What the window is showing
    Page page = ORDERS;
    std::string status;
    std::string behindTheScenes;

    // Orders page. rows holds copies, so it stays safe when an order is deleted.
    std::vector<Order> rows;
    std::string filterNote;        // not empty when only some orders are showing
    bool showingRecord = false;    // true when the row is an old delivery record
    char searchBox[64] = "";
    int sortPicked = BY_ADDED;
    int priorityPicked = 0;        // 0 = all
    int orderToDelete = 0;         // the order we are asking about, 0 = none

    // Add and edit form
    bool formOpen = false;
    bool formJustOpened = false;
    int formId = 0;                // 0 = new order
    char formCustomer[64] = "";
    char formProduct[64] = "";
    char formDeadline[16] = "";
    int formTown = 0;
    int formPriority = 2;          // place in the list, so 2 means priority 3
    std::string formError;

    // Route, map and driver
    MapView map;
    bool routeBuilt = false;
    Route original;
    Route planned;
    Path trip;
    int tripFrom = 0;
    int tripTo = 4;
    std::vector<DriverStop> driverStops;

    // Savings for the stops still pending
    double milesBefore = 0;
    double milesAfter = 0;

    // Settings page
    char gasBox[32] = "";
    char mpgBox[32] = "";
    char speedBox[32] = "";
    std::string settingsError;

    // ---------------------------------------------------------------
    // Small helpers
    // ---------------------------------------------------------------

    // Sets the two lines at the bottom of the window.
    void say(const std::string& message, const std::string& how) {
        status = message;
        behindTheScenes = how;
    }

    static std::string number(double value, int decimals) {
        std::ostringstream out;
        out << std::fixed << std::setprecision(decimals) << value;
        return out.str();
    }

    static std::string money(double dollars) {
        return "$" + number(dollars, 2);
    }

    static std::string joinStops(const std::vector<std::string>& stops) {
        std::string result;
        for (size_t i = 0; i < stops.size(); i++) {
            result += (i == 0 ? "" : " -> ") + stops[i];
        }
        return result;
    }

    // Takes the spaces off both ends, so "   " counts as empty.
    static std::string trim(const std::string& words) {
        size_t first = words.find_first_not_of(" \t");
        if (first == std::string::npos) {
            return "";
        }
        size_t last = words.find_last_not_of(" \t");
        return words.substr(first, last - first + 1);
    }

    static bool isNumber(const std::string& words) {
        return !words.empty() && words.find_first_not_of("0123456789") == std::string::npos;
    }

    std::vector<std::string> placeNames() const {
        std::vector<std::string> names;
        for (int i = 0; i < roads.placeCount(); i++) {
            names.push_back(roads.nameOf(i));
        }
        return names;
    }

    // ---------------------------------------------------------------
    // Orders: the actions
    // ---------------------------------------------------------------

    // Copies a list of orders into the table.
    template <typename OrderPointer>
    void setRows(const std::vector<OrderPointer>& orders) {
        rows.clear();
        for (const Order* order : orders) {
            rows.push_back(*order);
        }
    }

    // Turns off any search or filter and shows every order.
    void showAll() {
        filterNote.clear();
        showingRecord = false;
        searchBox[0] = '\0';
        priorityPicked = 0;

        if (sortPicked == BY_DEADLINE) {
            setRows(deliveries.ordersByDeadline());
        } else if (sortPicked == BY_PRIORITY) {
            setRows(deliveries.ordersByPriority());
        } else {
            rows.clear();
            for (const LinkedList::Node* node = deliveries.getOrders().getHead(); node != nullptr; node = node->next) {
                rows.push_back(node->data);
            }
        }
    }

    void changeSort() {
        showAll();
        if (sortPicked == BY_DEADLINE) {
            say("Sorted by deadline.", "AVL tree in-order walk, O(n)");
        } else if (sortPicked == BY_PRIORITY) {
            say("Sorted by priority.", "merge sort, O(n log n)");
        } else {
            say("Showing orders as they were added.", "walks the linked list, O(n)");
        }
    }

    void filterByPriority() {
        int priority = priorityPicked;
        showAll();
        if (priority == 0) {
            say("Showing all orders.", "walks the list again, or the tree or the sort if one is picked");
            return;
        }
        priorityPicked = priority;
        setRows(deliveries.ordersWithPriority(priority));
        noteFilter();
        say("Showing priority " + std::to_string(priority) + " orders.",
            "merge sort, then binary search finds where priority " + std::to_string(priority) + " starts and ends");
    }

    void noteFilter() {
        filterNote = "Showing " + std::to_string(rows.size()) + " of "
                     + std::to_string(deliveries.getOrders().size()) + " orders.";
    }

    // Looks at what was typed: a number is an order ID, anything else is a customer name.
    void search() {
        std::string words = trim(searchBox);
        showAll();
        if (words.empty()) {
            say("Showing all orders.", "nothing was typed in the search box");
            return;
        }
        if (isNumber(words)) {
            searchById(words);
        } else {
            searchByCustomer(words);
        }
        if (!filterNote.empty()) {
            std::snprintf(searchBox, sizeof(searchBox), "%s", words.c_str());   // keep showing what was searched
        }
    }

    void searchById(const std::string& words) {
        int id = words.size() > 9 ? -1 : std::stoi(words);   // longer numbers don't fit in an int
        const Order* order = deliveries.findOrder(id);
        if (order != nullptr) {
            rows = {*order};
            noteFilter();
            say("Found order #" + words + ".", "hash table lookup by ID, O(1) on average");
            return;
        }

        // It may have been deleted after it was delivered, so check the history too
        const Order* record = deliveries.getHistory().find(id);
        if (record != nullptr) {
            rows = {*record};
            showingRecord = true;
            filterNote = "This order was deleted, but it is in the delivery history.";
            say("Order #" + words + " was deleted, but it was delivered.",
                "not in the hash table, so it searched the B-tree, O(log n)");
            return;
        }
        say("No order with ID " + words + ".", "checked the hash table, then the B-tree history");
    }

    void searchByCustomer(const std::string& name) {
        std::vector<const Order*> found = deliveries.findByCustomer(name);
        if (!found.empty()) {
            setRows(found);
            noteFilter();
            say("Found " + std::to_string(found.size()) + " order(s) for \"" + name + "\".",
                "treap search by customer name, O(log n) on average plus the matches");
        } else {
            say("No orders for \"" + name + "\".", "treap search by customer name, nothing matched");
        }
    }

    void openForm(int id) {
        Order order;   // a new order starts empty, with priority 3
        order.deadline = "12:00";
        if (id != 0) {
            const Order* found = deliveries.findOrder(id);
            if (found == nullptr) {
                return;
            }
            order = *found;
        }

        formId = id;
        std::snprintf(formCustomer, sizeof(formCustomer), "%s", order.customer.c_str());
        std::snprintf(formProduct, sizeof(formProduct), "%s", order.product.c_str());
        std::snprintf(formDeadline, sizeof(formDeadline), "%s", order.deadline.c_str());
        formPriority = order.priority - 1;
        formTown = 0;
        std::vector<std::string> towns = getTowns();
        for (int i = 0; i < static_cast<int>(towns.size()); i++) {
            if (towns[i] == order.destination) {
                formTown = i;
            }
        }
        formError.clear();
        formOpen = true;
        formJustOpened = true;
        orderToDelete = 0;
    }

    // Checks the form. If it's good, adds the order or saves the edit.
    void saveForm() {
        std::string customer = trim(formCustomer);
        std::string product = trim(formProduct);
        std::string deadline = trim(formDeadline);
        if (customer.empty() || product.empty()) {
            formError = "Enter a customer and a product.";
            return;
        }
        if (!isValidDeadline(deadline)) {
            formError = "Use the HH:MM format, like 09:30 or 14:00.";
            return;
        }
        std::string town = getTowns()[formTown];
        int priority = formPriority + 1;

        if (formId == 0) {
            int id = deliveries.addOrder(customer, town, product, priority, deadline);
            say("Order #" + std::to_string(id) + " added.",
                "saved to the linked list, hash table, AVL tree and treap, then pushed on the undo stack");
        } else {
            const Order* found = deliveries.findOrder(formId);
            if (found == nullptr) {
                return;
            }
            Order updated = *found;   // change a copy, so the manager can move it in the trees
            updated.customer = customer;
            updated.product = product;
            updated.destination = town;
            updated.priority = priority;
            updated.deadline = deadline;
            deliveries.editOrder(formId, updated);
            say("Order #" + std::to_string(formId) + " updated.",
                "found with the hash table, moved in the AVL tree and treap, old version pushed on the undo stack");
        }
        ordersChanged();
    }

    void deleteOrder() {
        int id = orderToDelete;
        if (deliveries.deleteOrder(id)) {
            say("Order #" + std::to_string(id) + " deleted. Use Undo to bring it back.",
                "removed from the list, hash table, AVL tree and treap, then pushed on the undo stack");
            ordersChanged();
        }
    }

    void undo() {
        std::string message = deliveries.undo();
        if (message.empty()) {
            say("Nothing to undo.", "the undo stack is empty");
            return;
        }
        say(message, "popped the newest change off the undo stack");
        ordersChanged();
    }

    // Runs after every add, edit, delete and undo. The old route may be wrong now,
    // so it is cleared and the driver never follows an old one.
    void ordersChanged() {
        if (routeBuilt) {
            status += " Build the route again, because the orders changed.";
        }
        routeBuilt = false;
        schedule.clear();
        map.routeLine.clear();
        map.stops.clear();
        map.stopsDone = 0;

        formOpen = false;
        orderToDelete = 0;
        showAll();
        updateNumbers();
    }

    // ---------------------------------------------------------------
    // Route, driver and costs: the actions
    // ---------------------------------------------------------------

    // Works out the savings and the driver's stops again. This runs Dijkstra many times,
    // so it only happens when something changes, not every time the window is drawn.
    void updateNumbers() {
        std::vector<std::string> towns = deliveries.pendingTowns();
        milesBefore = routeInOrder(roads, WAREHOUSE, towns).miles;
        milesAfter = bestRoute(roads, WAREHOUSE, towns).miles;
        updateDriverStops();
    }

    void updateDriverStops() {
        driverStops.clear();
        if (!routeBuilt) {
            return;
        }
        std::vector<int> times = arrivalTimes(roads, planned.stops, costs);
        std::vector<std::string> left = schedule.stops();
        size_t firstLeft = planned.stops.size() - 1 - left.size();   // where the driver is on the route

        for (size_t i = 0; i < left.size(); i++) {
            DriverStop stop;
            stop.town = left[i];
            int arrival = times[firstLeft + i];
            stop.arrival = toClock(arrival);
            for (const LinkedList::Node* node = deliveries.getOrders().getHead(); node != nullptr; node = node->next) {
                const Order& order = node->data;
                if (order.destination == stop.town && !order.delivered) {
                    stop.orders.push_back("#" + std::to_string(order.id) + "  " + order.customer + ", "
                                          + order.product + ", due " + order.deadline);
                    if (isLate(arrival, order.deadline)) {
                        stop.late = true;
                    }
                }
            }
            driverStops.push_back(stop);
        }
    }

    void buildRoute() {
        std::vector<std::string> towns = deliveries.pendingTowns();
        if (towns.empty()) {
            say("There are no pending deliveries, so there is nothing to plan.", "every order is already delivered");
            return;
        }
        original = routeInOrder(roads, WAREHOUSE, towns);
        planned = bestRoute(roads, WAREHOUSE, towns);
        routeBuilt = true;

        // The driver's schedule is every town on the route, without the warehouse at each end
        schedule.clear();
        for (size_t i = 1; i + 1 < planned.stops.size(); i++) {
            schedule.enqueue(planned.stops[i]);
        }

        // Follow the real roads between the stops, so the map shows every place the driver passes
        map.routeLine = {WAREHOUSE};
        for (size_t i = 0; i + 1 < planned.stops.size(); i++) {
            Path path = shortestPath(roads, planned.stops[i], planned.stops[i + 1]);
            map.routeLine.insert(map.routeLine.end(), path.places.begin() + 1, path.places.end());
        }
        map.stops = planned.stops;
        map.stopsDone = 0;
        clearTrip();
        updateNumbers();
        say("Route ready with " + std::to_string(schedule.size()) + " stops. You save "
                + number(original.miles - planned.miles, 1) + " miles.",
            "Dijkstra with a min-heap and nearest neighbor, then the stops went in the queue");
    }

    void findTrip() {
        std::string from = roads.nameOf(tripFrom);
        std::string to = roads.nameOf(tripTo);
        trip = shortestPath(roads, from, to);
        map.pathLine = trip.places;
        if (trip.miles == NO_PATH) {
            say("There is no road between " + from + " and " + to + ".", "Dijkstra on the road graph with a min-heap");
            return;
        }
        say(from + " to " + to + " is " + number(trip.miles, 1) + " miles.",
            "Dijkstra on the road graph with a min-heap");
    }

    void clearTrip() {
        trip = Path();
        map.pathLine.clear();
    }

    void markDelivered() {
        if (schedule.isEmpty()) {
            return;
        }
        std::string town = schedule.dequeue();
        int delivered = deliveries.markDeliveredAt(town);
        map.stopsDone++;
        showAll();
        updateNumbers();

        std::string message = "Delivered " + std::to_string(delivered) + " order(s) in " + town + ".";
        if (schedule.isEmpty()) {
            message += " All stops are done.";
        } else {
            message += " Next stop: " + schedule.peek() + ".";
        }
        say(message, "took the front stop off the queue and saved the delivery in the B-tree");
    }

    // Puts the current settings in the text boxes.
    void fillSettings() {
        std::snprintf(gasBox, sizeof(gasBox), "%.2f", costs.getGasPrice());
        std::snprintf(mpgBox, sizeof(mpgBox), "%.2f", costs.getMpg());
        std::snprintf(speedBox, sizeof(speedBox), "%.2f", costs.getSpeed());
    }

    // Reads a setting. Returns false if it isn't a normal number above 0.
    static bool readSetting(const char* box, double& value) {
        std::string words = trim(box);
        if (words.empty() || words.find_first_not_of("0123456789.") != std::string::npos) {
            return false;
        }
        char* end = nullptr;
        value = std::strtod(words.c_str(), &end);
        return *end == '\0' && value >= 0.01 && value <= 10000;
    }

    void saveSettings() {
        double gas = 0;
        double mpg = 0;
        double speed = 0;
        // Check all three first, so a bad one doesn't leave the others half saved
        if (!readSetting(gasBox, gas) || !readSetting(mpgBox, mpg) || !readSetting(speedBox, speed)) {
            settingsError = "Enter a number bigger than 0 in every box (0.01 to 10000).";
            return;
        }
        costs.setGasPrice(gas);
        costs.setMpg(mpg);
        costs.setSpeed(speed);
        settingsError.clear();
        fillSettings();
        updateNumbers();
        say("Settings saved.", "the cost calculator uses the new numbers for gas, minutes and arrival times");
    }

    // ---------------------------------------------------------------
    // Drawing: the parts that are always on the screen
    // ---------------------------------------------------------------

    void drawTopBar() {
        ImGui::AlignTextToFramePadding();
        boldText("RouteWise", 1.15f);
        drawTab("Orders", ORDERS);
        drawTab("Route Map", MAP);
        drawTab("Driver", DRIVER);
        drawTab("Delivery History", HISTORY);
        drawTab("Costs and Settings", COSTS);

        moveRight("Undo");
        if (ImGui::Button("Undo")) {
            undo();
        }
        ImGui::Separator();
    }

    // Puts the next button at the right edge, on the same line.
    static void moveRight(const char* label) {
        float width = ImGui::CalcTextSize(label).x + ImGui::GetStyle().FramePadding.x * 2;
        ImGui::SameLine();
        float space = ImGui::GetContentRegionAvail().x - width;
        if (space > 0) {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + space);
        }
    }

    void drawTab(const char* label, Page target) {
        bool selected = page == target;
        ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Button, selected ? DARK_BLUE : WINDOW_COLOR);
        ImGui::PushStyleColor(ImGuiCol_Text, selected ? BLUE : TEXT_COLOR);
        ImGui::PushStyleColor(ImGuiCol_Border, selected ? DARK_BLUE : WINDOW_COLOR);
        if (ImGui::Button(label)) {
            page = target;
            formOpen = false;
            orderToDelete = 0;
            showAll();   // a tab always opens with the full list
        }
        ImGui::PopStyleColor(3);
    }

    void drawCards() {
        double saved = milesBefore - milesAfter;
        float width = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x * 3) / 4;
        drawCard("Pending", std::to_string(deliveries.countPending()), width);
        ImGui::SameLine();
        drawCard("Delivered", std::to_string(deliveries.countDelivered()), width);
        ImGui::SameLine();
        drawCard("Miles saved", number(saved, 1), width);
        ImGui::SameLine();
        drawCard("Gas saved", money(costs.gasCost(saved)), width);
    }

    static void drawCard(const char* label, const std::string& value, float width) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, BOX_COLOR);
        ImGui::BeginChild(label, ImVec2(width, em() * 4.6f), ImGuiChildFlags_AlwaysUseWindowPadding,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        colorText(DIM_COLOR, label);
        boldText(value, 1.5f);
        ImGui::EndChild();
        ImGui::PopStyleColor();
    }

    // ---------------------------------------------------------------
    // Drawing: the Orders page
    // ---------------------------------------------------------------

    void drawOrders() {
        if (formOpen) {
            drawForm();
        }
        if (orderToDelete != 0) {
            drawDeleteQuestion();
        }
        drawOrderTools();
        if (!filterNote.empty()) {
            beginBox("filter");
            ImGui::AlignTextToFramePadding();
            text(filterNote);
            ImGui::SameLine();
            if (mainButton("Show all orders")) {
                showAll();
                say("Showing all orders.", "walks the list again, or the tree or the sort if one is picked");
            }
            endBox();
        }
        drawTable("orders", rows, !showingRecord);
    }

    void drawOrderTools() {
        static const std::vector<std::string> sorts = {"Order added", "Deadline", "Priority"};
        static const std::vector<std::string> priorities = {"All", "1", "2", "3", "4", "5"};

        beginField("Order ID or customer name", em() * 13);
        bool searched = ImGui::InputTextWithHint("##search", "1003 or Customer C", searchBox, sizeof(searchBox),
                                                 ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        searched = ImGui::Button("Search") || searched;
        endField();
        ImGui::SameLine();

        beginField("Sort by", em() * 8);
        bool sorted = dropdown("##sort", sortPicked, sorts);
        endField();
        ImGui::SameLine();

        beginField("Show priority", em() * 6);
        bool filtered = dropdown("##priority", priorityPicked, priorities);
        endField();

        moveRight("Add order");
        beginField(" ");
        if (mainButton("Add order")) {
            openForm(0);
        }
        endField();

        if (searched) {
            search();
        } else if (sorted) {
            changeSort();
        } else if (filtered) {
            filterByPriority();
        }
    }

    void drawForm() {
        static const std::vector<std::string> towns = getTowns();
        static const std::vector<std::string> priorities = {"1 (most urgent)", "2", "3", "4", "5 (least urgent)"};

        beginBox("form");
        boldText(formId == 0 ? "New order" : "Edit order #" + std::to_string(formId));

        beginField("Customer", em() * 16);
        if (formJustOpened) {
            ImGui::SetKeyboardFocusHere();
            formJustOpened = false;
        }
        bool typed = ImGui::InputText("##customer", formCustomer, sizeof(formCustomer));
        endField();
        ImGui::SameLine();
        beginField("Product", em() * 16);
        typed = ImGui::InputText("##product", formProduct, sizeof(formProduct)) || typed;
        endField();

        beginField("Town", em() * 10);
        dropdown("##town", formTown, towns);
        endField();
        ImGui::SameLine();
        beginField("Priority", em() * 10);
        dropdown("##formPriority", formPriority, priorities);
        endField();
        ImGui::SameLine();
        beginField("Deadline (HH:MM, 24-hour)", em() * 11);
        typed = ImGui::InputText("##deadline", formDeadline, sizeof(formDeadline)) || typed;
        endField();

        if (typed) {
            formError.clear();
        }
        if (!formError.empty()) {
            colorText(RED, formError);
        }
        bool save = mainButton("Save order");
        ImGui::SameLine();
        bool cancel = ImGui::Button("Cancel");
        endBox();

        if (save) {
            saveForm();
        } else if (cancel) {
            formOpen = false;
        }
    }

    void drawDeleteQuestion() {
        beginBox("delete");
        boldText("Delete order #" + std::to_string(orderToDelete) + "?");
        colorText(DIM_COLOR, "You can bring it back with Undo.");
        bool yes = ImGui::Button("Delete it");
        ImGui::SameLine();
        bool no = ImGui::Button("Keep it");
        endBox();

        if (yes) {
            deleteOrder();
        } else if (no) {
            orderToDelete = 0;
        }
    }

    // A table of orders. The Orders page and the history page both use it.
    void drawTable(const char* name, const std::vector<Order>& orders, bool withButtons) {
        // Remember the click and act after the loop, because the action changes the list
        int editId = 0;
        int deleteId = 0;

        float height = ImGui::GetContentRegionAvail().y;
        if (height < em() * 10) {
            height = em() * 10;
        }
        ImGuiTableFlags flags = ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingStretchProp;
        if (ImGui::BeginTable(name, withButtons ? 8 : 7, flags, ImVec2(0, height))) {
            ImGui::TableSetupScrollFreeze(0, 1);   // the titles stay when you scroll
            ImGui::TableSetupColumn("ID", 0, 1.1f);
            ImGui::TableSetupColumn("Customer", 0, 2.4f);
            ImGui::TableSetupColumn("Town", 0, 2.2f);
            ImGui::TableSetupColumn("Product", 0, 2.8f);
            ImGui::TableSetupColumn("Due", 0, 1.1f);
            ImGui::TableSetupColumn("Priority", 0, 1.2f);
            ImGui::TableSetupColumn("Status", 0, 1.7f);
            if (withButtons) {
                ImGui::TableSetupColumn(" ", ImGuiTableColumnFlags_WidthFixed);
            }
            ImGui::PushStyleColor(ImGuiCol_Text, DIM_COLOR);
            ImGui::TableHeadersRow();
            ImGui::PopStyleColor();

            for (const Order& order : orders) {
                ImGui::PushID(order.id);
                ImGui::TableNextRow();
                for (const std::string& cell : {std::to_string(order.id), order.customer, order.destination,
                                                order.product, order.deadline, std::to_string(order.priority)}) {
                    ImGui::TableNextColumn();
                    ImGui::AlignTextToFramePadding();
                    text(cell);
                }
                ImGui::TableNextColumn();
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() + ImGui::GetStyle().FramePadding.y);
                if (order.delivered) {
                    badge("Delivered", DARK_GREEN, GREEN);
                } else {
                    badge("Pending", BOX_COLOR, DIM_COLOR);
                }
                if (withButtons) {
                    ImGui::TableNextColumn();
                    if (ImGui::Button("Edit")) {
                        editId = order.id;
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Delete")) {
                        deleteId = order.id;
                    }
                }
                ImGui::PopID();
            }
            if (orders.empty()) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                colorText(DIM_COLOR, "No orders to show.");
            }
            ImGui::EndTable();
        }

        if (editId != 0) {
            openForm(editId);
        } else if (deleteId != 0) {
            orderToDelete = deleteId;
            formOpen = false;
        }
    }

    // ---------------------------------------------------------------
    // Drawing: the other pages
    // ---------------------------------------------------------------

    void drawRouteMap() {
        std::vector<std::string> places = placeNames();

        beginField(" ");
        if (mainButton("Build route")) {
            buildRoute();
        }
        endField();
        ImGui::SameLine(0, em() * 2);
        beginField("From", em() * 9);
        dropdown("##from", tripFrom, places);
        endField();
        ImGui::SameLine();
        beginField("To", em() * 9);
        dropdown("##to", tripTo, places);
        ImGui::SameLine();
        if (ImGui::Button("Find shortest path")) {
            findTrip();
        }
        endField();

        if (!trip.places.empty()) {
            beginBox("trip");
            wrappedText(ORANGE, joinStops(trip.places));
            ImGui::AlignTextToFramePadding();
            text(number(trip.miles, 1) + " miles, about " + number(costs.minutes(trip.miles), 0) + " minutes");
            ImGui::SameLine();
            if (ImGui::Button("Clear path")) {
                clearTrip();
                say("Path cleared.", "only the drawing changed");
            }
            endBox();
        }
        if (routeBuilt) {
            beginBox("route");
            wrappedText(DIM_COLOR, "Original, " + number(original.miles, 1) + " miles: " + joinStops(original.stops));
            wrappedText(BLUE, "Planned, " + number(planned.miles, 1) + " miles: " + joinStops(planned.stops));
            text("You save " + number(original.miles - planned.miles, 1) + " miles.");
            endBox();
        }
        map.draw(roads);
    }

    void drawDriver() {
        if (!routeBuilt) {
            text("No stops scheduled. Build the route first.");
            if (mainButton("Build route")) {
                buildRoute();
            }
            return;
        }

        int total = static_cast<int>(planned.stops.size()) - 2;
        int done = total - schedule.size();
        std::string progress = std::to_string(done) + " of " + std::to_string(total) + " stops done";
        colorText(DIM_COLOR, "The driver leaves the " + WAREHOUSE + " at " + toClock(START_TIME) + ".");
        ImGui::ProgressBar(static_cast<float>(done) / static_cast<float>(total), ImVec2(-1, 0), progress.c_str());

        if (driverStops.empty()) {
            colorText(GREEN, "All stops are done. The driver heads back to the " + WAREHOUSE + ".");
            return;
        }

        bool delivered = false;
        for (size_t i = 0; i < driverStops.size(); i++) {
            const DriverStop& stop = driverStops[i];
            bool next = i == 0;
            beginBox(stop.town.c_str(), next ? DARK_BLUE : BOX_COLOR);
            boldText(next ? "Next stop: " + stop.town : stop.town, next ? 1.4f : 1.0f);
            for (const std::string& order : stop.orders) {
                colorText(next ? TEXT_COLOR : DIM_COLOR, order);
            }
            text("Arrives " + stop.arrival);
            ImGui::SameLine();
            if (stop.late) {
                badge("Late", DARK_RED, RED);
            } else {
                badge("On time", DARK_GREEN, GREEN);
            }
            if (next && mainButton("Mark delivered")) {
                delivered = true;
            }
            endBox();
        }
        if (delivered) {   // after the loop, because it changes driverStops
            markDelivered();
        }
    }

    void drawHistory() {
        const DeliveryHistory& history = deliveries.getHistory();
        if (history.isEmpty()) {
            text("Nothing has been delivered yet.");
            return;
        }
        colorText(DIM_COLOR, "Every completed delivery is saved here, even if the order is deleted later.");
        text("Total: " + std::to_string(history.size()) + " delivered");
        std::vector<Order> records;
        for (const Order* order : history.inOrder()) {
            records.push_back(*order);
        }
        drawTable("history", records, false);
    }

    void drawCosts() {
        beginBox("settings");
        boldText("Settings");
        beginField("Gas price ($ per gallon)", em() * 11);
        bool typed = ImGui::InputText("##gas", gasBox, sizeof(gasBox));
        endField();
        ImGui::SameLine();
        beginField("Miles per gallon", em() * 11);
        typed = ImGui::InputText("##mpg", mpgBox, sizeof(mpgBox)) || typed;
        endField();
        ImGui::SameLine();
        beginField("Average speed (mph)", em() * 11);
        typed = ImGui::InputText("##speed", speedBox, sizeof(speedBox)) || typed;
        endField();
        if (typed) {
            settingsError.clear();
        }
        if (!settingsError.empty()) {
            colorText(RED, settingsError);
        }
        if (mainButton("Save settings")) {
            saveSettings();
        }
        endBox();

        if (milesBefore <= 0) {
            text("There are no pending deliveries, so there is nothing to compare.");
            return;
        }
        double saved = milesBefore - milesAfter;
        if (ImGui::BeginTable("costs", 4, ImGuiTableFlags_BordersInnerH)) {
            ImGui::TableSetupColumn("Route");
            ImGui::TableSetupColumn("Miles");
            ImGui::TableSetupColumn("Minutes");
            ImGui::TableSetupColumn("Gas cost");
            ImGui::PushStyleColor(ImGuiCol_Text, DIM_COLOR);
            ImGui::TableHeadersRow();
            ImGui::PopStyleColor();
            drawCostRow("Original", milesBefore, TEXT_COLOR);
            drawCostRow("Planned", milesAfter, TEXT_COLOR);
            drawCostRow("Saved", saved, GREEN);
            ImGui::EndTable();
        }
        text("The planned route drives " + number(saved / milesBefore * 100, 2) + "% fewer miles.");
        colorText(DIM_COLOR, "This covers the " + std::to_string(deliveries.pendingTowns().size())
                             + " stops that are still pending.");
    }

    void drawCostRow(const std::string& label, double miles, const ImVec4& color) const {
        ImGui::TableNextRow();
        for (const std::string& cell : {label, number(miles, 1), number(costs.minutes(miles), 0),
                                        money(costs.gasCost(miles))}) {
            ImGui::TableNextColumn();
            colorText(color, cell);
        }
    }
};
