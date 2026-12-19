#include "Inventory.hpp"

#include <algorithm>
#include <utility>

bool Inventory::add(std::unique_ptr<Item> item) {
  if (!item || isFull()) {
    return false;
  }
  items.push_back(std::move(item));
  return true;
}

std::unique_ptr<Item> Inventory::remove(const std::string& name) {
  auto found = std::find_if(items.begin(), items.end(),
                            [&name](const std::unique_ptr<Item>& item) {
                              return item->getName() == name;
                            });
  if (found == items.end()) {
    return nullptr;
  }
  std::unique_ptr<Item> item = std::move(*found);
  items.erase(found);
  return item;
}

Item* Inventory::find(const std::string& name) const {
  auto it = std::find_if(items.begin(), items.end(),
                         [&name](const std::unique_ptr<Item>& item) {
                           return item->getName() == name;
                         });
  return it == items.end() ? nullptr : it->get();
}

bool Inventory::has(const std::string& name) const {
  return find(name) != nullptr;
}

bool Inventory::isFull() const {
  return static_cast<int>(items.size()) >= MAX_ITEMS;
}

std::string Inventory::list() const {
  std::string text;
  for (const auto& item : items) {
    text += (text.empty() ? "" : ", ") + item->getName();
  }
  return text;
}
