//
//  ThreadSafeCache.cpp
//  Core Plugin
//
//  Created by Yamini Ranga on 03/06/26.
//
#include "DoofusCache.h"


DoofusCache::DoofusCache() : bucket(SHARD_NUM)
{}

size_t DoofusCache::getShardIndex(const std::string& key) const{
    std::hash<std::string> stringHasher;
    return stringHasher(key) % SHARD_NUM;
    
}

std::string DoofusCache::set(const std::string& key, const std::string& value, int ttl_seconds = 0) {
    const size_t index = getShardIndex(key);
    return bucket[index].set(key, value, ttl_seconds);
}

std::optional<std::string> DoofusCache::get(const std::string& key){
    const size_t index = getShardIndex(key);
    return bucket[index].get(key);
}

    // Direct interface for our background thread to sweep all individual shards
void DoofusCache::cleanExpiredKeys() {
    for (size_t i = 0; i < SHARD_NUM; ++i) {
        bucket[i].purgeExpired();
    }
}
