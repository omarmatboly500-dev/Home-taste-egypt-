#ifndef HOMETASTESYSTEM_H
#define HOMETASTESYSTEM_H
#include "Customer.h"
#include "VipCustomer.h"
#include "Chef.h"
#include "Campaign.h"
#include "Order.h"

class HomeTasteSystem {
private:
    Customer** customers;
    Campaign** campaigns;
    Chef** chefs;
    Order** orders;
    int customerCount,campaignCount,chefCount,orderCount;
    int nextCustomerId,nextChefId,nextOrderId;
    Customer* findCustomerById(int id) const;
    Chef* findChefById(int id) const;
    Campaign* findCampaignById(int id) const;
    Customer* findCustomer(const std::string& name) const;
    Chef* findChef(const std::string& name) const;
    Order* findOrder(int id) const;
    Campaign* findCampaign(CampaignType type) const;
    void displayAllCustomers() const;
public:
    HomeTasteSystem();
    ~HomeTasteSystem();
    void run();
    void registerCustomer();
    void registerChef();
    void placeOrder();
    void deliverOrder();
    void cancelOrder();
    void compareOrders() const;
    void viewCampaigns() const;
    void viewChefs() const;
    void viewOrders() const;
};
#endif
