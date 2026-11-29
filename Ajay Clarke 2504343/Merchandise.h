#ifndef MERCHANDISE_H
#define MERCHANDISE_H

#include <iostream>
#include <string>
#include <sstream>
#include "Product.h"
using namespace std;

// ============================================================
//  Merchandise — inherits Product
//  Represents branded merchandise sold in the stadium shop.
// ============================================================
class Merchandise : public Product {
private:
    string itemType;    // e.g. "Jersey", "Cap", "Scarf", "Mug"
    string size;        // e.g. "S", "M", "L", "XL", "One Size"

public:
    // Default constructor
    Merchandise() : Product() {
        this->itemType = "?";
        this->size = "?";
    }

    // Parameterised constructor
    Merchandise(int id, string productName, double productPrice, int productStock,
                string type, string itemSize)
        : Product(id, productName, productPrice, productStock) {
        if (type.empty()) {
            throw InvalidDataException("Item type cannot be empty.");
        }
        if (itemSize.empty()) {
            throw InvalidDataException("Item size cannot be empty.");
        }
        this->itemType = type;
        this->size = itemSize;
    }

    // ---- Getters ----
    string getItemType() {
        return itemType;
    }
    string getSize() {
        return size;
    }

    // ---- Setters ----
    void setItemType(string newType) {
        if (newType.empty()) {
            throw InvalidDataException("Item type cannot be empty.");
        }
        this->itemType = newType;
    }
    void setSize(string newSize) {
        if (newSize.empty()) {
            throw InvalidDataException("Size cannot be empty.");
        }
        this->size = newSize;
    }

    // ---- Override pure virtual methods ----
    void describe() {
        cout << "=== Merchandise ===" << endl;
        cout << "ID          : " << productId << endl;
        cout << "Name        : " << name << endl;
        cout << "Type        : " << itemType << endl;
        cout << "Size        : " << size << endl;
        cout << fixed;
        cout.precision(2);
        cout << "Price       : $" << price << endl;
        cout << "GCT (15%)   : $" << calculateTax() << endl;
        cout << "Total       : $" << calculateTotal() << endl;
        cout << "Stock       : " << stock << endl;
    }

    string getProductType() {
        return "Merchandise";
    }

    string toRecord() {
        // Format: type|id|name|price|stock|itemType|size
        stringstream ss;
        ss << "MERCH|" << productId << "|" << name << "|" << price << "|"
           << stock << "|" << itemType << "|" << size;
        return ss.str();
    }

    void fromRecord(string record) {
        stringstream ss(record);
        string token;
        getline(ss, token, '|'); // skip type tag "MERCH"
        getline(ss, token, '|'); this->productId = stoi(token);
        getline(ss, this->name, '|');
        getline(ss, token, '|'); this->price = stod(token);
        getline(ss, token, '|'); this->stock = stoi(token);
        getline(ss, this->itemType, '|');
        getline(ss, this->size, '|');
    }
};

#endif
