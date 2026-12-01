#include "OrderItem.h"
#include <cstring>
#include <ostream>

using namespace std;

bool parseCategory(const char* text, Category& category) {
    bool valid = true;
    if (strcmp(text, "MEAL") == 0) category = MEAL;
    else if (strcmp(text, "BEVERAGE") == 0) category = BEVERAGE;
    else if (strcmp(text, "PACKAGED") == 0) category = PACKAGED;
    else valid = false;
    return valid;
}

OrderItem::OrderItem() : category(MEAL), unitPriceCents(0), quantity(0) {
    name[0] = '\0';
}

OrderItem::OrderItem(const char* itemName, Category itemCategory, long long price, int amount)
    : category(itemCategory), unitPriceCents(price), quantity(amount) {
    copyText(name, itemName, TEXT_SIZE);
}

const char* OrderItem::getName() const { return name; }
Category OrderItem::getCategory() const { return category; }
long long OrderItem::getUnitPriceCents() const { return unitPriceCents; }
int OrderItem::getQuantity() const { return quantity; }

const char* OrderItem::getCategoryName() const {
    const char* result = "MEAL";
    if (category == BEVERAGE) result = "BEVERAGE";
    if (category == PACKAGED) result = "PACKAGED";
    return result;
}

bool OrderItem::isValid() const {
    return validText(name, TEXT_SIZE) && category >= MEAL && category <= PACKAGED
        && unitPriceCents >= 0 && unitPriceCents <= MAX_PRICE_CENTS
        && quantity >= 1 && quantity <= MAX_QUANTITY;
}

long long OrderItem::getSubtotalCents() const { return unitPriceCents * quantity; }

long long OrderItem::getTaxCents() const {
    int percent = 7;
    if (category == BEVERAGE) percent = 4;
    if (category == PACKAGED) percent = 11;
    // round the tax for each line using the project's sample rates
    return (getSubtotalCents() * percent + 50) / 100;
}

long long OrderItem::getTotalCents() const { return getSubtotalCents() + getTaxCents(); }

void OrderItem::print(ostream& out, int number) const {
    out << number << ". " << name << " [" << getCategoryName() << "]\n";
    out << "   Quantity: " << quantity << " | Unit price: $";
    printMoney(out, unitPriceCents);
    out << " | Tax: $";
    printMoney(out, getTaxCents());
    out << " | Line total: $";
    printMoney(out, getTotalCents());
    out << '\n';
}
