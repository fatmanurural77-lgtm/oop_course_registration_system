/*
 * Dosya   : Student.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 20.12.2026
 * Açıklama: User sınıfından türeyen Student sınıfının tanımı.
-           Öğrencinin maksimum kredi sınırını tutar ve öğrenciye
-           özgü rol, menü ve bilgi yazdırma metotlarını sağlar.
 */
#include <iostream>
#include "Student.h"
#include "User.h"
#include "Enrollment.h"
using namespace std;

    Student::Student(int id, const std::string& n, const std::string& un, const std::string& pw, int mc):
    User(id,n,un,pw),maxCredits(mc){
        if (mc <= 0)
        {
            throw std::invalid_argument("Max credits must be greater than 0.");
        }
        
        
    }

    int Student::getMaxCredits()const{
        return maxCredits;
    }
    std::string Student::getRole() const{
        return "Student";
    }
    void Student::showMenu(Department& dept){
        int choice=0;
        while (choice != 5)
        {

        cout<<"Student Menu"<<endl;
        cout<<"1. list courses"<<endl;
        cout<<"2. enroll in the course "<<endl;
        cout<<"3. drop the course "<<endl;
        cout<<"4. show courses and grades "<<endl;
        cout<<"5. sign out "<<endl;
        cout<<"your choice: "<<endl; 

        cin>>choice;

        switch (choice)
        {
        case 1:
            
            break;
        case 2:
        

            break;

        case 3:

           break;

        case 4:

        break;

        

        default:
            break;
        }

        }
        
        

    }
    void Student::printProperties() const {
        cout<<"Name: "<<getName()<<endl;
        cout<<"Userid: "<<getID()<<"("<<getRole()<<")"<<endl;
        
    }
   