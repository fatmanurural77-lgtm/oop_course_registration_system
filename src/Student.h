/*
 * Dosya   : Student.h
 * Yazar   : Dilara Bas
 * Tarih   : 20.12.2026
 * Açıklama: User sınıfından türeyen Student sınıfının tanımı.
-           Öğrencinin maksimum kredi sınırını tutar ve öğrenciye
-           özgü rol, menü ve bilgi yazdırma metotlarını sağlar.
 */



#ifndef STUDENT_H
#define STUDENT_H


#include <string>
#include "User.h"
class Department;

class Student:public User
{
    private:
    int maxCredits;

    public:
    Student(int id, const std::string& n, const std::string& un, const std::string& pw, int mc);
    int getmaxCredits()const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
    ~Student() override=default;

};


#endif