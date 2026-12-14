#pragma once
#include "Command.h"
#include "ShopFacade.h"

class ShowProductsCommand : public Command {
public:
    std::string execute(ShopFacade& shop) override;
};