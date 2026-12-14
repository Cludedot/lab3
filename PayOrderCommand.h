#pragma once
#include "Command.h"
#include "ShopFacade.h"

class PayOrderCommand : public Command {
    int orderId;
public:
    explicit PayOrderCommand(int id) : orderId(id) {}

    std::string execute(ShopFacade& shop) override {
        shop.payOrder(orderId);
        return "Order " + std::to_string(orderId) + " paid successfully.";
    }
};