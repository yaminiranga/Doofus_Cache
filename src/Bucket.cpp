//
//  Bucket.cpp
//  
//
//  Created by Yamini Ranga on 04/06/26.
//

#include "Bucket.h"
#include <shared_mutex>
#include <optional>
#include <string>
#include <iostream>

std::string Bucket::set(const std::string& key, const std::string& value, int ttl_seconds = 0) {
    
    std::unique_lock<std::shared_mutex> write_lock(shardMutex);
    std::string evictionKey = "";
    std::string evictedKey = "";
    
        // Compute deadline if TTL is provided
    bool hasTTL = (ttl_seconds > 0);
    auto expiryTime = hasTTL ? (std::chrono::steady_clock::now() + std::chrono::seconds(ttl_seconds))
    : std::chrono::steady_clock::time_point();
    
    auto it = internalMap.find(key);
    if (it != internalMap.end()) {
            // Key exists: update everything
        it->second.value = value;
        it->second.hasTTL = hasTTL;
        it->second.expiryTime = expiryTime;
        lruList.splice(lruList.begin(), lruList, it->second.listIterator);
        return evictedKey;
    }
    
        // LRU Eviction Check if full
    if (internalMap.size() >= maxBucketCapacity) {
        evictedKey = lruList.back();
        lruList.pop_back();
        internalMap.erase(evictedKey);
    }
    
    lruList.push_front(key);
    internalMap[key] = {value, lruList.begin(), expiryTime, hasTTL};
    
    return evictedKey;
}

std::optional<std::string> Bucket::get(const std::string& key){
    
    std::shared_lock<std::shared_mutex> read_lock(shardMutex);
   
    auto it = internalMap.find(key);
    if (it == internalMap.end()) {
        return std::nullopt;
    }
    
        // LAZY DELETION CHECK: Is this key expired right now?
    if (it->second.hasTTL && std::chrono::steady_clock::now() > it->second.expiryTime) {
        std::cout << "[LAZY PURGE] Key '" << key << "' requested but found expired. Evicting." << std::endl;
        lruList.erase(it->second.listIterator);
        internalMap.erase(it);
        return std::nullopt; // Act like it doesn't exist
    }
    
        // Standard LRU update if it's alive
    lruList.splice(lruList.begin(), lruList, it->second.listIterator);
    return it->second.value;
}

void Bucket::purgeExpired() {
    std::unique_lock<std::shared_mutex> write_lock(shardMutex);
    auto now = std::chrono::steady_clock::now();
    
    auto it = internalMap.begin();
    while (it != internalMap.end()) {
        if (it->second.hasTTL && now > it->second.expiryTime) {
            std::cout << "[ACTIVE JANITOR] Purging dead key from memory: " << it->first << std::endl;
            lruList.erase(it->second.listIterator);
            it = internalMap.erase(it); // Returns the next iterator safely
        } else {
            ++it;
        }
    }
}
