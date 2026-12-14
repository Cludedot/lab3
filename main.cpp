#include <iostream>
#include <sstream>
#include <vector>
#include <memory>
#include "Warehouse.h"
#include "OrderManager.h"
#include "ShopFacade.h"
#include "ProductCommandHandler.h"
#include "OrderCommandHandler.h"
#include "InfoCommandHandler.h"

int main() {
    Warehouse warehouse(10);
    OrderManager orderManager;
    ShopFacade shop(warehouse, orderManager);

    
    auto productHandler = std::make_shared<ProductCommandHandler>();
    auto orderHandler = std::make_shared<OrderCommandHandler>();
    auto infoHandler = std::make_shared<InfoCommandHandler>();

    productHandler->setNext(orderHandler);
    orderHandler->setNext(infoHandler);

    std::string line;
    std::cout << "Shop CLI. Type 'help' for commands.\n";
    
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line) || line == "exit") break;

        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string word;
        while (ss >> word) tokens.push_back(word);
        if (tokens.empty()) continue;

        if (tokens[0] == "help") {
            std::cout << "Commands:\n"
                      << "  add <type> <name> <price> <qty> <weight>\n"
                      << "  show products\n"
                      << "  create order <customer> <id>:<qty> [<id>:<qty>...] <delivery>\n"
                      << "  pay <orderId>\n"
                      << "  ship <orderId>\n"
                      << "  cancel <orderId>\n"
                      << "  show statistics\n";
            continue;
        }

        try {
            auto cmd = productHandler->handle(tokens);
            if (!cmd) {
                std::cout << "Unknown command. Type 'help'.\n";
            } else {
                std::cout << cmd->execute(shop) << "\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}