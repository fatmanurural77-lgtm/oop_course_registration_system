/*
 * Dosya   : MenuItem.h
 * Yazar   : Dilara Baş
 * Tarih   : 24.12.2026
 * Açıklama: Menüdeki tek bir seçeneği temsil eden MenuItem sınıfının tanımı.
 *           Seçeneğin metnini ve seçildiğinde çalışacak işlemi bir nesne
 *           olarak tutar (Command deseni).
 */

#pragma once

#include <functional>
#include <string>

class MenuItem
{
private:
    std::string label;              // Menüde görünen metin (örneğin "Derse kaydol")
    std::function<void()> action;   // Seçenek seçildiğinde çalışacak işlem
    bool exitItem;                  // true ise seçildiğinde menüden çıkılır

public:
    // Bir işlem çalıştıran seçenek oluşturur.
    MenuItem(const std::string& label, std::function<void()> action);

    // Menüden çıkış seçeneği oluşturur ("Oturumu kapat" gibi).
    static MenuItem exit(const std::string& label);

    const std::string& getLabel() const;
    bool isExit() const;

    // Seçeneğin işlemini çalıştırır.
    void execute() const;
};