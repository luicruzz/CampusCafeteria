#ifndef DINE_IN_ORDER_H
#define DINE_IN_ORDER_H

#include "Order.h"

class DineInOrder : public Order {
private:
    int tableNumber;

public:
    DineInOrder(const char* customer, int table, int loadedId = 0);
    const char* getType() const override;
    void printDetails(std::ostream& out) const override;
    bool editDetails() override;
    const char* getBuilding() const override;
    int getPriority() const override;
    void getRoomOrTable(char* result, int capacity) const override;
};

#endif
