#ifndef CHEF_H
#define CHEF_H
#include <string>
#include <iosfwd>
#include "Enums.h"
class Order;

class Chef {
private:
    int chefId;
    std::string name;
    FoodCategory specialty;
    int completedOrders;
    double cumulativeRating;
    double totalEarningsEGP;
    Order** orderBook;
    int orderCount;
    int orderCapacity;
    void expandIfNeeded();
public:
    Chef();
    Chef(int id,const std::string& name,FoodCategory specialty);
    Chef(const Chef& other);
    Chef& operator=(const Chef& other);
    ~Chef();
    bool addOrder(Order* order);
    bool removeOrder(Order* order);
    Chef& operator+=(Order* order);
    Chef& operator-=(Order* order);
    void recordDelivery(double netAmount,double rating);
    double getAverageRating() const;
    void displayChef() const;
    friend std::ostream& operator<<(std::ostream& out,const Chef& chef);
    int getChefId() const;
    std::string getName() const;
    FoodCategory getSpecialty() const;
    int getCompletedOrders() const;
    double getTotalEarningsEGP() const;
};
#endif
