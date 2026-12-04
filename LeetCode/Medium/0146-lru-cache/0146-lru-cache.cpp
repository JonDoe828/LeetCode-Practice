class LRUCache {
public:
    int capacity_;
    std::unordered_map<int, pair<int, list<int>::iterator>> hashMap_;
    std::list<int> list_;

    LRUCache(int capacity) { capacity_ = capacity; }

    int get(int key) {
        auto it = hashMap_.find(key);
        if (it == hashMap_.end()) {
            return -1;
        } else {
            list_.splice(list_.begin(), list_, it->second.second);
            return it->second.first;
        }
    }

    void put(int key, int value) {
        auto it = hashMap_.find(key);
        if (it != hashMap_.end()) {
            it->second.first = value;
            list_.splice(list_.begin(), list_, it->second.second);
            return;
        }
        if (list_.size() == capacity_) {
            hashMap_.erase(list_.back());
            list_.pop_back();
        }
        list_.push_front(key);
        hashMap_[key] = {value, list_.begin()};
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */