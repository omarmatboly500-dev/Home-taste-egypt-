#include "User.h"
#include <iostream>
int User::totalUsers = 0;
User::User() : userId(0), name(""), area("") { ++totalUsers; }
User::User(int id,const std::string& n,const std::string& a):userId(id),name(n),area(a){++totalUsers;}
User::~User(){--totalUsers;}
int User::getUserId() const{return userId;}
std::string User::getName() const{return name;}
std::string User::getArea() const{return area;}
int User::getTotalUsers(){return totalUsers;}
