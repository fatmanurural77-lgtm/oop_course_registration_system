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
//dilara bas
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
    User();
    User(int id, std::string n, std::string un, std::string pw);
    int getID()const;
    virtual bool checkAccount(std::string un,std::string pw);
    virtual std::string getRole() const = 0;//burayı anlamadım
    virtual void showMenu(Department& dept)=0;
    virtual void printProporties() const=0;


    virtual ~User()= default;

};

#endif