#ifndef BOOKINGQUEUE_H
#define BOOKINGQUEUE_H

#include "booking.h"

struct QueueNode {
    BookingResult data;
    QueueNode* next;
};

// Antrian pemesanan (FIFO) memakai linked list.
class BookingQueue {
public:
    BookingQueue();
    ~BookingQueue();

    void enqueue(const BookingResult& booking);
    bool dequeue(BookingResult& out);
    bool front(BookingResult& out) const;
    bool isEmpty() const;
    int size() const;
    vector<BookingResult> toVector() const;

private:
    QueueNode* head;
    QueueNode* tail;
    int count;

    BookingQueue(const BookingQueue&);
    BookingQueue& operator=(const BookingQueue&);
};

#endif