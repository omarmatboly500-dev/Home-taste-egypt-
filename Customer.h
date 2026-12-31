#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "User.h"

class Customer : public User {
protected:
    int ordersPlaced;
    int loyaltyPoints;
    double totalSpentEGP;
public:
    Customer();
    Customer(int id,const std::string& name,const std::string& area);
    void displayInfo() const override;
    std::string getRole() const override;
    virtual int calculatePoints(double amount) const;
    virtual void recordOrder(double amount);
    double getAverageSpend() const;
    int getOrdersPlaced() const;
    int getLoyaltyPoints() const;
    double getTotalSpentEGP() const;
};
#endif
