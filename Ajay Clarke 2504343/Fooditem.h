#ifndef FOODITEM_H
#define FOODITEM_H

#include <iostream>
#include <string>
#include <sstream>
#include "Product.h"
using namespace std;

// ============================================================
//  FoodItem — inherits Product
//  Represents food or beverages sold in the stadium shop.
// ============================================================
class FoodItem : public Product {
private:
    bool isBeverage;    // true = drink, false = food
    string portionSize; // e.g. "Small", "Medium", "Large"

public:
    // Default constructor
    FoodItem() : Product() {
        this->isBeverage = false;
        this->portionSize = "?";
    }

    // Parameterised constructor
    FoodItem(int id, string productName, double productPrice, int productStock,
             bool beverage, string portion)
        : Product(id, productName, productPrice, productStock) {
        if (portion.empty()) {
            throw InvalidDataException("Portion size cannot be empty.");
        }
        this->isBeverage = beverage;
        this->portionSize = portion;
    }

    // ---- Getters ----
    bool getIsBeverage() {
        return isBeverage;
    }
    string getPortionSize() {
        return portionSize;
    }

    // ---- Setters ----
    void setIsBeverage(bool newValue) {
        this->isBeverage = newValue;
    }
    void setPortionSize(string newPortion) {
        if (newPortion.empty()) {
            throw InvalidDataException("Portion size cannot be empty.");
        }
        this->portionSize = newPortion;
    }

    // ---- Override pure virtual methods ----
    void describe() {
        cout << "=== Food Item ===" << endl;
        cout << "ID          : " << productId << endl;
        cout << "Name        : " << name << endl;
        cout << "Category    : " << (isBeverage ? "Beverage" : "Food") << endl;
        cout << "Portion     : " << portionSize << endl;
        cout << fixed;
        cout.precision(2);
        cout << "Price       : $" << price << endl;
        cout << "GCT (15%)   : $" << calculateTax() << endl;
        cout << "Total       : $" << calculateTotal() << endl;
        cout << "Stock       : " << stock << endl;
    }

    string getProductType() {
        return "FoodItem";
    }

    string toRecord() {
        // Format: type|id|name|price|stock|isBeverage|portionSize
        stringstream ss;
        ss << "FOOD|" << productId << "|" << name << "|" << price << "|"
           << stock << "|" << (isBeverage ? 1 : 0) << "|" << portionSize;
        return ss.str();
    }

    void fromRecord(string record) {
        stringstream ss(record);
        string token;
        getline(ss, token, '|'); // skip type tag "FOOD"
        getline(ss, token, '|'); this->productId = stoi(token);
        getline(ss, this->name, '|');
        getline(ss, token, '|'); this->price = stod(token);
        getline(ss, token, '|'); this->stock = stoi(token);
        getline(ss, token, '|'); this->isBeverage = (stoi(token) == 1);
        getline(ss, this->portionSize, '|');
    }
};

#endif
