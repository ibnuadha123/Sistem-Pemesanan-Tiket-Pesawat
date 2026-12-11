#ifndef TICKETHEAP_H
#define TICKETHEAP_H

#include "ticket.h"

// Min-heap tiket berdasarkan harga: tiket termurah selalu di puncak.
class TicketHeap {
public:
    void push(const Ticket& ticket);
    bool pop(Ticket& out);
    bool top(Ticket& out) const;
    bool isEmpty() const;
    int size() const;
    void buildFrom(const vector<Ticket>& list);
    vector<Ticket> toSortedVector() const;

private:
    vector<Ticket> data;

    void siftUp(int index);
    void siftDown(int index);
};

#endif