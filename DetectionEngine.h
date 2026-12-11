#ifndef DETECTIONENGINE_H
#define DETECTIONENGINE_H

#include <string>
#include <vector>
#include <set>
#include <map>
#include "core/Types.h"
#include "core/Queue.h"
#include "core/PriorityQueue.h"
#include "sim/NetworkSimulator.h"

// محرك الاكتشاف: بيحلل الأحداث ويطلّع تنبيهات
class DetectionEngine {
public:
    explicit DetectionEngine(NetworkSimulator &net) : net(net) {}

    // الحدود (Thresholds)
    int ddosThreshold = 50;        // طلبات اتصال على نفس الهدف في النافذة
    int ddosWindow = 10;           // النافذة الزمنية بالثواني
    int portScanThreshold = 15;    // عدد بورتات مختلفة من مصدر واحد
    int bruteForceThreshold = 10;  // محاولات دخول فاشلة من مصدر واحد
    int suspiciousThreshold = 8;   // باكتات مشبوهة من مصدر واحد

    // بتحلل كل الأحداث اللي في الـ Queue وبترجع عدد التنبيهات الجديدة
    int analyze(EventQueue &queue, AlertQueue &alerts) {
        reset();
        int before = nextAlertId;

        // 1) اقرأ كل الأحداث وجمّع إحصائيات
        NetworkEvent e;
        while (queue.dequeue(e)) {
            lastTime = e.timestamp;
            switch (e.type) {
            case EventType::CONNECTION_REQUEST:
                connTimes[e.targetIp].push_back(e.timestamp);
                connSources[e.targetIp].insert(e.sourceIp);
                break;
            case EventType::PORT_ACCESS:
                ports[{e.sourceIp, e.targetIp}].insert(e.port);
                break;
            case EventType::LOGIN_FAILED:
                failed[{e.sourceIp, e.targetIp}]++;
                break;
            case EventType::LOGIN_SUCCESS:
                successes[{e.sourceIp, e.targetIp}]++;
                break;
            case EventType::SUSPICIOUS_PACKET:
                suspicious[{e.sourceIp, e.targetIp}]++;
                break;
            }
        }

        detectDDoS(alerts);
        detectPortScan(alerts);
        detectBruteForce(alerts);
        detectSuspicious(alerts);

        return nextAlertId - before;
    }

private:
    typedef std::pair<std::string, std::string> IpPair;

    NetworkSimulator &net;
    int nextAlertId = 1;
    long long lastTime = 0;

    std::map<std::string, std::vector<long long>> connTimes;
    std::map<std::string, std::set<std::string>> connSources;
    std::map<IpPair, std::set<int>> ports;
    std::map<IpPair, int> failed;
    std::map<IpPair, int> successes;
    std::map<IpPair, int> suspicious;

    void reset() {
        connTimes.clear();
        connSources.clear();
        ports.clear();
        failed.clear();
        successes.clear();
        suspicious.clear();
    }

    void raise(AlertQueue &alerts, AttackType type, const std::string &src,
               const std::string &dst, Severity sev, long long time) {
        Alert a;
        a.id = nextAlertId++;
        a.attackType = type;
        a.sourceIp = src;
        a.targetIp = dst;
        a.severity = sev;
        a.detectionTime = time;
        alerts.push(a);
    }

    // أكبر عدد أحداث جوه نافذة زمنية (Sliding Window)
    int maxInWindow(const std::vector<long long> &times, int window) const {
        int best = 0, left = 0;
        for (int right = 0; right < static_cast<int>(times.size()); ++right) {
            while (times[right] - times[left] > window) left++;
            best = std::max(best, right - left + 1);
        }
        return best;
    }

    // الخطورة بتزيد حسب نسبة الحد المتعدّى
    Severity levelFor(int value, int threshold) const {
        if (value >= threshold * 4) return Severity::CRITICAL;
        if (value >= threshold * 2) return Severity::HIGH;
        if (value >= threshold * 1.5) return Severity::MEDIUM;
        return Severity::LOW;
    }

    void detectDDoS(AlertQueue &alerts) {
        for (const auto &kv : connTimes) {
            int peak = maxInWindow(kv.second, ddosWindow);
            if (peak >= ddosThreshold) {
                std::string src = connSources[kv.first].size() > 1
                                      ? "multiple sources" : *connSources[kv.first].begin();
                raise(alerts, AttackType::DDOS, src, kv.first,
                      levelFor(peak, ddosThreshold), lastTime);
            }
        }
    }

    void detectPortScan(AlertQueue &alerts) {
        for (const auto &kv : ports) {
            int n = static_cast<int>(kv.second.size());
            if (n >= portScanThreshold)
                raise(alerts, AttackType::PORT_SCAN, kv.first.first, kv.first.second,
                      levelFor(n, portScanThreshold), lastTime);
        }
    }

    void detectBruteForce(AlertQueue &alerts) {
        for (const auto &kv : failed) {
            if (kv.second >= bruteForceThreshold) {
                Severity sev = levelFor(kv.second, bruteForceThreshold);
                // لو بعد الفشل نجح دخول = اختراق فعلي، الخطورة CRITICAL
                if (successes.count(kv.first)) sev = Severity::CRITICAL;
                raise(alerts, AttackType::BRUTE_FORCE, kv.first.first, kv.first.second,
                      sev, lastTime);
            }
        }
    }

    void detectSuspicious(AlertQueue &alerts) {
        for (const auto &kv : suspicious) {
            if (kv.second >= suspiciousThreshold)
                raise(alerts, AttackType::SUSPICIOUS_TRAFFIC, kv.first.first, kv.first.second,
                      levelFor(kv.second, suspiciousThreshold), lastTime);
        }
    }
};

#endif // DETECTIONENGINE_H