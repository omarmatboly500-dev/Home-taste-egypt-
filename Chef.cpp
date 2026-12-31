#include "Chef.h"
#include "Order.h"
#include <iostream>
#include <iomanip>
Chef::Chef():chefId(0),name(""),specialty(FoodCategory::KOSHARI),completedOrders(0),cumulativeRating(0),totalEarningsEGP(0),orderBook(new Order*[2]),orderCount(0),orderCapacity(2){}
Chef::Chef(int id,const std::string& n,FoodCategory s):chefId(id),name(n),specialty(s),completedOrders(0),cumulativeRating(0),totalEarningsEGP(0),orderBook(new Order*[2]),orderCount(0),orderCapacity(2){}
Chef::Chef(const Chef& o):chefId(o.chefId),name(o.name),specialty(o.specialty),completedOrders(o.completedOrders),cumulativeRating(o.cumulativeRating),totalEarningsEGP(o.totalEarningsEGP),orderBook(new Order*[o.orderCapacity]),orderCount(o.orderCount),orderCapacity(o.orderCapacity){for(int i=0;i<orderCount;++i)orderBook[i]=o.orderBook[i];}
Chef& Chef::operator=(const Chef& o){
    if(this==&o)return *this;
    Order** fresh=new Order*[o.orderCapacity];for(int i=0;i<o.orderCount;++i)fresh[i]=o.orderBook[i];
    delete[] orderBook;orderBook=fresh;orderCapacity=o.orderCapacity;orderCount=o.orderCount;
    chefId=o.chefId;name=o.name;specialty=o.specialty;completedOrders=o.completedOrders;cumulativeRating=o.cumulativeRating;totalEarningsEGP=o.totalEarningsEGP;
    return *this;
}
Chef::~Chef(){delete[] orderBook;}
void Chef::expandIfNeeded(){if(orderCount==orderCapacity){int cap=orderCapacity*2;Order** a=new Order*[cap];for(int i=0;i<orderCount;++i)a[i]=orderBook[i];delete[] orderBook;orderBook=a;orderCapacity=cap;}}
bool Chef::addOrder(Order* o){if(!o)return false;for(int i=0;i<orderCount;++i)if(orderBook[i]==o)return false;expandIfNeeded();orderBook[orderCount++]=o;return true;}
bool Chef::removeOrder(Order* o){for(int i=0;i<orderCount;++i)if(orderBook[i]==o){for(int j=i;j<orderCount-1;++j)orderBook[j]=orderBook[j+1];--orderCount;return true;}return false;}
Chef& Chef::operator+=(Order* o){addOrder(o);return *this;}
Chef& Chef::operator-=(Order* o){removeOrder(o);return *this;}
void Chef::recordDelivery(double amount,double rating){++completedOrders;totalEarningsEGP+=amount;cumulativeRating+=rating;}
double Chef::getAverageRating() const{return completedOrders?cumulativeRating/completedOrders:0.0;}
void Chef::displayChef() const{std::cout<<*this<<"\n";}
std::ostream& operator<<(std::ostream& out,const Chef& c){
    out<<"Chef #"<<c.chefId<<" | "<<c.name<<" | "<<foodToString(c.specialty)<<" | Avg rating: "<<std::fixed<<std::setprecision(2)<<c.getAverageRating()<<" | Earnings: "<<c.totalEarningsEGP<<" EGP | Orders:";
    for(int i=0;i<c.orderCount;++i)out<<" "<<c.orderBook[i]->getOrderId();
    return out;
}
int Chef::getChefId() const{return chefId;}
std::string Chef::getName() const{return name;}
FoodCategory Chef::getSpecialty() const{return specialty;}
int Chef::getCompletedOrders() const{return completedOrders;}
double Chef::getTotalEarningsEGP() const{return totalEarningsEGP;}
