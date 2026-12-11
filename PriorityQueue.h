#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <vector>
#include "Types.h"

class AlertQueue {
public:
    void push(const Alert &a) {
        heap.push_back(a);
        siftUp(static_cast<int>(heap.size()) - 1);
    }

    bool pop(Alert &out) {
        if (heap.empty()) return false;
        out = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) siftDown(0);
        return true;
    }

    bool isEmpty() const { return heap.empty(); }
    int size() const { return static_cast<int>(heap.size()); }
    void clear() { heap.clear(); }

private:
    std::vector<Alert> heap;

    // الأعلى خطورة أولاً، ولو متساويين الأقدم أولاً
    bool higher(const Alert &a, const Alert &b) const {
        if (a.severity != b.severity)
            return static_cast<int>(a.severity) > static_cast<int>(b.severity);
        return a.detectionTime < b.detectionTime;
    }

    void siftUp(int i) {
        while (i > 0) {
            int p = (i - 1) / 2;
            if (higher(heap[i], heap[p])) {
                std::swap(heap[i], heap[p]);
                i = p;
            } else break;
        }
    }

    void siftDown(int i) {
        int n = static_cast<int>(heap.size());
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, best = i;
            if (l < n && higher(heap[l], heap[best])) best = l;
            if (r < n && higher(heap[r], heap[best])) best = r;
            if (best == i) break;
            std::swap(heap[i], heap[best]);
            i = best;
        }
    }
};

#endif // PRIORITYQUEUE_H