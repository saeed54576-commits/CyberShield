#ifndef CYBERSHIELDCONTROLLER_H
#define CYBERSHIELDCONTROLLER_H

#include <string>
#include <vector>
#include <sstream>
#include <utility>
#include "core/Types.h"
#include "core/Queue.h"
#include "core/PriorityQueue.h"
#include "core/LinkedList.h"
#include "core/Stack.h"
#include "sim/NetworkSimulator.h"
#include "sim/AttackSimulator.h"
#include "engine/DetectionEngine.h"

struct AttackRecord {
    int id = 0;
    AttackType type = AttackType::DDOS;
    std::string intensity;
    int eventCount = 0;
    int alertCount = 0;
    Severity maxSeverity = Severity::LOW;
    std::string attacker;
    std::string target;
    std::string note;
    long long time = 0;
};

class CyberShieldController {
public:
    CyberShieldController()
        : attacker(net, queue, log), engine(net) {}

    // Select -> Generate -> Analyze -> Detect -> Alert
    std::vector<Alert> runAttack(const AttackConfig &cfg) {
        std::vector<Alert> result;
        if (cfg.attackerIp == cfg.targetIp) return result;

        Action act;
        act.description = "Attack started: " + toString(cfg.type) + " (" +
                          cfg.attackerIp + " -> " + cfg.targetIp + ")";
        act.ip = cfg.targetIp;
        undoStack.push(act);

        int events = attacker.run(cfg);
        engine.analyze(queue, pending);

        Alert a;
        Severity worst = Severity::LOW;
        while (pending.pop(a)) {
            result.push_back(a);
            allAlerts.push_back(a);
            if (static_cast<int>(a.severity) > static_cast<int>(worst)) worst = a.severity;
        }

        AttackRecord rec;
        rec.id = static_cast<int>(history.size()) + 1;
        rec.type = cfg.type;
        rec.intensity = toString(cfg.intensity);
        rec.eventCount = events;
        rec.alertCount = static_cast<int>(result.size());
        rec.maxSeverity = worst;
        rec.attacker = attacker.sourceCount() > 1
                           ? attacker.lastAttacker() + " (+" + std::to_string(attacker.sourceCount() - 1) + " bots)"
                           : attacker.lastAttacker();
        rec.target = attacker.lastTarget();
        rec.note = attacker.note();
        rec.time = attacker.currentTime();
        history.push_back(rec);

        return result;
    }

    bool undoLast() {
        Action act;
        if (!undoStack.pop(act)) return false;
        net.resetStatuses();
        attacker.clearLines();
        if (!history.empty()) history.pop_back();
        return true;
    }

    void resetAll() {
        net.resetStatuses();
        attacker.clearLines();
        history.clear();
        allAlerts.clear();
        undoStack.clear();
        pending.clear();
        queue.clear();
        log.clear();
    }

    // ---------- بيانات للواجهة ----------
    NetworkSimulator& network() { return net; }
    const std::vector<AttackRecord>& attackHistory() const { return history; }
    const std::vector<Alert>& alerts() const { return allAlerts; }
    std::vector<NetworkEvent> eventLog() const { return log.toVector(); }
    int undoDepth() const { return undoStack.size(); }
    const std::vector<std::pair<std::string, std::string>>& attackLines() const {
        return attacker.lines();
    }

    std::string generateReport() const {
        std::ostringstream out;
        out << "===== CyberShield Report =====\n";
        out << "Total attacks simulated: " << history.size() << "\n";
        out << "Total alerts: " << allAlerts.size() << "\n\n";

        for (const auto &r : history) {
            out << "#" << r.id << "  " << toString(r.type)
            << "  (intensity: " << r.intensity << ")\n";
            out << "   Events generated : " << r.eventCount << "\n";
            out << "   Alerts raised    : " << r.alertCount << "\n";
            out << "   Max severity     : " << toString(r.maxSeverity) << "\n";
            out << "   Source           : " << r.attacker << "\n";
            out << "   Target           : " << r.target << "\n";
            out << "   Details          : " << r.note << "\n\n";
        }

        out << "--- Device Status ---\n";
        for (const auto &d : net.graph().allDevices()) {
            out << d.ip << "  [" << toString(d.type) << "]  "
                << toString(d.status) << "\n";
        }
        return out.str();
    }

private:
    NetworkSimulator net;
    EventQueue queue;
    EventLog log;
    AlertQueue pending;
    ActionStack undoStack;
    AttackSimulator attacker;
    DetectionEngine engine;

    std::vector<AttackRecord> history;
    std::vector<Alert> allAlerts;
};

#endif // CYBERSHIELDCONTROLLER_H