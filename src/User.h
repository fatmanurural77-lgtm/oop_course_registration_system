/*
- Dosya   : User.h
- Yazar   : Dilara Baş
- Tarih   : 20.12.2026
- Açıklama: Sistemdeki kullanıcıların ortak kimlik ve kimlik doğrulama
-           bilgilerini tutan soyut (abstract) User temel sınıfının
-           tanımı. Türeyen sınıflar rol, menü ve özellik yazdırma
-           davranışlarını uygular.
 */

#ifndef USER_H
#define USER_H

#include<string>
class Department;
class User
{
private:
 int userID;
 std::string name;
 std::string username;
 std::string password;
public:
    
    User(int id,const std::string& n,const std::string& un,const std::string& pw);
    const std::string& getName()const;
    int getID()const;
    bool checkAccount(const std::string& un,const std::string& pw)const;
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept)=0;
    virtual void printProperties() const=0;


    virtual ~User()= default;

};

#endif