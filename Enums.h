#ifndef ENUMS_H
#define ENUMS_H

#include <string>
#include <algorithm>
#include <cctype>

enum class WeatherCondition { CLEAR, HOT, DUSTY };
enum class FoodCategory { KOSHARI, MAHSHI, SEAFOOD };
enum class CampaignType { NONE, RAMADAN, EID, WEEKEND };
enum class OrderStatus { PENDING, DELIVERED, CANCELLED };

inline std::string weatherToString(WeatherCondition v) {
    switch (v) {
        case WeatherCondition::CLEAR: return "CLEAR";
        case WeatherCondition::HOT: return "HOT";
        case WeatherCondition::DUSTY: return "DUSTY";
    }
    return "CLEAR";
}
inline WeatherCondition stringToWeather(const std::string& s) {
    std::string x=s; for(char& c:x)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if(x=="HOT") return WeatherCondition::HOT;
    if(x=="DUSTY") return WeatherCondition::DUSTY;
    return WeatherCondition::CLEAR;
}
inline std::string foodToString(FoodCategory v) {
    switch(v) {
        case FoodCategory::KOSHARI:return "KOSHARI";
        case FoodCategory::MAHSHI:return "MAHSHI";
        case FoodCategory::SEAFOOD:return "SEAFOOD";
    } return "KOSHARI";
}
inline FoodCategory stringToFood(const std::string& s) {
    std::string x=s; for(char& c:x)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if(x=="MAHSHI")return FoodCategory::MAHSHI;
    if(x=="SEAFOOD")return FoodCategory::SEAFOOD;
    return FoodCategory::KOSHARI;
}
inline std::string campaignToString(CampaignType v) {
    switch(v) {
        case CampaignType::NONE:return "NONE";
        case CampaignType::RAMADAN:return "RAMADAN";
        case CampaignType::EID:return "EID";
        case CampaignType::WEEKEND:return "WEEKEND";
    } return "NONE";
}
inline CampaignType stringToCampaign(const std::string& s) {
    std::string x=s; for(char& c:x)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if(x=="RAMADAN")return CampaignType::RAMADAN;
    if(x=="EID")return CampaignType::EID;
    if(x=="WEEKEND")return CampaignType::WEEKEND;
    return CampaignType::NONE;
}
inline std::string statusToString(OrderStatus v) {
    switch(v) {
        case OrderStatus::PENDING:return "PENDING";
        case OrderStatus::DELIVERED:return "DELIVERED";
        case OrderStatus::CANCELLED:return "CANCELLED";
    } return "PENDING";
}
inline OrderStatus stringToStatus(const std::string& s) {
    std::string x=s; for(char& c:x)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if(x=="DELIVERED")return OrderStatus::DELIVERED;
    if(x=="CANCELLED")return OrderStatus::CANCELLED;
    return OrderStatus::PENDING;
}
#endif
