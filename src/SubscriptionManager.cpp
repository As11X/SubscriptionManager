#include "SubscriptionManager.h"
#include <algorithm>
#include <map>

void SubscriptionManager::add(const Subscription& sub) {
    if (sub.isValid() && isIdUnique(sub.id)) {
        subscriptions.push_back(sub);
    }
}

bool SubscriptionManager::remove(const std::string& id_or_name) {
    auto it = std::remove_if(subscriptions.begin(), subscriptions.end(),
        [&](const Subscription& s) {
            return s.id == id_or_name || toLower(s.service_name) == toLower(id_or_name);
        });
    if (it != subscriptions.end()) {
        subscriptions.erase(it, subscriptions.end());
        return true;
    }
    return false;
}

bool SubscriptionManager::edit(const std::string& id, const Subscription& new_sub) {
    for (auto& sub : subscriptions) {
        if (sub.id == id) {
            if (new_sub.isValid() && (new_sub.id == id || isIdUnique(new_sub.id))) {
                sub = new_sub;
                return true;
            }
        }
    }
    return false;
}

bool SubscriptionManager::isIdUnique(const std::string& id) const {
    for (const auto& sub : subscriptions) {
        if (sub.id == id) return false;
    }
    return true;
}

std::vector<Subscription> SubscriptionManager::searchByName(const std::string& name) const {
    std::vector<Subscription> res;
    std::string lower_name = toLower(name);
    for (const auto& sub : subscriptions) {
        if (toLower(sub.service_name).find(lower_name) != std::string::npos) {
            res.push_back(sub);
        }
    }
    return res;
}

std::vector<Subscription> SubscriptionManager::filterByCategory(const std::string& category) const {
    std::vector<Subscription> res;
    for (const auto& sub : subscriptions) {
        if (sub.category == category) res.push_back(sub);
    }
    return res;
}

std::vector<Subscription> SubscriptionManager::filterByCost(double min, double max) const {
    std::vector<Subscription> res;
    for (const auto& sub : subscriptions) {
        if (sub.monthly_cost >= min && sub.monthly_cost <= max) res.push_back(sub);
    }
    return res;
}

void SubscriptionManager::sortByCost(bool ascending) {
    std::sort(subscriptions.begin(), subscriptions.end(), [ascending](const Subscription& a, const Subscription& b) {
        return ascending ? (a.monthly_cost < b.monthly_cost) : (a.monthly_cost > b.monthly_cost);
    });
}

void SubscriptionManager::sortByDate() {
    std::sort(subscriptions.begin(), subscriptions.end(), [](const Subscription& a, const Subscription& b) {
        return dateToDays(a.next_payment_date) < dateToDays(b.next_payment_date);
    });
}

void SubscriptionManager::sortByName() {
    std::sort(subscriptions.begin(), subscriptions.end(), [](const Subscription& a, const Subscription& b) {
        return toLower(a.service_name) < toLower(b.service_name);
    });
}

double SubscriptionManager::getTotalMonthlyCost() const {
    double total = 0.0;
    for (const auto& sub : subscriptions) {
        if (sub.status == "Активна") total += sub.monthly_cost;
    }
    return total;
}

std::vector<Subscription> SubscriptionManager::getDueIn7Days() const {
    std::vector<Subscription> res;
    int today = dateToDays("2026-06-08");
    for (const auto& sub : subscriptions) {
        int days = dateToDays(sub.next_payment_date);
        if (sub.status == "Активна" && days >= today && days <= today + 7) {
            res.push_back(sub);
        }
    }
    return res;
}

std::vector<std::pair<std::string, double>> SubscriptionManager::getTop3Categories() const {
    std::map<std::string, double> cat_costs;
    for (const auto& sub : subscriptions) {
        if (sub.status == "Активна") {
            cat_costs[sub.category] += sub.monthly_cost;
        }
    }
    std::vector<std::pair<std::string, double>> sorted_cats(cat_costs.begin(), cat_costs.end());
    std::sort(sorted_cats.begin(), sorted_cats.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });
    if (sorted_cats.size() > 3) sorted_cats.resize(3);
    return sorted_cats;
}