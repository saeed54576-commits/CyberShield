#ifndef ATTACKSIMULATOR_H
#define ATTACKSIMULATOR_H

#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <random>
#include <utility>
#include "core/Types.h"
#include "core/Queue.h"
#include "core/LinkedList.h"
#include "sim/NetworkSimulator.h"

enum class Intensity { LOW = 0, MEDIUM = 1, HIGH = 2 };

inline std::string toString(Intensity i) {
    switch (i) {
    case Intensity::LOW: return "Low";
    case Intensity::MEDIUM: return "Medium";
    case Intensity::HIGH: return "High";
    }
    return "Unknown";
}

// اختيارات اللجنة
struct AttackConfig {
    AttackType type = AttackType::DDOS;
    std::string attackerIp;
    std::string targetIp;
    Intensity intensity = Intensity::MEDIUM;
};

// بيولّد أحداث افتراضية (محاكاة فقط، من غير أي اتصال حقيقي)
class AttackSimulator {
public:
    AttackSimulator(NetworkSimulator &net, EventQueue &queue, EventLog &log)
        : net(net), queue(queue), log(log), rng(std::random_device{}()) {}

    // بتشغّل الهجوم وبترجع عدد الأحداث اللي اتولدت
    int run(const AttackConfig &cfg) {
        buffer.clear();
        sources.clear();
        lineList.clear();
        noteText.clear();
        attackerIp = cfg.attackerIp;
        targetIp = cfg.targetIp;

        long long t0 = clock;
        addBackground(t0, rnd(25, 40), 40);   // ترافيك عادي
        long long start = t0 + 15;            // الهجوم يبدأ بعد شوية ترافيك عادي

        switch (cfg.type) {
        case AttackType::DDOS:               simulateDDoS(start, cfg.intensity); break;
        case AttackType::PORT_SCAN:          simulatePortScan(start, cfg.intensity); break;
        case AttackType::BRUTE_FORCE:        simulateBruteForce(start, cfg.intensity); break;
        case AttackType::SUSPICIOUS_TRAFFIC: simulateSuspicious(start, cfg.intensity); break;
        }

        int count = static_cast<int>(buffer.size());
        flush();
        clock = t0 + 60;
        return count;
    }

    std::string lastAttacker() const { return attackerIp; }
    std::string lastTarget() const { return targetIp; }
    long long currentTime() const { return clock; }
    std::string note() const { return noteText; }
    int sourceCount() const { return static_cast<int>(sources.size()); }

    // خطوط الهجوم (مهاجم -> هدف) عشان الـ Network Map
    const std::vector<std::pair<std::string, std::string>>& lines() const { return lineList; }
    void clearLines() { lineList.clear(); }

private:
    NetworkSimulator &net;
    EventQueue &queue;
    EventLog &log;

    int nextId = 1;
    long long clock = 1000;
    std::string attackerIp;
    std::string targetIp;
    std::string noteText;
    std::vector<std::string> sources;
    std::vector<std::pair<std::string, std::string>> lineList;
    std::vector<NetworkEvent> buffer;
    std::mt19937 rng;

    // ---------- أدوات ----------
    int rnd(int a, int b) {
        return std::uniform_int_distribution<int>(a, b)(rng);
    }

    int pick(Intensity in, int low, int med, int high) const {
        if (in == Intensity::LOW) return low;
        if (in == Intensity::MEDIUM) return med;
        return high;
    }

    const std::string& pickFrom(const std::vector<std::string> &v) {
        return v[rnd(0, static_cast<int>(v.size()) - 1)];
    }

    void addEvent(EventType type, const std::string &src, const std::string &dst,
                  int port, long long time) {
        NetworkEvent e;
        e.type = type;
        e.sourceIp = src;
        e.targetIp = dst;
        e.port = port;
        e.timestamp = time;
        buffer.push_back(e);
    }

    // ترتيب الأحداث زمنياً ثم إدخالها في الـ Queue والـ Linked List
    void flush() {
        std::stable_sort(buffer.begin(), buffer.end(),
                         [](const NetworkEvent &a, const NetworkEvent &b) {
                             return a.timestamp < b.timestamp;
                         });
        for (auto &e : buffer) {
            e.id = nextId++;
            queue.enqueue(e);   // للتحليل
            log.append(e);      // للسجل
        }
        buffer.clear();
    }

    // ---------- ترافيك عادي ----------
    void addBackground(long long t0, int count, int span) {
        std::vector<std::string> pool;
        for (const auto &ip : net.pcIps())
            if (ip != attackerIp) pool.push_back(ip);
        std::vector<std::string> servers = net.serverIps();
        static const int webPorts[] = {80, 443, 53, 8080};

        for (int i = 0; i < count; ++i) {
            std::string src = pickFrom(pool);
            std::string dst = pickFrom(servers);
            if (rnd(1, 100) <= 15) {
                const std::string &other = pickFrom(pool);
                if (other != src) dst = other;
            }
            long long t = t0 + rnd(0, span);
            int r = rnd(1, 100);
            if (r <= 80)
                addEvent(EventType::CONNECTION_REQUEST, src, dst, webPorts[rnd(0, 3)], t);
            else if (r <= 90)
                addEvent(EventType::LOGIN_SUCCESS, src, dst, 22, t);
            else if (r <= 96)
                addEvent(EventType::LOGIN_FAILED, src, dst, 22, t);   // غلطة باسوورد بريئة
            else
                addEvent(EventType::PORT_ACCESS, src, dst, rnd(1, 1024), t);
        }
    }

    // ---------- 1) DDoS (Botnet) ----------
    void simulateDDoS(long long start, Intensity in) {
        int botTotal = pick(in, 2, 4, 7);
        sources.push_back(attackerIp);

        std::vector<std::string> pcs = net.pcIps();
        std::shuffle(pcs.begin(), pcs.end(), rng);
        for (const auto &ip : pcs) {
            if (static_cast<int>(sources.size()) >= botTotal) break;
            if (ip == attackerIp || ip == targetIp) continue;
            sources.push_back(ip);
        }

        int total = pick(in, 60, 130, 320);
        for (int i = 0; i < total; ++i) {
            const std::string &src = sources[i % sources.size()];
            addEvent(EventType::CONNECTION_REQUEST, src, targetIp,
                     rnd(0, 1) ? 80 : 443, start + rnd(0, 8));
        }

        for (const auto &ip : sources) {
            net.setStatus(ip, DeviceStatus::COMPROMISED);
            lineList.push_back({ip, targetIp});
        }
        net.setStatus(targetIp, DeviceStatus::UNDER_ATTACK);
        noteText = "Botnet of " + std::to_string(sources.size()) + " hosts flooded the target";
    }

    // ---------- 2) Port Scan ----------
    void simulatePortScan(long long start, Intensity in) {
        sources.push_back(attackerIp);
        int total = pick(in, 20, 40, 90);

        std::vector<int> common = {21, 22, 23, 25, 53, 80, 110, 135, 139, 443, 445, 3306, 3389, 8080};
        std::shuffle(common.begin(), common.end(), rng);

        std::set<int> chosen;
        int commonCount = std::min(static_cast<int>(common.size()), total / 2);
        for (int i = 0; i < commonCount; ++i) chosen.insert(common[i]);
        while (static_cast<int>(chosen.size()) < total) chosen.insert(rnd(1, 1024));

        std::vector<int> ports(chosen.begin(), chosen.end());
        std::shuffle(ports.begin(), ports.end(), rng);   // عشوائية مش بالترتيب
        for (int p : ports)
            addEvent(EventType::PORT_ACCESS, attackerIp, targetIp, p, start + rnd(0, 20));

        net.setStatus(targetIp, DeviceStatus::UNDER_ATTACK);
        lineList.push_back({attackerIp, targetIp});
        noteText = std::to_string(total) + " distinct ports probed in random order";
    }

    // ---------- 3) Brute Force ----------
    void simulateBruteForce(long long start, Intensity in) {
        sources.push_back(attackerIp);

        int port = 22;
        Device *d = net.findDevice(targetIp);
        if (d) {
            if (d->type == DeviceType::ROUTER) port = 23;
            else if (d->type == DeviceType::PC) port = 3389;
        }

        int failed = pick(in, 12, 25, 60);
        for (int i = 0; i < failed; ++i)
            addEvent(EventType::LOGIN_FAILED, attackerIp, targetIp, port, start + rnd(0, 40));

        int chance = pick(in, 10, 30, 60);   // احتمال النجاح %
        bool success = rnd(1, 100) <= chance;
        if (success) {
            addEvent(EventType::LOGIN_SUCCESS, attackerIp, targetIp, port, start + 41);
            net.setStatus(targetIp, DeviceStatus::COMPROMISED);
            noteText = "Attacker GAINED ACCESS after " + std::to_string(failed) + " failed attempts";
        } else {
            net.setStatus(targetIp, DeviceStatus::UNDER_ATTACK);
            noteText = std::to_string(failed) + " failed attempts, access was NOT gained";
        }
        lineList.push_back({attackerIp, targetIp});
    }

    // ---------- 4) Suspicious Traffic + انتشار ----------
    void simulateSuspicious(long long start, Intensity in) {
        sources.push_back(attackerIp);
        static const int oddPorts[] = {4444, 6667, 31337, 1337};
        int port = oddPorts[rnd(0, 3)];

        int total = pick(in, 9, 20, 40);
        for (int i = 0; i < total; ++i)
            addEvent(EventType::SUSPICIOUS_PACKET, attackerIp, targetIp, port, start + rnd(0, 30));

        net.setStatus(attackerIp, DeviceStatus::COMPROMISED);
        net.setStatus(targetIp, DeviceStatus::UNDER_ATTACK);
        lineList.push_back({attackerIp, targetIp});

        // الانتشار لأقرب أجهزة (BFS على الـ Graph)
        int spreadCount = pick(in, 0, 1, 2);
        int spread = 0;
        const Graph &g = net.graph();
        int aid = g.findByIp(attackerIp);
        std::vector<int> order = g.bfs(aid);
        for (int id : order) {
            if (spread >= spreadCount) break;
            const Device &dv = g.getDevice(id);
            if (dv.ip == attackerIp || dv.ip == targetIp || dv.type == DeviceType::ROUTER)
                continue;
            for (int k = 0; k < 10; ++k)
                addEvent(EventType::SUSPICIOUS_PACKET, attackerIp, dv.ip, 445, start + rnd(5, 35));
            net.setStatus(dv.ip, DeviceStatus::COMPROMISED);
            lineList.push_back({attackerIp, dv.ip});
            spread++;
        }
        noteText = "Malicious host on port " + std::to_string(port) +
                   ", spread to " + std::to_string(spread) + " more host(s)";
    }
};

#endif // ATTACKSIMULATOR_H