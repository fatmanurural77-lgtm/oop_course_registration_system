/*
 * Dosya   : Instructor.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 20.12.2026
 * Açıklama: User sınıfından türeyen Student sınıfının tanımı.
-           Öğrencinin maksimum kredi sınırını tutar ve öğrenciye
-           özgü rol, menü ve bilgi yazdırma metotlarını sağlar.
 */
#include <iostream>
#include "Instructor.h"

using namespace std;

    Instructor::Instructor(int id, const std::string& n, const std::string& un, const std::string& pw, const std::string& t):User(id,n,un,pw),title(t){}
    const std::string& Instructor::getTitle() const{
        return title;
    }
    std::string Instructor::getRole() const {
        return "Instructor";
    }
    void Instructor::showMenu(Department& dept) {
        int choice=0;
        while (choice!=8)
        {


        cout<<"Instructor Menu"<<endl;
        cout<<"1. Show my courses:"<<endl;
        cout<<"2. Add assesment"<<endl;
        cout<<"3. Change the grading policy."<<endl;
        cout<<"4. Start note entry"<<endl;
        cout<<"5. Snter note"<<endl;
        cout<<"6. Sinalize the notes"<<endl;
        cout<<"7. Show the list of notes"<<endl;
        cout<<"8. Sign out "<<endl;
        cout<<"Enter your choice"<<endl;

        
        cin>>choice;

         switch (choice)
        {
        case 1:
        for (int i=0; i<dept.courses.size(); i++) 
            {
                cout<<i+1<<". "<<dept.courses[i]<<endl;
            }
            
            break;
        case 2:

            break;
        case 3:

           break;
        case 4:

        break;
        case 5:

        break;
        case 6:

        break;
        case 7:

        break;
        



        

        default:
            break;
        }

        }
        
        

        
        

    }
    void Instructor::printProperties() const {

        cout<<"Name: "<<getName()<<" Title: "<<getTitle()<<endl;
        cout<<"userid: "<<getID()<<endl;

    }