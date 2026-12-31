#include "DeliveryDetails.h"
#include <sstream>
#include <iomanip>
DeliveryDetails::DeliveryDetails():area(""),weather(WeatherCondition::CLEAR),deliveryTimeMin(0){}
DeliveryDetails::DeliveryDetails(const std::string& a,WeatherCondition w,double t):area(a),weather(w),deliveryTimeMin(t){}
bool DeliveryDetails::isValid() const{
    return area=="Dokki"||area=="New Cairo"||area=="Shubra"||area=="Sheikh Zayed"||area=="Heliopolis";
}
bool DeliveryDetails::operator==(const DeliveryDetails& o) const{return area==o.area&&weather==o.weather;}
std::string DeliveryDetails::toString() const{
    std::ostringstream out;out<<area<<", "<<weatherToString(weather)<<", "<<std::fixed<<std::setprecision(1)<<deliveryTimeMin<<" min";return out.str();
}
std::string DeliveryDetails::getArea() const{return area;}
WeatherCondition DeliveryDetails::getWeather() const{return weather;}
double DeliveryDetails::getDeliveryTimeMin() const{return deliveryTimeMin;}
void DeliveryDetails::setArea(const std::string& a){area=a;}
void DeliveryDetails::setWeather(WeatherCondition w){weather=w;}
void DeliveryDetails::setDeliveryTimeMin(double t){deliveryTimeMin=t;}
