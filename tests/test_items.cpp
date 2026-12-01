#include <iostream>
#include <cassert>
#include "OrderItem.h"

using namespace std;

int main() {
    // prices are in cents, so 350 means $3.50
    OrderItem meal("Pizza slice", MEAL, 350, 2);
    OrderItem drink("Iced tea", BEVERAGE, 200, 2);
    OrderItem snack("Chips", PACKAGED, 175, 1);
    OrderItem roundingCheck("Sandwich", MEAL, 850, 1);

    // check the three tax rates and rounding to the nearest cent
    assert(meal.isValid() && drink.isValid() && snack.isValid());
    assert(meal.getSubtotalCents() == 700);
    assert(meal.getTaxCents() == 49);
    assert(meal.getTotalCents() == 749);
    assert(drink.getSubtotalCents() == 400);
    assert(drink.getTaxCents() == 16);
    assert(drink.getTotalCents() == 416);
    assert(snack.getTaxCents() == 19);
    assert(snack.getTotalCents() == 194);
    assert(roundingCheck.getTaxCents() == 60);

    // an item needs a valid price and at least one unit
    OrderItem noQuantity("Water", BEVERAGE, 100, 0);
    OrderItem negativePrice("Water", BEVERAGE, -100, 1);
    assert(!noQuantity.isValid());
    assert(!negativePrice.isValid());

    long long cents = 0;
    assert(parseMoney("3.50", cents) && cents == 350);
    assert(!parseMoney("-1.00", cents));
    assert(!parseMoney("1.234", cents));

    // this is the pizza and chips example from the assignment
    long long subtotal = meal.getSubtotalCents() + snack.getSubtotalCents();
    long long tax = meal.getTaxCents() + snack.getTaxCents();
    long long total = meal.getTotalCents() + snack.getTotalCents();
    assert(subtotal == 875 && tax == 68 && total == 943);

    cout << "Meal tax: $";
    printMoney(cout, meal.getTaxCents());
    cout << "\nBeverage tax: $";
    printMoney(cout, drink.getTaxCents());
    cout << "\nPackaged tax: $";
    printMoney(cout, snack.getTaxCents());
    cout << "\nSample subtotal: $";
    printMoney(cout, subtotal);
    cout << "\nSample tax: $";
    printMoney(cout, tax);
    cout << "\nSample total: $";
    printMoney(cout, total);
    cout << "\nAll item tests passed.\n";

    return 0;
}
