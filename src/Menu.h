#pragma once
#include "SubscriptionManager.h"
#include <string>

class Menu {
public:
    Menu(SubscriptionManager& manager, const std::string& filename);
    void run();
private:
    SubscriptionManager& manager;
    std::string filename;
    
    void printSubscriptions(const std::vector<Subscription>& subs) const;
    void clearInputBuffer();
    Subscription promptForSubscription(bool isEdit = false, std::string existingId = "");
};