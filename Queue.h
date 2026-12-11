#ifndef QUEUE_H
#define QUEUE_H

#include "Types.h"

class EventQueue {
public:
    ~EventQueue() { clear(); }

    void enqueue(const NetworkEvent &e) {
        Node *n = new Node{e, nullptr};
        if (!tail) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }

    bool dequeue(NetworkEvent &out) {
        if (!head) return false;
        Node *tmp = head;
        out = head->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete tmp;
        count--;
        return true;
    }

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    void clear() {
        NetworkEvent tmp;
        while (dequeue(tmp)) {}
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

#endif // QUEUE_H