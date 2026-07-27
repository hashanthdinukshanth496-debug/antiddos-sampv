#include "ip_whitelist.h"

std::unordered_map<unsigned long long, time_t> ip_whitelist;
std::set<unsigned long long> ip_whitelist_online;

const time_t IP_WHITELIST_ENTRY_LIFETIME_SECONDS = 86400;

void CleanupStaleWhitelistEntries(int timerid, void* param)
{
    time_t now = time(NULL);
    for (auto it = ip_whitelist.begin(); it != ip_whitelist.end(); )
    {
        if (ip_whitelist_online.find(it->first) == ip_whitelist_online.end() && 
            now - it->second > IP_WHITELIST_ENTRY_LIFETIME_SECONDS)
        {
            it = ip_whitelist.erase(it);
        }
        else
        {
            ++it;
        }
    }
}