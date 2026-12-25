/*
 * Dosya   : User.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 20.12.2026
 * Açıklama: User sınıfından türeyen Student sınıfının tanımı.
-           Öğrencinin maksimum kredi sınırını tutar ve öğrenciye
-           özgü rol, menü ve bilgi yazdırma metotlarını sağlar.
 */
#include <iostream>
#include "User.h"
using namespace std;

    User::User(int id,const std::string& n,const std::string& un,const std::string& pw):userID(id),name(n),username(un),password(pw){}
    const std::string& User::getName()const{
        return name;
    }
    int User::getID()const{
        return userID;
    }
    bool User::checkAccount(const std::string& un,const std::string& pw)const{
        if (username==un && password == pw)
        {
            return true;
        }
        return false;
    }
    
    

