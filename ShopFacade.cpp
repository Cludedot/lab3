#include "ShopFacade.h"
#include <sstream>
#include <stdexcept>
#include "CourierDelivery.h"
#include "PickupDelivery.h"
#include "PostDelivery.h"
#include "DeliveryProxy.h"
#include "PercentDiscount.h"
#include <iostream>

int ShopFacade::addProduct(const std::string& type, const std::string& name, double price, int qty, double weight) {
    int id = nextProductId++;
    std::unique_ptr<Product> p;
    if (type == "phone") p = phoneFactory.createProduct(id, name, price, qty, weight);
    else if (type == "laptop") p = laptopFactory.createProduct(id, name, price, qty, weight);
    else if (type == "tshirt") p = tshirtFactory.createProduct(id, name, price, qty, weight);
    else if (type == "milk") p = milkFactory.createProduct(id, name, price, qty, weight);
    else throw std::invalid_argument("Unknown product type: " + type);

    warehouse.addProduct(std::move(p));
    return id;
}

std::string ShopFacade::showProducts() const {
    std::ostringstream out;
    out << "=== Warehouse (" << warehouse.size() << "/" << warehouse.getMaxSize() << ") ===\n";
    for (const auto& p : warehouse) {
        out << "[" << p.getCategory() << "] id=" << p.getId() 
            << " name=" << p.getName() 
            << " price=" << p.getPrice().getValue()
            << " qty=" << p.getQuantity().getValue() << "\n";
    }
    return out.str();
}

int ShopFacade::createOrder(const std::string& customer, const std::vector<std::pair<int, int>>& lines) {
    
    for (const auto& [pid, qty] : lines) {
        Product* p = warehouse.findById(pid);
        if (!p) throw std::runtime_error("Product ID not found: " + std::to_string(pid));
        if (p->getQuantity().getValue() < qty)
            throw std::runtime_error("Not enough stock for product ID: " + std::to_string(pid));
    }

    
    Order* order = orderManager.createOrder(customer);

    try {
        
        for (const auto& [pid, qty] : lines) {
            Product* p = warehouse.findById(pid);
            OrderLine line(pid, p->getName(), qty, p->getPrice(), p->getWeight());
            order->addLine(line);
            
            
            p->changeQuantity(-qty);
        }
        
        
        order->setDelivery(std::make_shared<CourierDelivery>(), Price(500.0));
        
    } catch (...) {
        
        for (const auto& [pid, qty] : lines) {
            Product* p = warehouse.findById(pid);
            if (p) p->changeQuantity(qty);
        }
        orderManager.removeOrder(order->getId()); 
        throw;
    }

    return order->getId();
}

void ShopFacade::payOrder(int orderId) {
    Order* o = orderManager.findOrder(orderId);
    if (!o) throw std::runtime_error("Order not found");
    o->pay();
}

void ShopFacade::shipOrder(int orderId) {
    Order* o = orderManager.findOrder(orderId);
    if (!o) throw std::runtime_error("Order not found");
   
    o->ship();
}

void ShopFacade::cancelOrder(int orderId) {
    Order* o = orderManager.findOrder(orderId);
    if (!o) throw std::runtime_error("Order not found");
    
    
    for (const auto& line : o->getLines()) {
        Product* p = warehouse.findById(line.getProductId());
        if (p) p->changeQuantity(line.getQuantity()); 
    }
    o->cancel();
}

std::string ShopFacade::showStatistics() const {
    std::ostringstream out;
    out << "Gross Turnover: " << orderManager.getGrossTurnover().getValue() << "\n";
    out << "Refunds: " << orderManager.getRefunds().getValue() << "\n";
    out << "Net Turnover: " << orderManager.getTurnover().getValue() << "\n";
    out << "Unique Customers: " << orderManager.getUniqueCustomers() << "\n";
    return out.str();
}