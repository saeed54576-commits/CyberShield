#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <string>
#include "Types.h"

class Graph {
public:
    int addDevice(const Device &d) {
        Device dev = d;
        dev.id = static_cast<int>(devices.size());
        devices.push_back(dev);
        adj.emplace_back();
        return dev.id;
    }

    void addEdge(int a, int b) {
        if (!valid(a) || !valid(b) || a == b) return;
        if (hasEdge(a, b)) return;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    bool hasEdge(int a, int b) const {
        if (!valid(a) || !valid(b)) return false;
        for (int x : adj[a]) if (x == b) return true;
        return false;
    }

    const std::vector<int>& neighbors(int id) const { return adj[id]; }

    int deviceCount() const { return static_cast<int>(devices.size()); }
    Device& getDevice(int id) { return devices[id]; }
    const Device& getDevice(int id) const { return devices[id]; }
    const std::vector<Device>& allDevices() const { return devices; }

    // بتلاقي ID الجهاز من الـ IP
    int findByIp(const std::string &ip) const {
        for (const auto &d : devices) if (d.ip == ip) return d.id;
        return -1;
    }

    // BFS: كل الأجهزة اللي ممكن توصلها من جهاز معين
    std::vector<int> bfs(int start) const {
        std::vector<int> order;
        if (!valid(start)) return order;
        std::vector<bool> visited(devices.size(), false);
        std::queue<int> q;
        q.push(start);
        visited[start] = true;
        while (!q.empty()) {
            int cur = q.front(); q.pop();
            order.push_back(cur);
            for (int nb : adj[cur]) {
                if (!visited[nb]) { visited[nb] = true; q.push(nb); }
            }
        }
        return order;
    }

private:
    std::vector<Device> devices;
    std::vector<std::vector<int>> adj;

    bool valid(int id) const { return id >= 0 && id < static_cast<int>(devices.size()); }
};

#endif // GRAPH_H