#pragma once
#include <vector>
#include <string>
#include "Subscription.h"

class FileIO {
public:
    static bool load(const std::string& filename, std::vector<Subscription>& subs);
    static bool save(const std::string& filename, const std::vector<Subscription>& subs);
};