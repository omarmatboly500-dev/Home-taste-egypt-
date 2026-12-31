#include "Customer.h"
#include <iostream>
#include <iomanip>
Customer::Customer():User(),ordersPlaced(0),loyaltyPoints(0),totalSpentEGP(0){}
Customer::Customer(int id,const std::string& n,const std::string& a):User(id,n,a),ordersPlaced(0),loyaltyPoints(0),totalSpentEGP(0){}
void Customer::displayInfo() const{
    std::cout<<"["<<getRole()<<"] ID: "<<userId<<" | "<<name<<" | "<<area
             <<" | Orders: "<<ordersPlaced<<" | Points: "<<loyaltyPoints
             <<" | Spent: "<<std::fixed<<std::setprecision(2)<<totalSpentEGP<<" EGP\n";
}
std::string Customer::getRole() const{return "Customer";}
int Customer::calculatePoints(double amount) const{return amount>0?static_cast<int>(amount/10.0):0;}
void Customer::recordOrder(double amount){if(amount>0){totalSpentEGP+=amount;++ordersPlaced;loyaltyPoints+=calculatePoints(amount);}}
double Customer::getAverageSpend() const{return ordersPlaced?totalSpentEGP/ordersPlaced:0.0;}
int Customer::getOrdersPlaced() const{return ordersPlaced;}
int Customer::getLoyaltyPoints() const{return loyaltyPoints;}
double Customer::getTotalSpentEGP() const{return totalSpentEGP;}
