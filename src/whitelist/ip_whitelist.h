#pragma once

#include <unordered_map>
#include <set>
#include <ctime>

extern std::unordered_map<unsigned long long, time_t> ip_whitelist;
extern std::set<unsigned long long> ip_whitelist_online;

extern const time_t IP_WHITELIST_ENTRY_LIFETIME_SECONDS;

void CleanupStaleWhitelistEntries(int timerid, void* param);
