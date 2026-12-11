#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <list>
#include <vector>
#include "Types.h"

// Hash Table: المفتاح = IP ، القيمة = Device
class HashTable {
public:
    explicit HashTable(int size = 31) : buckets(size) {}

    void insert(const Device &d) {
        int idx = hashFunc(d.ip);
        for (auto &dev : buckets[idx]) {
            if (dev.ip == d.ip) { dev = d; return; }   // تحديث لو موجود
        }
        buckets[idx].push_back(d);
        count++;
    }

    // بترجع pointer للجهاز أو nullptr لو مش موجود
    Device* find(const std::string &ip) {
        int idx = hashFunc(ip);
        for (auto &dev : buckets[idx]) {
            if (dev.ip == ip) return &dev;
        }
        return nullptr;
    }

    bool remove(const std::string &ip) {
        int idx = hashFunc(ip);
        for (auto it = buckets[idx].begin(); it != buckets[idx].end(); ++it) {
            if (it->ip == ip) {
                buckets[idx].erase(it);
                count--;
                return true;
            }
        }
        return false;
    }

    int size() const { return count; }

    std::vector<Device> getAll() const {
        std::vector<Device> all;
        for (const auto &bucket : buckets)
            for (const auto &dev : bucket)
                all.push_back(dev);
        return all;
    }

private:
    std::vector<std::list<Device>> buckets;
    int count = 0;

    int hashFunc(const std::string &key) const {
        unsigned long h = 5381;
        for (char c : key) h = h * 33 + static_cast<unsigned char>(c);
        return static_cast<int>(h % buckets.size());
    }
};

#endif // HASHTABLE_H