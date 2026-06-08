#include "FileIO.h"
#include <fstream>
#include <sstream>

bool FileIO::load(const std::string& filename, std::vector<Subscription>& subs) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        Subscription sub;
        std::string cost_str;
        
        if (std::getline(ss, sub.id, ',') &&
            std::getline(ss, sub.service_name, ',') &&
            std::getline(ss, sub.category, ',') &&
            std::getline(ss, cost_str, ',') &&
            std::getline(ss, sub.billing_cycle, ',') &&
            std::getline(ss, sub.next_payment_date, ',') &&
            std::getline(ss, sub.status, ',')) {
            
            sub.monthly_cost = std::stod(cost_str);
            if (sub.isValid()) {
                subs.push_back(sub);
            }
        }
    }
    return true;
}

bool FileIO::save(const std::string& filename, const std::vector<Subscription>& subs) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;

    for (const auto& sub : subs) {
        file << sub.id << "," << sub.service_name << "," << sub.category << ","
             << sub.monthly_cost << "," << sub.billing_cycle << ","
             << sub.next_payment_date << "," << sub.status << "\n";
    }
    return true;
}