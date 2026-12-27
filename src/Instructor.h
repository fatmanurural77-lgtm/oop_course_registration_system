/*
- Dosya   : Instructor.h
- Yazar   : Dilara Baş
- Tarih   : 20.12.2026
- Açıklama: User sınıfından türeyen Instructor sınıfının tanımı.
-           Öğretim üyesinin unvanını tutar ve akademisyene özgü
-           rol, menü ve bilgi yazdırma metotlarını sağlar.
 */

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H
#include <string>
#include "User.h"
class Department;
class Course;



class Instructor:public User
{
private:
    std::string title;
    Course* chooseMyCourse(Department& dept);
public:
    
    Instructor(int id, const std::string& n, const std::string& un, const std::string& pw, const std::string& t);
    const std::string& getTitle() const;
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;

    ~Instructor() override = default;
};

#endif