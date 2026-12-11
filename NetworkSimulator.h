#ifndef NETWORKSIMULATOR_H
#define NETWORKSIMULATOR_H

#include <string>
#include "core/Graph.h"
#include "core/HashTable.h"
#include "core/Types.h"

// بيبني الشبكة الافتراضية:
//   Router (192.168.1.1) في النص
//   2 Servers (192.168.1.100, 192.168.1.101)
//   10 PCs (192.168.1.10 .. 192.168.1.19)
class NetworkSimulator {
public:
    NetworkSimulator() { build(); }

    Graph& graph() { return g; }
    const Graph& graph() const { return g; }

    // البحث عن جهاز بالـ IP (من الـ Hash Table)
    Device* findDevice(const std::string &ip) { return table.find(ip); }

    // تغيير حالة جهاز (في الـ Graph والـ HashTable مع بعض)
    void setStatus(const std::string &ip, DeviceStatus status) {
        Device *d = table.find(ip);
        if (d) d->status = status;
        int id = g.findByIp(ip);
        if (id >= 0) g.getDevice(id).status = status;
    }

    void resetStatuses() {
        for (const auto &d : g.allDevices())
            setStatus(d.ip, DeviceStatus::NORMAL);
    }

    int routerId() const { return routerIdx; }

    std::vector<std::string> pcIps() const { return pcs; }
    std::vector<std::string> serverIps() const { return servers; }
    std::string routerIp() const { return "192.168.1.1"; }

private:
    Graph g;
    HashTable table;
    int routerIdx = -1;
    std::vector<std::string> pcs;
    std::vector<std::string> servers;

    int addDevice(const std::string &ip, DeviceType type) {
        Device d;
        d.ip = ip;
        d.type = type;
        d.status = DeviceStatus::NORMAL;
        int id = g.addDevice(d);
        d.id = id;
        table.insert(d);
        return id;
    }

    void build() {
        // Router
        routerIdx = addDevice("192.168.1.1", DeviceType::ROUTER);

        // 2 Servers
        for (int i = 0; i < 2; ++i) {
            std::string ip = "192.168.1." + std::to_string(100 + i);
            int id = addDevice(ip, DeviceType::SERVER);
            servers.push_back(ip);
            g.addEdge(routerIdx, id);
        }

        // 10 PCs
        std::vector<int> pcIds;
        for (int i = 0; i < 10; ++i) {
            std::string ip = "192.168.1." + std::to_string(10 + i);
            int id = addDevice(ip, DeviceType::PC);
            pcs.push_back(ip);
            pcIds.push_back(id);
            g.addEdge(routerIdx, id);   // كل PC متوصل بالـ Router
        }

        // كام اتصال إضافي بين الـ PCs نفسها (عشان الـ Graph يبقى أغنى)
        g.addEdge(pcIds[0], pcIds[1]);
        g.addEdge(pcIds[2], pcIds[3]);
        g.addEdge(pcIds[4], pcIds[5]);
        g.addEdge(pcIds[6], pcIds[7]);
        g.addEdge(pcIds[8], pcIds[9]);
    }
};

#endif // NETWORKSIMULATOR_H