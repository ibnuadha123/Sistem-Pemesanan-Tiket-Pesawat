#include "ticketheap.h"

void TicketHeap::siftUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (data[index].price >= data[parent].price) {
            break;
        }
        Ticket temp = data[index];
        data[index] = data[parent];
        data[parent] = temp;
        index = parent;
    }
}

void TicketHeap::siftDown(int index) {
    int n = static_cast<int>(data.size());
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < n && data[left].price < data[smallest].price) {
            smallest = left;
        }
        if (right < n && data[right].price < data[smallest].price) {
            smallest = right;
        }
        if (smallest == index) {
            break;
        }

        Ticket temp = data[index];
        data[index] = data[smallest];
        data[smallest] = temp;
        index = smallest;
    }
}

void TicketHeap::push(const Ticket& ticket) {
    data.push_back(ticket);
    siftUp(static_cast<int>(data.size()) - 1);
}

bool TicketHeap::pop(Ticket& out) {
    if (data.empty()) {
        return false;
    }

    out = data[0];
    data[0] = data[data.size() - 1];
    data.pop_back();
    if (!data.empty()) {
        siftDown(0);
    }
    return true;
}

bool TicketHeap::top(Ticket& out) const {
    if (data.empty()) {
        return false;
    }
    out = data[0];
    return true;
}

bool TicketHeap::isEmpty() const {
    return data.empty();
}

int TicketHeap::size() const {
    return static_cast<int>(data.size());
}

void TicketHeap::buildFrom(const vector<Ticket>& list) {
    data.clear();
    for (size_t i = 0; i < list.size(); i++) {
        push(list[i]);
    }
}

vector<Ticket> TicketHeap::toSortedVector() const {
    TicketHeap copy = *this;
    vector<Ticket> result;
    Ticket t;
    while (copy.pop(t)) {
        result.push_back(t);
    }
    return result;
}