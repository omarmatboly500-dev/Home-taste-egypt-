#include "Order.h"
#include "Customer.h"
#include "Chef.h"
#include "Campaign.h"
#include <iostream>
#include <iomanip>
int Order::totalOrders=0;
Order::Order():orderId(0),customer(nullptr),chef(nullptr),campaign(nullptr),details(),foodCategory(FoodCategory::KOSHARI),orderValueEGP(0),discountPercent(0),customerRating(0),status(OrderStatus::PENDING){++totalOrders;}
Order::Order(int id,Customer* c,Chef* h,Campaign* p,const DeliveryDetails& d,FoodCategory f,double v,double disc)
:orderId(id),customer(c),chef(h),campaign(p),details(d),foodCategory(f),orderValueEGP(v),discountPercent(disc),customerRating(0),status(OrderStatus::PENDING){++totalOrders;}
Order::~Order(){--totalOrders;}
double Order::calculateDiscountAmount() const{return orderValueEGP*discountPercent/100.0;}
double Order::calculateFinalValue() const{return orderValueEGP-calculateDiscountAmount();}
void Order::markDelivered(double rating,double time){if(status==OrderStatus::PENDING){customerRating=rating;details.setDeliveryTimeMin(time);status=OrderStatus::DELIVERED;}}
void Order::cancel(){if(status==OrderStatus::PENDING)status=OrderStatus::CANCELLED;}
bool Order::operator==(const Order& o) const{return customer==o.customer&&chef==o.chef&&orderValueEGP==o.orderValueEGP&&details==o.details;}
bool Order::operator>(const Order& o) const{return calculateFinalValue()>o.calculateFinalValue();}
std::ostream& operator<<(std::ostream& out,const Order& o){
    out<<"Order #"<<o.orderId<<" | Customer: "<<(o.customer?o.customer->getName():"N/A")
       <<" | Chef: "<<(o.chef?o.chef->getName():"N/A")<<" | "<<foodToString(o.foodCategory)
       <<" | Discount: "<<o.discountPercent<<"% | Final: "<<std::fixed<<std::setprecision(2)
       <<o.calculateFinalValue()<<" EGP | Status: "<<statusToString(o.status);
    return out;
}
int Order::getTotalOrders(){return totalOrders;}
int Order::getOrderId() const{return orderId;}
Customer* Order::getCustomer() const{return customer;}
Chef* Order::getChef() const{return chef;}
Campaign* Order::getCampaign() const{return campaign;}
OrderStatus Order::getStatus() const{return status;}
double Order::getOrderValueEGP() const{return orderValueEGP;}
double Order::getDiscountPercent() const{return discountPercent;}
double Order::getCustomerRating() const{return customerRating;}
const DeliveryDetails& Order::getDetails() const{return details;}
