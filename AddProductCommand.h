#pragma once
#include "Command.h"
#include "ShopFacade.h"
#include <string>

class AddProductCommand : public Command {
    std::string type;
    std::string name;
    double price;
    int quantity;
    double weight;
public:
    AddProductCommand(std::string t, std::string n, double p, int q, double w)
        : type(std::move(t)), name(std::move(n)), price(p), quantity(q), weight(w) {}

    std::string execute(ShopFacade& shop) override {
        int id = shop.addProduct(type, name, price, quantity, weight);
        return "Product added successfully with ID: " + std::to_string(id);
    }
};