#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>
#include "../Leah Kusah/Exceptions.h"
using namespace std;

//  Product — Abstract base class for shop items
//  Merchandise and FoodItem will inherit from it.
//  GCT (General Consumption Tax) = 15%
class Product {
protected:
    int productId;
    string name;
    double price;
    int stock;
    static const double GCT_RATE; 
public:
    // Default constructor
    Product() {
        this->productId = 0;
        this->name = "?";
        this->price = 0.0;
        this->stock = 0;
    }
    // Parameterised constructor
    Product(int id, string productName, double productPrice, int productStock) {
        if (productName.empty()) {
            throw InvalidDataException("Product name cannot be empty.");
        }
        if (productPrice < 0.0) {
            throw NegativeValueException("Product price cannot be negative.");
        }
        if (productStock < 0) {
            throw NegativeValueException("Product stock cannot be negative.");
        }
        this->productId = id;
        this->name = productName;
        this->price = productPrice;
        this->stock = productStock;
    }

    virtual ~Product() {}

    // ---- Getters ----
    int getProductId() {
        return productId;
    }
    string getName() {
        return name;
    }
    double getPrice() {
        return price;
    }
    int getStock() {
        return stock;
    }

    // ---- Setters ----
    void setName(string newName) {
        if (newName.empty()) {
            throw InvalidDataException("Product name cannot be empty.");
        }
        this->name = newName;
    }
    void setPrice(double newPrice) {
        if (newPrice < 0.0) {
            throw NegativeValueException("Price cannot be negative.");
        }
        this->price = newPrice;
    }
    void setStock(int newStock) {
        if (newStock < 0) {
            throw NegativeValueException("Stock cannot be negative.");
        }
        this->stock = newStock;
    }

    // ---- GCT calculations ----
    double calculateTax() {
        return price * GCT_RATE;
    }
    double calculateTotal() {
        return price + calculateTax();
    }

    // ---- Stock operations ----
    void reduceStock(int qty) {
        if (qty <= 0) {
            throw InvalidDataException("Quantity must be greater than zero.");
        }
        if (qty > stock) {
            throw InsufficientStockException("Not enough stock for '" + name + "'.");
        }
        this->stock -= qty;
    }
    void addStock(int qty) {
        if (qty <= 0) {
            throw InvalidDataException("Restock quantity must be greater than zero.");
        }
        this->stock += qty;
    }

    // ---- Pure virtual methods ----
    // Every product type must implement these
    virtual void describe() = 0;
    virtual string getProductType() = 0;
    virtual string toRecord() = 0;
    virtual void fromRecord(string record) = 0;
};

// Static constant definition
const double Product::GCT_RATE = 0.15;

#endif
