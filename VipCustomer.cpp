#include "VipCustomer.h"
#include <iostream>
VipCustomer::VipCustomer():Customer(),cashbackEGP(0){}
VipCustomer::VipCustomer(int id,const std::string& n,const std::string& a):Customer(id,n,a),cashbackEGP(0){}
VipCustomer::VipCustomer(const Customer& c):Customer(c.getUserId(),c.getName(),c.getArea()),cashbackEGP(0){}
void VipCustomer::displayInfo() const{
    Customer::displayInfo();
    std::cout<<"   VIP cashback: "<<cashbackEGP<<" EGP\n";
}
std::string VipCustomer::getRole() const{return "VIP";}
int VipCustomer::calculatePoints(double amount) const{return amount>0?2*static_cast<int>(amount/10.0):0;}
void VipCustomer::recordOrder(double amount){if(amount>0){Customer::recordOrder(amount);cashbackEGP+=amount*0.02;}}
double VipCustomer::getCashbackEGP() const{return cashbackEGP;}
