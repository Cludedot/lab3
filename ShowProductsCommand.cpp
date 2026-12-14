#include "ShowProductsCommand.h"
#include "ShopFacade.h"

std::string ShowProductsCommand::execute(ShopFacade& shop) {
    return shop.showProducts(); 
}