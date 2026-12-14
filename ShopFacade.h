#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Warehouse.h"
#include "OrderManager.h"
#include "ProductFactory.h"
#include "ElectronicsFactory.h"
#include "ClothingFactory.h"
#include "FoodFactory.h"

class ShopFacade {
private:
    Warehouse& warehouse;
    OrderManager& orderManager;
    
    // Счетчики для генерации ID
    int nextProductId = 100;
    int nextOrderId = 1;

    // Внутренние фабрики
    ElectronicsFactory phoneFactory;
    ElectronicsFactory laptopFactory;
    ClothingFactory tshirtFactory;
    FoodFactory milkFactory;

public:
    ShopFacade(Warehouse& wh, OrderManager& om) 
        : warehouse(wh), orderManager(om),
          phoneFactory(ElectronicsFactory::Type::Smartphone),
          laptopFactory(ElectronicsFactory::Type::Laptop),
          tshirtFactory(ClothingFactory::Type::TShirt),
          milkFactory(FoodFactory::Type::Milk) {}

    
    int addProduct(const std::string& type, const std::string& name, double price, int qty, double weight);
    std::string showProducts() const;
    void changePrice(int productId, double newPrice);
    void changeQuantity(int productId, int delta);

    
    int createOrder(const std::string& customer, const std::vector<std::pair<int, int>>& lines);
    
    
    void payOrder(int orderId);
    
    
    void shipOrder(int orderId);

    
    void cancelOrder(int orderId);

    
    std::string showStatistics() const;
};