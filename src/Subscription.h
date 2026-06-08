#pragma once
#include <string>

struct Subscription {
    std::string id;
    std::string service_name;
    std::string category;
    double monthly_cost;
    std::string billing_cycle;
    std::string next_payment_date;
    std::string status;

    bool isValid() const;
};

int dateToDays(const std::string& date);
std::string toLower(const std::string& str);