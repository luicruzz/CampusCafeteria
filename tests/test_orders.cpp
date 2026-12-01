#include <iostream>
#include <cassert>
#include <cstring>
#include "DineInOrder.h"
#include "DeliveryOrder.h"

using namespace std;

int main() {
    // a loaded ID sets the starting point for new orders
    DineInOrder* dineIn = new DineInOrder("Alex Rivera", 4, 2001);
    DeliveryOrder* delivery = new DeliveryOrder("Sam Torres", "Ingenieria", "204", 4);

    assert(dineIn->getId() == 2001);
    assert(delivery->getId() == 2002);
    assert(dineIn->getStatus() == PENDING);
    assert(delivery->getStatus() == PENDING);
    assert(strcmp(dineIn->getType(), "DINE_IN") == 0);
    assert(strcmp(delivery->getType(), "DELIVERY") == 0);

    assert(dineIn->addItem(OrderItem("Chicken sandwich", MEAL, 850, 1)));
    assert(dineIn->addItem(OrderItem("Iced tea", BEVERAGE, 200, 2)));
    assert(delivery->addItem(OrderItem("Pizza slice", MEAL, 350, 2)));
    assert(delivery->addItem(OrderItem("Chips", PACKAGED, 175, 1)));

    // the order adds up the subtotal and tax of its items
    assert(dineIn->getSubtotalCents() == 1250);
    assert(dineIn->getTaxCents() == 76);
    assert(dineIn->getTotalCents() == 1326);
    assert(delivery->getSubtotalCents() == 875);
    assert(delivery->getTaxCents() == 68);
    assert(delivery->getTotalCents() == 943);

    // changing an item also changes the order total
    assert(dineIn->setCustomer("Alex Rivera Jr."));
    assert(strcmp(dineIn->getCustomer(), "Alex Rivera Jr.") == 0);
    assert(dineIn->editItem(0, OrderItem("Chicken sandwich", MEAL, 900, 2)));
    assert(dineIn->getTotalCents() == 2342);
    assert(!dineIn->editItem(99, OrderItem("Water", BEVERAGE, 100, 1)));
    assert(dineIn->editItem(0, OrderItem("Chicken sandwich", MEAL, 850, 1)));

    // removing the last item is not allowed
    assert(dineIn->removeItem(1));
    assert(dineIn->getItemCount() == 1);
    assert(!dineIn->removeItem(0));
    assert(dineIn->addItem(OrderItem("Iced tea", BEVERAGE, 200, 2)));
    assert(dineIn->getTotalCents() == 1326);

    char location[ROOM_SIZE];
    dineIn->getRoomOrTable(location, ROOM_SIZE);
    assert(strcmp(location, "4") == 0);
    assert(delivery->setDestination("Biblioteca", "301", 5));
    assert(strcmp(delivery->getBuilding(), "Biblioteca") == 0);
    assert(delivery->getPriority() == 5);
    delivery->getRoomOrTable(location, ROOM_SIZE);
    assert(strcmp(location, "301") == 0);
    assert(!delivery->setDestination("Unknown building", "301", 5));
    assert(strcmp(delivery->getBuilding(), "Biblioteca") == 0);
    assert(delivery->setDestination("Ingenieria", "204", 4));

    // both objects work through the same base pointer type
    Order* orders[2] = {dineIn, delivery};
    for (int i = 0; i < 2; i++) {
        orders[i]->printReceipt(cout);
    }

    // the virtual destructor handles the full object
    for (int i = 0; i < 2; i++) {
        delete orders[i];
    }

    cout << "\nAll order tests passed.\n";
    return 0;
}
