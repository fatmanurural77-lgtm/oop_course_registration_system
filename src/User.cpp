/*
 * Dosya   : User.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 20.12.2026
 * Açıklama: Soyut User sınıfının tanımı. Tüm kullanıcıların ortak
 *           bilgilerini (ID, ad, kullanıcı adı, şifre) tutar ve giriş
 *           kontrolünü yapar.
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
    
    

