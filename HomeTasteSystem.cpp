#include "HomeTasteSystem.h"
#include <iostream>
#include <limits>
#include <cmath>

namespace {
void clearBadInput(){std::cin.clear();std::cin.ignore(10000,'\n');}
int readInt(const std::string& prompt){int x;std::cout<<prompt;if(!(std::cin>>x)){clearBadInput();return 0;}return x;}
double readDouble(const std::string& prompt){double x;std::cout<<prompt;if(!(std::cin>>x)){clearBadInput();return -1;}return x;}
std::string readLine(const std::string& prompt){std::string s;std::cout<<prompt;std::getline(std::cin>>std::ws,s);return s;}
bool validArea(const std::string& a){return a=="Dokki"||a=="New Cairo"||a=="Shubra"||a=="Sheikh Zayed"||a=="Heliopolis";}
}
HomeTasteSystem::HomeTasteSystem():customers(new Customer*[1000]{}),campaigns(new Campaign*[50]{}),chefs(new Chef*[100]{}),orders(new Order*[5000]{}),customerCount(0),campaignCount(0),chefCount(0),orderCount(0),nextCustomerId(1),nextChefId(1),nextOrderId(1){
    campaigns[campaignCount++]=new Campaign(1,"No Discount",CampaignType::NONE,0);
    campaigns[campaignCount++]=new Campaign(2,"Ramadan",CampaignType::RAMADAN,15);
    campaigns[campaignCount++]=new Campaign(3,"Eid",CampaignType::EID,10);
    campaigns[campaignCount++]=new Campaign(4,"Weekend",CampaignType::WEEKEND,5);
}
HomeTasteSystem::~HomeTasteSystem(){
    for(int i=0;i<orderCount;++i)delete orders[i];
    for(int i=0;i<customerCount;++i)delete customers[i];
    for(int i=0;i<chefCount;++i)delete chefs[i];
    for(int i=0;i<campaignCount;++i)delete campaigns[i];
    delete[] orders;delete[] customers;delete[] chefs;delete[] campaigns;
}
Customer* HomeTasteSystem::findCustomer(const std::string& n) const{for(int i=0;i<customerCount;++i)if(customers[i]->getName()==n)return customers[i];return nullptr;}
Chef* HomeTasteSystem::findChef(const std::string& n) const{for(int i=0;i<chefCount;++i)if(chefs[i]->getName()==n)return chefs[i];return nullptr;}
Order* HomeTasteSystem::findOrder(int id) const{for(int i=0;i<orderCount;++i)if(orders[i]->getOrderId()==id)return orders[i];return nullptr;}
Campaign* HomeTasteSystem::findCampaign(CampaignType t) const{for(int i=0;i<campaignCount;++i)if(campaigns[i]->getType()==t)return campaigns[i];return nullptr;}
Customer* HomeTasteSystem::findCustomerById(int id) const{for(int i=0;i<customerCount;++i)if(customers[i]->getUserId()==id)return customers[i];return nullptr;}
Chef* HomeTasteSystem::findChefById(int id) const{for(int i=0;i<chefCount;++i)if(chefs[i]->getChefId()==id)return chefs[i];return nullptr;}
Campaign* HomeTasteSystem::findCampaignById(int id) const{for(int i=0;i<campaignCount;++i)if(campaigns[i]->getCampaignId()==id)return campaigns[i];return nullptr;}
void HomeTasteSystem::registerCustomer(){
    if(customerCount>=1000){std::cout<<"Customer list is full.\n";return;}
    std::string n=readLine("Customer name: ");std::string a=readLine("Area: ");
    if(findCustomer(n)){std::cout<<"A customer with this name already exists.\n";return;}
    std::string type=readLine("Type (Regular/VIP): ");
    Customer* c=nullptr;
    if(type=="VIP"||type=="vip"||type=="Vip")c=new VipCustomer(nextCustomerId,n,a);
    else c=new Customer(nextCustomerId,n,a);
    customers[customerCount++]=c;++nextCustomerId;std::cout<<"Customer registered. ID = "<<c->getUserId()<<"\n";
}
void HomeTasteSystem::registerChef(){
    if(chefCount>=100){std::cout<<"Chef list is full.\n";return;}
    std::string n=readLine("Chef name: ");if(findChef(n)){std::cout<<"A chef with this name already exists.\n";return;}
    std::string f=readLine("Specialty (KOSHARI/MAHSHI/SEAFOOD): ");
    Chef* c=new Chef(nextChefId,n,stringToFood(f));chefs[chefCount++]=c;++nextChefId;std::cout<<"Chef registered. ID = "<<c->getChefId()<<"\n";
}
void HomeTasteSystem::placeOrder(){
    if(orderCount>=5000){std::cout<<"Order list is full.\n";return;}
    int cid=readInt("Customer ID: "),hid=readInt("Chef ID: "),pid=readInt("Campaign ID: ");
    Customer* c=findCustomerById(cid);Chef* h=findChefById(hid);Campaign* p=findCampaignById(pid);
    if(!c||!h||!p){std::cout<<"Customer, chef or campaign not found.\n";return;}
    std::string area=readLine("Delivery area (Dokki/New Cairo/Shubra/Sheikh Zayed/Heliopolis): ");
    if(!validArea(area)){std::cout<<"Invalid delivery area.\n";return;}
    std::string w=readLine("Weather (CLEAR/HOT/DUSTY): ");
    std::string f=readLine("Food category (KOSHARI/MAHSHI/SEAFOOD): ");
    double value=readDouble("Order value in EGP: ");if(value<=0){std::cout<<"Order value must be greater than zero.\n";return;}
    double disc=readDouble("Discount (0-100, enter -1 to use campaign default): ");
    if(disc==-1)disc=p->getDefaultDiscountPercent();
    if(disc<0||disc>100){std::cout<<"Discount must be from 0 to 100.\n";return;}
    DeliveryDetails d(area,stringToWeather(w),0);
    Order* o=new Order(nextOrderId,c,h,p,d,stringToFood(f),value,disc);
    if(!h->addOrder(o)){delete o;std::cout<<"Could not add order to chef book.\n";return;}
    orders[orderCount++]=o;++nextOrderId;std::cout<<"Order created: #"<<o->getOrderId()<<" (PENDING).\n";
}
void HomeTasteSystem::deliverOrder(){
    int id=readInt("Order ID: ");Order* o=findOrder(id);
    if(!o){std::cout<<"Order not found.\n";return;}
    if(o->getStatus()!=OrderStatus::PENDING){std::cout<<"Only PENDING orders can be delivered.\n";return;}
    double time=readDouble("Delivery time in minutes: ");double rating=readDouble("Customer rating (1.0-5.0): ");
    if(time<=0||rating<1||rating>5){std::cout<<"Delivery time must be positive and rating must be 1.0-5.0.\n";return;}
    o->markDelivered(rating,time);
    o->getChef()->recordDelivery(o->calculateFinalValue(),rating);
    o->getCustomer()->recordOrder(o->calculateFinalValue());
    std::cout<<"Order delivered successfully.\n";
}
void HomeTasteSystem::cancelOrder(){
    int id=readInt("Order ID: ");Order* o=findOrder(id);
    if(!o){std::cout<<"Order not found.\n";return;}
    if(o->getStatus()!=OrderStatus::PENDING){std::cout<<"Only PENDING orders can be cancelled.\n";return;}
    o->cancel();(*o->getChef())-=o;std::cout<<"Order cancelled and removed from chef order book.\n";
}
void HomeTasteSystem::compareOrders() const{
    int a=readInt("First order ID: "),b=readInt("Second order ID: ");
    Order* x=findOrder(a);Order* y=findOrder(b);
    if(!x||!y){std::cout<<"One or both orders were not found.\n";return;}
    if(*x>*y)std::cout<<"Larger final value: "<<*x<<"\n";
    else if(*y>*x)std::cout<<"Larger final value: "<<*y<<"\n";
    else std::cout<<"Both orders have the same final value.\n";
}
void HomeTasteSystem::viewCampaigns() const{for(int i=0;i<campaignCount;++i)campaigns[i]->displayCampaign();}
void HomeTasteSystem::viewChefs() const{if(!chefCount)std::cout<<"No chefs registered.\n";for(int i=0;i<chefCount;++i)std::cout<<*chefs[i]<<"\n";}
void HomeTasteSystem::viewOrders() const{if(!orderCount)std::cout<<"No orders placed.\n";for(int i=0;i<orderCount;++i)std::cout<<*orders[i]<<"\n";}
void HomeTasteSystem::displayAllCustomers() const{
    if(!customerCount)std::cout<<"No customers registered.\n";
    for(int i=0;i<customerCount;++i){const User* u=customers[i];u->displayInfo();}
}
void HomeTasteSystem::run(){
    int choice=0;
    do{
        std::cout<<"\n========== HOMETASTE EGYPT ==========\n"
                 <<"1. Register Customer\n2. Register Chef\n3. Place New Order\n4. Deliver an Order\n"
                 <<"5. Cancel an Order\n6. Compare Two Orders\n7. View Campaigns\n8. View Chefs\n"
                 <<"9. View Orders\n10. View All Customers\n11. Exit\n";
        choice=readInt("Choose: ");
        switch(choice){
            case 1:registerCustomer();break;case 2:registerChef();break;case 3:placeOrder();break;
            case 4:deliverOrder();break;case 5:cancelOrder();break;case 6:compareOrders();break;
            case 7:viewCampaigns();break;case 8:viewChefs();break;case 9:viewOrders();break;
            case 10:displayAllCustomers();break;case 11:std::cout<<"Goodbye.\n";break;
            default:std::cout<<"Invalid choice. Please choose 1-11.\n";
        }
    }while(choice!=11);
}
