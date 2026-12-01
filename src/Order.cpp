#include "Order.h"
#include <cstring>
#include <climits>
#include <ostream>

using namespace std;

int Order::lastId = 0;

bool parseStatus(const char* text, OrderStatus& status) {
    bool valid = true;
    if (strcmp(text, "PENDING") == 0) status = PENDING;
    else if (strcmp(text, "IN_PROGRESS") == 0) status = IN_PROGRESS;
    else if (strcmp(text, "COMPLETED") == 0) status = COMPLETED;
    else if (strcmp(text, "CANCELED") == 0) status = CANCELED;
    else valid = false;
    return valid;
}

Order::Order(const char* customer, int loadedId) : status(PENDING) {
    if (loadedId > 0) {
        orderId = loadedId;
        if (loadedId > lastId) lastId = loadedId;
    } else {
        orderId = canGenerateId() ? ++lastId : 0;
    }
    copyText(customerName, customer, TEXT_SIZE);
}

Order::~Order() {}
bool Order::canGenerateId() { return lastId < INT_MAX; }
int Order::getId() const { return orderId; }
const char* Order::getCustomer() const { return customerName; }
OrderStatus Order::getStatus() const { return status; }
void Order::setStatus(OrderStatus newStatus) { status = newStatus; }
int Order::getItemCount() const { return items.size(); }
const ListNode<OrderItem>* Order::getItems() const { return items.getHead(); }

const char* Order::getStatusName() const {
    const char* result = "PENDING";
    if (status == IN_PROGRESS) result = "IN_PROGRESS";
    if (status == COMPLETED) result = "COMPLETED";
    if (status == CANCELED) result = "CANCELED";
    return result;
}

bool Order::setCustomer(const char* customer) {
    bool changed = status == PENDING && validText(customer, TEXT_SIZE);
    if (changed) copyText(customerName, customer, TEXT_SIZE);
    return changed;
}

bool Order::addItem(const OrderItem& item) {
    bool added = status == PENDING && item.isValid() && items.size() < MAX_ITEMS;
    if (added) items.pushBack(item);
    return added;
}

bool Order::editItem(int index, const OrderItem& item) {
    OrderItem* previous = items.getAt(index);
    bool changed = status == PENDING && previous != nullptr && item.isValid();
    if (changed) *previous = item;
    return changed;
}

bool Order::removeItem(int index) {
    // an order must keep at least one item
    return status == PENDING && items.size() > 1 && items.removeAt(index);
}

long long Order::getSubtotalCents() const {
    long long total = 0;
    for (const ListNode<OrderItem>* node = items.getHead(); node != nullptr; node = node->next) {
        total += node->data.getSubtotalCents();
    }
    return total;
}

long long Order::getTaxCents() const {
    long long total = 0;
    for (const ListNode<OrderItem>* node = items.getHead(); node != nullptr; node = node->next) {
        total += node->data.getTaxCents();
    }
    return total;
}

long long Order::getTotalCents() const { return getSubtotalCents() + getTaxCents(); }

void Order::printReceipt(ostream& out) const {
    out << "\n=== ORDER " << orderId << " | " << getType() << " | " << getStatusName() << " ===\n";
    out << "Customer: " << customerName << '\n';
    // each order type prints its own details
    printDetails(out);
    int index = 1;
    for (const ListNode<OrderItem>* node = items.getHead(); node != nullptr; node = node->next) {
        node->data.print(out, index++);
    }
    out << "Subtotal: $";
    printMoney(out, getSubtotalCents());
    out << "\nTax: $";
    printMoney(out, getTaxCents());
    out << "\nTotal: $";
    printMoney(out, getTotalCents());
    out << '\n';
}

void Order::printSummary(ostream& out) const {
    out << "Order " << orderId << " | " << getType() << " | " << getStatusName()
        << " | " << customerName << " | Total: $";
    printMoney(out, getTotalCents());
    out << '\n';
}
