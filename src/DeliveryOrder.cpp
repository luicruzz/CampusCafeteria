#include "DeliveryOrder.h"
#include <ostream>
#include <climits>

using namespace std;

DeliveryOrder::DeliveryOrder(const char* customer, const char* destination, const char* location,
                             int level, int loadedId)
    : Order(customer, loadedId), priority(level) {
    const char* normalized = normalizeBuilding(destination);
    copyText(building, normalized == nullptr ? "" : normalized, TEXT_SIZE);
    copyText(room, location, ROOM_SIZE);
}

const char* DeliveryOrder::getType() const { return "DELIVERY"; }
const char* DeliveryOrder::getBuilding() const { return building; }
int DeliveryOrder::getPriority() const { return priority; }
void DeliveryOrder::getRoomOrTable(char* result, int capacity) const { copyText(result, room, capacity); }

void DeliveryOrder::printDetails(ostream& out) const {
    out << "Building: " << building << " | Room/office: " << (room[0] == '\0' ? "N/A" : room)
        << " | Priority: " << priority << '\n';
}

bool DeliveryOrder::setDestination(const char* destination, const char* location, int level) {
    const char* normalized = normalizeBuilding(destination);
    bool changed = getStatus() == PENDING && normalized != nullptr
        && validText(location, ROOM_SIZE, true) && level >= 0;
    if (changed) {
        copyText(building, normalized, TEXT_SIZE);
        copyText(room, location, ROOM_SIZE);
        priority = level;
    }
    return changed;
}

bool DeliveryOrder::editDetails() {
    char destination[TEXT_SIZE];
    char location[ROOM_SIZE];
    int level = 0;
    bool changed = getStatus() == PENDING && readBuilding(destination)
        && readText("Room/office (Enter if not needed): ", location, ROOM_SIZE, true)
        && readInt("Priority (higher number means higher priority): ", 0, INT_MAX, level);
    if (changed) changed = setDestination(destination, location, level);
    return changed;
}
