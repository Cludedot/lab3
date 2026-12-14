#pragma once
#include <string>

class ShopFacade; // forward

class Command {
public:
    virtual ~Command() = default;
    virtual std::string execute(ShopFacade& shop) = 0; // Возвращает текст результата
};