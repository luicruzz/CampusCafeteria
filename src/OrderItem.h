#ifndef ORDER_ITEM_H
#define ORDER_ITEM_H

#include "Utils.h"
#include <iosfwd>

enum Category { MEAL, BEVERAGE, PACKAGED };

bool parseCategory(const char* text, Category& category);

class OrderItem {
private:
    char name[TEXT_SIZE];
    Category category;
    // keep prices in cents to avoid decimal rounding issues
    long long unitPriceCents;
    int quantity;

public:
    OrderItem();
    OrderItem(const char* name, Category category, long long price, int quantity);
    const char* getName() const;
    Category getCategory() const;
    const char* getCategoryName() const;
    long long getUnitPriceCents() const;
    int getQuantity() const;
    bool isValid() const;
    long long getSubtotalCents() const;
    long long getTaxCents() const;
    long long getTotalCents() const;
    void print(std::ostream& out, int number) const;
};

#endif
