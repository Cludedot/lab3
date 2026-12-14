#pragma once
#include "Command.h"
#include "ShopFacade.h"

class CancelOrderCommand : public Command {
    int orderId;
public:
    explicit CancelOrderCommand(int id) : orderId(id) {}
    
    std::string execute(ShopFacade& shop) override {
        shop.cancelOrder(orderId);
        return "Order " + std::to_string(orderId) + " cancelled successfully.";
    }
};