#include "Subscription.h"
#include <cstdio>
#include <algorithm>
#include <vector>

bool Subscription::isValid() const {
    if (id.empty() || service_name.empty() || category.empty() || status.empty()) return false;
    if (monthly_cost <= 0.0) return false;
    
    if (next_payment_date.length() != 10 || next_payment_date[4] != '-' || next_payment_date[7] != '-') return false;
    
    std::vector<std::string> valid_cats = {"Развлечения", "Софт", "Обучение", "Коммунальные", "Другое"};
    bool cat_ok = false;
    for (const auto& c : valid_cats) if (category == c) cat_ok = true;
    if (!cat_ok) return false;

    return dateToDays(next_payment_date) >= 0;
}

int dateToDays(const std::string& date) {
    int y, m, d;
    if (std::sscanf(date.c_str(), "%d-%d-%d", &y, &m, &d) == 3) {
        if (m <= 2) { y--; m += 12; }
        return 365 * y + y / 4 - y / 100 + y / 400 + (153 * (m - 3) + 2) / 5 + d;
    }
    return -1;
}

std::string toLower(const std::string& str) {
    std::string res = str;
    std::transform(res.begin(), res.end(), res.begin(), ::tolower);
    return res;
}