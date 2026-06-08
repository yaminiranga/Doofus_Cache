//
//  ThreadSafeCache.h
//  Core Plugin
//
//  Created by Yamini Ranga on 03/06/26.

#pragma once

#include <thread>
#include <shared_mutex>
#include <unordered_map>
#include <string>
#include <optional>
#include "Bucket.h"

class DoofusCache{
    
private:
    static constexpr std::size_t SHARD_NUM = 1;
    std::vector<Bucket> bucket;
    size_t getShardIndex(const std::string& key) const;

public:
    DoofusCache();
    
    std::string set(const std::string& key, const std::string& value, int ttl_seconds);
    std::optional<std::string> get(const std::string& key);
    void cleanExpiredKeys();
};
