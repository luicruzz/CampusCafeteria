#ifndef ORDER_H
#define ORDER_H

#include "LinkedList.h"
#include "OrderItem.h"
#include <iosfwd>

enum OrderStatus { PENDING, IN_PROGRESS, COMPLETED, CANCELED };
bool parseStatus(const char* text, OrderStatus& status);

class CafeteriaSystem;
class Order {
    // the system handles status changes
    friend class CafeteriaSystem;

private:
    // both order types share this counter
    static int lastId;
    int orderId;
    char customerName[TEXT_SIZE];
    OrderStatus status;
    LinkedList<OrderItem> items;
    void setStatus(OrderStatus newStatus);

public:
    Order(const char* customer, int loadedId = 0);
    virtual ~Order();
    static bool canGenerateId();
    int getId() const;
    const char* getCustomer() const;
    OrderStatus getStatus() const;
    const char* getStatusName() const;
    bool setCustomer(const char* customer);
    int getItemCount() const;
    const ListNode<OrderItem>* getItems() const;
    bool addItem(const OrderItem& item);
    bool editItem(int index, const OrderItem& item);
    bool removeItem(int index);
    long long getSubtotalCents() const;
    long long getTaxCents() const;
    long long getTotalCents() const;
    void printReceipt(std::ostream& out) const;
    void printSummary(std::ostream& out) const;
    virtual const char* getType() const = 0;
    virtual void printDetails(std::ostream& out) const = 0;
    virtual bool editDetails() = 0;
    virtual const char* getBuilding() const = 0;
    virtual int getPriority() const = 0;
    virtual void getRoomOrTable(char* result, int capacity) const = 0;
};

#endif
