#ifndef VIPCUSTOMER_H
#define VIPCUSTOMER_H
#include "Customer.h"

class VipCustomer : public Customer {
private:
    double cashbackEGP;
public:
    VipCustomer();
    VipCustomer(int id,const std::string& name,const std::string& area);
    explicit VipCustomer(const Customer& c);
    void displayInfo() const override;
    std::string getRole() const override;
    int calculatePoints(double amount) const override;
    void recordOrder(double amount) override;
    double getCashbackEGP() const;
};
#endif
