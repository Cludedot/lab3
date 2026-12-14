#pragma once
#include "InputHandler.h"
#include "CreateOrderCommand.h"
#include "PayOrderCommand.h"
#include "ShipOrderCommand.h"
#include "CancelOrderCommand.h"
#include <stdexcept>
#include <vector>
#include <utility>

class OrderCommandHandler : public InputHandler {
public:
    std::unique_ptr<Command> handle(const std::vector<std::string>& t) override {
        if (t[0] == "create" && t.size() > 1 && t[1] == "order") {
            // Пример: create order Ivan 1:2 2:1 courier
            if (t.size() < 5) throw std::invalid_argument("Usage: create order <customer> <id>:<qty> ... <delivery>");
            std::string customer = t[2];
            std::string deliveryType = t.back();
            
            std::vector<std::pair<int, int>> lines;
            for (size_t i = 3; i < t.size() - 1; ++i) {
                size_t pos = t[i].find(':');
                if (pos == std::string::npos) throw std::invalid_argument("Invalid line format. Use id:qty");
                int pid = std::stoi(t[i].substr(0, pos));
                int qty = std::stoi(t[i].substr(pos + 1));
                lines.push_back({pid, qty});
            }
            return std::make_unique<CreateOrderCommand>(customer, lines, deliveryType);
        }
        
        if (t[0] == "pay" && t.size() >= 2) {
            return std::make_unique<PayOrderCommand>(std::stoi(t[1]));
        }
        
        if (t[0] == "ship" && t.size() >= 2) {
            return std::make_unique<ShipOrderCommand>(std::stoi(t[1]));
        }
        
        if (t[0] == "cancel" && t.size() >= 2) {
            return std::make_unique<CancelOrderCommand>(std::stoi(t[1]));
        }

        // Если это не наши команды, передаем дальше
        return passToNext(t);
    }
};