#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <ctime>

// ---------- أنواع الأجهزة ----------
enum class DeviceType { PC, SERVER, ROUTER };
enum class DeviceStatus { NORMAL, UNDER_ATTACK, COMPROMISED, OFFLINE };

struct Device {
    int id = -1;
    std::string ip;
    DeviceType type = DeviceType::PC;
    DeviceStatus status = DeviceStatus::NORMAL;
};

// ---------- الأحداث ----------
enum class EventType {
    CONNECTION_REQUEST,   // طلب اتصال (DDoS)
    PORT_ACCESS,          // محاولة دخول على بورت (Port Scan)
    LOGIN_FAILED,         // فشل تسجيل دخول (Brute Force)
    LOGIN_SUCCESS,
    SUSPICIOUS_PACKET     // ترافيك مشبوه
};

struct NetworkEvent {
    int id = 0;
    EventType type = EventType::CONNECTION_REQUEST;
    std::string sourceIp;
    std::string targetIp;
    int port = 0;
    long long timestamp = 0;   // بالثواني (وقت المحاكاة)
};

// ---------- التنبيهات ----------
enum class AttackType { DDOS, PORT_SCAN, BRUTE_FORCE, SUSPICIOUS_TRAFFIC };
enum class Severity { LOW = 1, MEDIUM = 2, HIGH = 3, CRITICAL = 4 };

struct Alert {
    int id = 0;
    AttackType attackType = AttackType::DDOS;
    std::string sourceIp;
    std::string targetIp;
    Severity severity = Severity::LOW;
    long long detectionTime = 0;
};

// ---------- دوال مساعدة لتحويل الـ enums لنص (للواجهة) ----------
inline std::string toString(DeviceType t) {
    switch (t) {
    case DeviceType::PC: return "PC";
    case DeviceType::SERVER: return "Server";
    case DeviceType::ROUTER: return "Router";
    }
    return "Unknown";
}

inline std::string toString(DeviceStatus s) {
    switch (s) {
    case DeviceStatus::NORMAL: return "Normal";
    case DeviceStatus::UNDER_ATTACK: return "Under Attack";
    case DeviceStatus::COMPROMISED: return "Compromised";
    case DeviceStatus::OFFLINE: return "Offline";
    }
    return "Unknown";
}

inline std::string toString(AttackType a) {
    switch (a) {
    case AttackType::DDOS: return "DDoS";
    case AttackType::PORT_SCAN: return "Port Scanning";
    case AttackType::BRUTE_FORCE: return "Brute Force";
    case AttackType::SUSPICIOUS_TRAFFIC: return "Suspicious Traffic";
    }
    return "Unknown";
}

inline std::string toString(Severity s) {
    switch (s) {
    case Severity::LOW: return "Low";
    case Severity::MEDIUM: return "Medium";
    case Severity::HIGH: return "High";
    case Severity::CRITICAL: return "Critical";
    }
    return "Unknown";
}

inline std::string toString(EventType e) {
    switch (e) {
    case EventType::CONNECTION_REQUEST: return "Connection Request";
    case EventType::PORT_ACCESS: return "Port Access";
    case EventType::LOGIN_FAILED: return "Login Failed";
    case EventType::LOGIN_SUCCESS: return "Login Success";
    case EventType::SUSPICIOUS_PACKET: return "Suspicious Packet";
    }
    return "Unknown";
}

#endif // TYPES_H