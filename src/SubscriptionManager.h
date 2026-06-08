#pragma once
#include <vector>
#include <string>
#include "Subscription.h"

class SubscriptionManager {
public:
    void add(const Subscription& sub);
    bool remove(const std::string& id_or_name);
    bool edit(const std::string& id, const Subscription& new_sub);
    
    std::vector<Subscription> searchByName(const std::string& name) const;
    std::vector<Subscription> filterByCategory(const std::string& category) const;
    std::vector<Subscription> filterByCost(double min, double max) const;
    
    void sortByCost(bool ascending);
    void sortByDate();
    void sortByName();
    
    double getTotalMonthlyCost() const;
    std::vector<Subscription> getDueIn7Days() const;
    std::vector<std::pair<std::string, double>> getTop3Categories() const;
    
    const std::vector<Subscription>& getAll() const { return subscriptions; }
    void clear() { subscriptions.clear(); }

private:
    std::vector<Subscription> subscriptions;
    bool isIdUnique(const std::string& id) const;
};