#pragma once
#include "Command.h"
#include "ShopFacade.h"

class ShipOrderCommand : public Command {
    int orderId;
public:
    explicit ShipOrderCommand(int id) : orderId(id) {}
    
    std::string execute(ShopFacade& shop) override {
        shop.shipOrder(orderId);
        return "Order " + std::to_string(orderId) + " shipped successfully.";
    }
};