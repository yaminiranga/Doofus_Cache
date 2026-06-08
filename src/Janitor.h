//
//  Janitor.h
//  
//
//  Created by Yamini Ranga on 10/06/26.
//

// 1. The Janitor Thread Worker Function
void runActiveJanitor(DoofusCache& cache) {
    while (true) {
            // Wake up every 5 seconds to sweep the cache
        std::this_thread::sleep_for(std::chrono::seconds(5));
        
            // This loops through all 16 shards and removes dead keys
        cache.cleanExpiredKeys();
    }
}
