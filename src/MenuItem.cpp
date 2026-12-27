/*
 * Dosya   : MenuItem.cpp
 * Yazar   : Dilara Baş
 * Tarih   : 24.12.2026
 * Açıklama: MenuItem sınıfının gerçeklemesi.
 */

#include "MenuItem.h"

#include <stdexcept>
#include <utility>

// İşlemi olmayan bir seçenek anlamsız olduğundan boş işlem reddedilir.
MenuItem::MenuItem(const std::string& label, std::function<void()> action)
    : label(label), action(std::move(action)), exitItem(false)
{
    if (!this->action) {
        throw std::invalid_argument("A menu item must have an action.");
    }
}

// Çıkış seçeneğinin işlemi yoktur; Menu::run bu seçeneği görünce döngüden çıkar.
MenuItem MenuItem::exit(const std::string& label)
{
    MenuItem item(label, [] {});
    item.exitItem = true;
    return item;
}

const std::string& MenuItem::getLabel() const
{
    return label;
}

bool MenuItem::isExit() const
{
    return exitItem;
}

void MenuItem::execute() const
{
    action();
}
