#include "DineInOrder.h"
#include <ostream>
#include <cstdio>
#include <climits>

using namespace std;

DineInOrder::DineInOrder(const char* customer, int table, int loadedId)
    : Order(customer, loadedId), tableNumber(table) {}

const char* DineInOrder::getType() const { return "DINE_IN"; }
const char* DineInOrder::getBuilding() const { return "Cafeteria-Lunch"; }
int DineInOrder::getPriority() const { return 0; }

void DineInOrder::getRoomOrTable(char* result, int capacity) const {
    snprintf(result, capacity, "%d", tableNumber);
}

void DineInOrder::printDetails(ostream& out) const { out << "Table: " << tableNumber << '\n'; }

bool DineInOrder::editDetails() {
    int table = 0;
    bool changed = getStatus() == PENDING && readInt("New table number: ", 1, INT_MAX, table);
    if (changed) tableNumber = table;
    return changed;
}
