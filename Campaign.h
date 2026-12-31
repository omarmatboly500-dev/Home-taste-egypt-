#ifndef CAMPAIGN_H
#define CAMPAIGN_H
#include <string>
#include "Enums.h"

class Campaign {
private:
    int campaignId;
    std::string name;
    CampaignType type;
    double defaultDiscountPercent;
public:
    Campaign();
    Campaign(int id,const std::string& name,CampaignType type,double discount);
    void displayCampaign() const;
    int getCampaignId() const;
    std::string getName() const;
    CampaignType getType() const;
    double getDefaultDiscountPercent() const;
};
#endif
