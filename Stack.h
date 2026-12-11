#ifndef STACK_H
#define STACK_H

#include <vector>
#include <string>

struct Action {
    std::string description;   // مثال: "Attack started: DDoS"
    std::string ip;            // الجهاز المتأثر (لو فيه)
    int oldStatus = 0;         // الحالة قبل التغيير (للتراجع)
};

class ActionStack {
public:
    void push(const Action &a) { data.push_back(a); }

    bool pop(Action &out) {
        if (data.empty()) return false;
        out = data.back();
        data.pop_back();
        return true;
    }

    bool isEmpty() const { return data.empty(); }
    int size() const { return static_cast<int>(data.size()); }
    void clear() { data.clear(); }

    const std::vector<Action>& all() const { return data; }

private:
    std::vector<Action> data;
};

#endif // STACK_H