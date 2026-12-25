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
    
    

