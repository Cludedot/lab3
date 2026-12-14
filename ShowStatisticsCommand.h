#pragma once
#include "Command.h"
#include "ShopFacade.h"

class ShowStatisticsCommand : public Command {
public:
    std::string execute(ShopFacade& shop) override {
        return shop.showStatistics();
    }
};