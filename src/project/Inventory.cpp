#include "Inventory.hpp"

bool Inventory::add(std::unique_ptr<Item> item) {
    if (isFull()) {
        return false;
    }
    items.push_back(std::move(item));
    return true;
}

std::unique_ptr<Item> Inventory::remove(const std::string& name) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if ((*it)->getName() == name) {
            std::unique_ptr<Item> found = std::move(*it);
            items.erase(it);
            return found;
        }
    }
    return nullptr;
}

Item* Inventory::find(const std::string& name) const {
    for (const auto& item : items) {
        if (item->getName() == name) {
            return item.get();
        }
    }
    return nullptr;
}

bool Inventory::has(const std::string& name) const {
    return find(name) != nullptr;
}

int Inventory::size() const {
    return static_cast<int>(items.size());
}

bool Inventory::isFull() const {
    return size() >= MAX_ITEMS;
}
