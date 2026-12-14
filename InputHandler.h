#pragma once
#include <string>
#include <memory>
#include <vector>
#include "Command.h"

class InputHandler {
protected:
    std::shared_ptr<InputHandler> next;
public:
    virtual ~InputHandler() = default;
    void setNext(std::shared_ptr<InputHandler> n) { next = n; }
    
    // Возвращает команду или nullptr, если не распознал
    virtual std::unique_ptr<Command> handle(const std::vector<std::string>& tokens) = 0;
    
protected:
    std::unique_ptr<Command> passToNext(const std::vector<std::string>& tokens) {
        if (next) return next->handle(tokens);
        return nullptr;
    }
};