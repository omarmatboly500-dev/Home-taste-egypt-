#ifndef ORDER_H
#define ORDER_H
#include <iosfwd>
#include "DeliveryDetails.h"
#include "Enums.h"
class Customer;
class Chef;
class Campaign;

class Order {
private:
    int orderId;
    Customer* customer;
    Chef* chef;
    Campaign* campaign;
    DeliveryDetails details;
    FoodCategory foodCategory;
    double orderValueEGP;
    double discountPercent;
    double customerRating;
    OrderStatus status;
    static int totalOrders;
public:
    Order();
    Order(int id,Customer* customer,Chef* chef,Campaign* campaign,const DeliveryDetails& details,
          FoodCategory category,double value,double discount);
    ~Order();
    double calculateDiscountAmount() const;
    double calculateFinalValue() const;
    void markDelivered(double rating,double deliveryTimeMin);
    void cancel();
    bool operator==(const Order& other) const;
    bool operator>(const Order& other) const;
    friend std::ostream& operator<<(std::ostream& out,const Order& order);
    static int getTotalOrders();
    int getOrderId() const;
    Customer* getCustomer() const;
    Chef* getChef() const;
    Campaign* getCampaign() const;
    OrderStatus getStatus() const;
    double getOrderValueEGP() const;
    double getDiscountPercent() const;
    double getCustomerRating() const;
    const DeliveryDetails& getDetails() const;
};
#endif
