#include <iostream>
#include <unordered_map>
#include <list>
#include <cassert>

template <typename Key, typename Value>
class LRUCache {
public:
    explicit LRUCache(size_t capacity) : capacity_(capacity) {}

    Value* Get(const Key& key) {
        if (capacity_ == 0) {
            return nullptr;
        }

        auto iter = cache_map_.find(key);
        if (iter == cache_map_.end()) {
            return nullptr;
        }

        cache_list_.splice(cache_list_.begin(), cache_list_, iter->second);
        return &iter->second->second;
    }

    void Put(const Key& key, const Value& value) {
        if (capacity_ == 0) { 
            return;
        }

        auto iter = cache_map_.find(key);
        if (iter != cache_map_.end()) {
            iter->second->second = value;
            cache_list_.splice(cache_list_.begin(), cache_list_, iter->second);
            return;
        }

        if (cache_map_.size() >= capacity_) {
            auto last = cache_list_.end();
            last--;
            cache_map_.erase(last->first);
            cache_list_.pop_back();
        }

        cache_list_.emplace_front(key, value);
        cache_map_[key] = cache_list_.begin();
    }

    size_t Size() const {
        return cache_map_.size();
    }

    bool Contains(const Key& key) const {
        return cache_map_.find(key) != cache_map_.end();
    }

private:
    size_t capacity_;
    std::list<std::pair<Key, Value>> cache_list_;
    std::unordered_map<Key, typename std::list<std::pair<Key, Value>>::iterator> cache_map_;
};

extern void RunTests() {
    std::cout << "Running LRUCache tests...\n";

    // Test 1: Empty cache
    {
        LRUCache<int, std::string> cache(2);
        assert(cache.Size() == 0);
        assert(cache.Get(1) == nullptr);
        assert(!cache.Contains(1));
        std::cout << "Test 1 passed: Empty cache\n";
    }

    // Test 2: Put and get single item
    {
        LRUCache<int, std::string> cache(2);
        cache.Put(1, "one");
        assert(cache.Size() == 1);
        assert(cache.Contains(1));
        assert(*cache.Get(1) == "one");
        std::cout << "Test 2 passed: Put and get single item\n";
    }

    // Test 3: Put and get multiple items within capacity
    {
        LRUCache<int, std::string> cache(2);
        cache.Put(1, "one");
        cache.Put(2, "two");
        assert(cache.Size() == 2);
        assert(*cache.Get(1) == "one");
        assert(*cache.Get(2) == "two");
        std::cout << "Test 3 passed: Put and get multiple items within capacity\n";
    }

    // Test 4: Eviction when exceeding capacity
    {
        LRUCache<int, std::string> cache(2);
        cache.Put(1, "one");
        cache.Put(2, "two");
        cache.Put(3, "three"); // Should evict 1
        assert(cache.Size() == 2);
        assert(!cache.Contains(1));
        assert(*cache.Get(2) == "two");
        assert(*cache.Get(3) == "three");
        std::cout << "Test 4 passed: Eviction when exceeding capacity\n";
    }

    // Test 5: Get updates recently used
    {
        LRUCache<int, std::string> cache(2);
        cache.Put(1, "one");
        cache.Put(2, "two");
        // Use 1, now 2 becomes LRU
        assert(*cache.Get(1) == "one");
        cache.Put(3, "three"); // Should evict 2
        assert(cache.Size() == 2);
        assert(*cache.Get(1) == "one");
        assert(*cache.Get(3) == "three");
        assert(!cache.Contains(2));
        std::cout << "Test 5 passed: Get updates recently used\n";
    }

    // Test 6: Update existing key
    {
        LRUCache<int, std::string> cache(2);
        cache.Put(1, "one");
        cache.Put(1, "new one");
        assert(cache.Size() == 1);
        assert(*cache.Get(1) == "new one");
        std::cout << "Test 6 passed: Update existing key\n";
    }

    // Test 7: Capacity 1
    {
        LRUCache<int, std::string> cache(1);
        cache.Put(1, "one");
        assert(*cache.Get(1) == "one");
        cache.Put(2, "two");
        assert(!cache.Contains(1));
        assert(*cache.Get(2) == "two");
        std::cout << "Test 7 passed: Capacity 1\n";
    }

    // Test 8: Zero capacity
    {
        LRUCache<int, std::string> cache(0);
        cache.Put(1, "one");
        assert(cache.Size() == 0);
        assert(!cache.Contains(1));
        std::cout << "Test 8 passed: Zero capacity\n";
    }

    std::cout << "All tests passed successfully!\n";
}

int main() {
    RunTests();
}