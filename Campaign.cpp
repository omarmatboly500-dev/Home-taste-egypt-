#include "Campaign.h"
#include <iostream>
#include <iomanip>
Campaign::Campaign():campaignId(0),name(""),type(CampaignType::NONE),defaultDiscountPercent(0){}
Campaign::Campaign(int id,const std::string& n,CampaignType t,double d):campaignId(id),name(n),type(t),defaultDiscountPercent(d){}
void Campaign::displayCampaign() const{std::cout<<"Campaign #"<<campaignId<<" | "<<name<<" ("<<campaignToString(type)<<") | Discount: "<<std::fixed<<std::setprecision(1)<<defaultDiscountPercent<<"%\n";}
int Campaign::getCampaignId() const{return campaignId;}
std::string Campaign::getName() const{return name;}
CampaignType Campaign::getType() const{return type;}
double Campaign::getDefaultDiscountPercent() const{return defaultDiscountPercent;}
