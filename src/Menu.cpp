/*
 * Dosya   : Menu.cpp
 * Yazar   : Dilara Baş
 * Tarih   : 24.12.2026
 * Açıklama: Menu sınıfının gerçeklemesi.
 */

#include "Menu.h"

#include <exception>
#include <utility>

Menu::Menu(const std::string& title)
    : title(title)
{
}

void Menu::addItem(const std::string& label, std::function<void()> action)
{
    items.emplace_back(label, std::move(action));
}

void Menu::addExitItem(const std::string& label)
{
    items.push_back(MenuItem::exit(label));
}

void Menu::run() const
{
    while (true) {
        // Menüyü numaralı seçeneklerle yazdırır.
        std::cout << "\n" << title << "\n";
        for (std::size_t i = 0; i < items.size(); ++i) {
            std::cout << i + 1 << ". " << items.at(i).getLabel() << "\n";
        }

        // Seçimi okur; listede olmayan bir numara tekrar sorulur.
        int choice = readValue<int>("Your choice: ");
        if (choice < 1 || choice > static_cast<int>(items.size())) {
            std::cout << "Please choose a number between 1 and " << items.size() << ".\n";
            continue;
        }

        const MenuItem& item = items.at(static_cast<std::size_t>(choice - 1));
        if (item.isExit()) {
            return;
        }

        // Kural ihlalleri exception olarak gelir; mesaj gösterilip menüye dönülür.
        try {
            item.execute();
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}