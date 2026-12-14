#pragma once
#include <string>
#include <memory>
#include "Price.h"

class Order; // forward

class Delivery {
public:
    virtual ~Delivery() = default;

   
    virtual Price getCost(const Order& order) const = 0;

    
    virtual bool isAvailable(const Order& order) const = 0;

    
    virtual std::string getEstimatedTime() const = 0;

    
    virtual std::string getName() const = 0;
};

class DeliveryUnavailable : public std::runtime_error {
public:
    explicit DeliveryUnavailable(const std::string& msg)
        : std::runtime_error(msg) {}
};