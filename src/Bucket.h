//
//  Bucket.h
//  
//
//  Created by Yamini Ranga on 04/06/26.
//
#include <unordered_map>
#include <shared_mutex>
#include <list>

struct CacheEntry{
    std::string value;
    std::list<std::string>::iterator listIterator;
    std::chrono::steady_clock::time_point expiryTime;
    bool hasTTL = false;
};

class Bucket{
private:
    std::list<std::string> lruList;
    std::unordered_map<std::string, CacheEntry> internalMap;
    mutable std::shared_mutex shardMutex;
    const size_t maxBucketCapacity = 2; // Memory ceiling per shard
    
public:
    Bucket() = default;
    Bucket(const Bucket&) = delete;
    Bucket& operator=(const Bucket&) = delete;
    
    // Allow moving so we can initialize them inside a std::vector safely. Mutexes are not movable
    Bucket(Bucket&& other) noexcept {
        std::unique_lock<std::shared_mutex> lock(other.shardMutex);
        lruList = std::move(other.lruList);
        internalMap = std::move(other.internalMap);
    }
    
    std::string set(const std::string& key, const std::string& value, int ttl_seconds);
    std::optional<std::string> get(const std::string& key );
    void purgeExpired();
};
