#pragma once
#include "Command.h"
#include "ShopFacade.h"
#include <string>
#include <vector>
#include <utility>

class CreateOrderCommand : public Command {
    std::string customer;
    std::vector<std::pair<int, int>> lines;
    std::string deliveryType;
public:
    CreateOrderCommand(std::string c, std::vector<std::pair<int, int>> l, std::string d)
        : customer(std::move(c)), lines(std::move(l)), deliveryType(std::move(d)) {}

    std::string execute(ShopFacade& shop) override {
        int id = shop.createOrder(customer, lines);
        return "Order created successfully with ID: " + std::to_string(id);
    }
};