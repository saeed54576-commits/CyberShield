#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <vector>
#include "Types.h"

class EventLog {
public:
    ~EventLog() { clear(); }

    void append(const NetworkEvent &e) {
        Node *n = new Node{e, nullptr};
        if (!tail) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }

    int size() const { return count; }

    // بترجع كل الأحداث كـ vector (للعرض في الواجهة)
    std::vector<NetworkEvent> toVector() const {
        std::vector<NetworkEvent> v;
        for (Node *c = head; c; c = c->next) v.push_back(c->data);
        return v;
    }

    // الأحداث اللي جاية من IP معين
    std::vector<NetworkEvent> findBySource(const std::string &ip) const {
        std::vector<NetworkEvent> v;
        for (Node *c = head; c; c = c->next)
            if (c->data.sourceIp == ip) v.push_back(c->data);
        return v;
    }

    void clear() {
        while (head) {
            Node *tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
        count = 0;
    }

private:
    struct Node {
        NetworkEvent data;
        Node *next;
    };
    Node *head = nullptr;
    Node *tail = nullptr;
    int count = 0;
};

#endif // LINKEDLIST_H