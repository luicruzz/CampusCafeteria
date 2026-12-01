#ifndef DELIVERY_ORDER_H
#define DELIVERY_ORDER_H

#include "Order.h"

class DeliveryOrder : public Order {
private:
    char building[TEXT_SIZE];
    char room[ROOM_SIZE];
    int priority;

public:
    DeliveryOrder(const char* customer, const char* building, const char* room,
                  int priority, int loadedId = 0);
    const char* getType() const override;
    void printDetails(std::ostream& out) const override;
    bool editDetails() override;
    const char* getBuilding() const override;
    int getPriority() const override;
    void getRoomOrTable(char* result, int capacity) const override;
    bool setDestination(const char* building, const char* room, int priority);
};

#endif
