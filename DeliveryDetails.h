#ifndef DELIVERYDETAILS_H
#define DELIVERYDETAILS_H
#include <string>
#include "Enums.h"

class DeliveryDetails {
private:
    std::string area;
    WeatherCondition weather;
    double deliveryTimeMin;
public:
    DeliveryDetails();
    DeliveryDetails(const std::string& area,WeatherCondition weather,double time);
    bool isValid() const;
    bool operator==(const DeliveryDetails& other) const;
    std::string toString() const;
    std::string getArea() const;
    WeatherCondition getWeather() const;
    double getDeliveryTimeMin() const;
    void setArea(const std::string& area);
    void setWeather(WeatherCondition weather);
    void setDeliveryTimeMin(double time);
};
#endif
