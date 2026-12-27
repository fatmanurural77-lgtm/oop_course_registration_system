/*
 * Dosya   : Test_Menu.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 27.12.2026
 * Açıklama: Menu ve MenuItem sınıflarını test eder: seçeneklerin çalışması,
 *           çıkış seçeneği, geçersiz giriş, hata yakalama ve template
 *           readValue fonksiyonunun farklı türlerle kullanımı.
 */
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "Menu.h"
#include "MenuItem.h"

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        passed++;
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        failed++;
        std::cout << "[FAIL] " << testName << std::endl;
    }
}

std::string runWithInput(const Menu& menu, const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    std::streambuf* oldIn = std::cin.rdbuf(in.rdbuf());
    std::streambuf* oldOut = std::cout.rdbuf(out.rdbuf());
    menu.run();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    return out.str();
}

void testMenuItem() {
    int counter = 0;
    MenuItem item("Increase", [&counter]() { counter++; });
    item.execute();
    check(counter == 1, "execute runs the action");
    check(item.getLabel() == "Increase", "getLabel returns the label");
    check(!item.isExit(), "a normal item is not an exit item");
    check(MenuItem::exit("Sign out").isExit(), "exit creates an exit item");
}

void testMenuRun() {
    int counter = 0;
    Menu menu("Test Menu");
    menu.addItem("Increase counter", [&counter]() { counter++; });
    menu.addItem("Trigger an error", []() { throw std::runtime_error("Course is full."); });
    menu.addExitItem("Exit");

    runWithInput(menu, "1\n1\n3\n");
    check(counter == 2, "choosing option 1 twice runs it twice, option 3 exits");

    std::string output = runWithInput(menu, "2\n3\n");
    check(output.find("Error: Course is full.") != std::string::npos, "an exception is caught and shown, the menu goes on");

    counter = 0;
    output = runWithInput(menu, "abc\n9\n1\n3\n");
    check(counter == 1, "letters and wrong numbers are asked again");
    check(output.find("Invalid input") != std::string::npos, "letters show an invalid input message");
}

void testReadValue() {
    std::istringstream in("42\nabc\n3.5\nOOP\n");
    std::ostringstream out;
    std::streambuf* oldIn = std::cin.rdbuf(in.rdbuf());
    std::streambuf* oldOut = std::cout.rdbuf(out.rdbuf());
    int i = Menu::readValue<int>("int: ");
    double d = Menu::readValue<double>("double: ");
    std::string s = Menu::readValue<std::string>("string: ");
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    check(i == 42, "readValue<int> reads an integer");
    check(d == 3.5, "readValue<double> skips invalid input and reads a double");
    check(s == "OOP", "readValue<string> reads a word");
}

int main() {
    std::cout << "=== Menu Tests ===" << std::endl;
    testMenuItem();
    testMenuRun();
    testReadValue();
    std::cout << std::endl << passed << " passed, " << failed << " failed" << std::endl;
    return failed == 0 ? 0 : 1;
}
