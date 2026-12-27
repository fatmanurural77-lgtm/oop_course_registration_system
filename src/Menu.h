/*
 * Dosya   : Menu.h
 * Yazar   : Dilara Baş
 * Tarih   : 24.12.2026
 * Açıklama: Konsol menülerini nesne olarak temsil eden Menu sınıfının tanımı.
 *           Menü bir başlık ve MenuItem listesinden oluşur; run() menüyü
 *           gösterir, seçimi okur ve seçilen seçeneğin işlemini çalıştırır.
 *           Kullanıcıdan güvenli giriş okumak için template bir yardımcı içerir.
 */

#pragma once

#include <functional>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include "MenuItem.h"

class Menu
{
private:
    std::string title;              // Menünün başlığı (örneğin "Öğrenci Menüsü")
    std::vector<MenuItem> items;    // Menüdeki seçenekler, gösterilme sırasıyla

public:
    explicit Menu(const std::string& title);

    // Bir işlem çalıştıran seçenek ekler.
    void addItem(const std::string& label, std::function<void()> action);

    // Menüden çıkış seçeneği ekler.
    void addExitItem(const std::string& label);

    // Menüyü gösterir, çıkış seçeneği seçilene kadar seçimleri yürütür.
    // Bir işlem exception fırlatırsa hata mesajı gösterilir ve menüye dönülür.
    void run() const;

    // Kullanıcıdan T türünde bir değer okur. Geçersiz girişte (örneğin sayı
    // yerine harf) uyarı verip tekrar sorar; böylece program sonsuz döngüye
    // girmez. Template olduğu için gövdesi header'dadır.
    template <typename T>
    static T readValue(const std::string& prompt)
    {
        T value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            if (std::cin.eof()) {
                throw std::runtime_error("Input ended.");
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input, please try again.\n";
        }
    }
};