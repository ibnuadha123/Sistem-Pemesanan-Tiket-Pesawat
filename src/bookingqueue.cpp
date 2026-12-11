#include "bookingqueue.h"

BookingQueue::BookingQueue() : head(nullptr), tail(nullptr), count(0) {}

BookingQueue::~BookingQueue() {
    BookingResult temp;
    while (dequeue(temp)) {
    }
}

void BookingQueue::enqueue(const BookingResult& booking) {
    QueueNode* node = new QueueNode;
    node->data = booking;
    node->next = nullptr;

    if (tail == nullptr) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    count++;
}

bool BookingQueue::dequeue(BookingResult& out) {
    if (head == nullptr) {
        return false;
    }

    QueueNode* node = head;
    out = node->data;
    head = head->next;
    if (head == nullptr) {
        tail = nullptr;
    }
    delete node;
    count--;
    return true;
}

bool BookingQueue::front(BookingResult& out) const {
    if (head == nullptr) {
        return false;
    }
    out = head->data;
    return true;
}

bool BookingQueue::isEmpty() const {
    return head == nullptr;
}

int BookingQueue::size() const {
    return count;
}

vector<BookingResult> BookingQueue::toVector() const {
    vector<BookingResult> items;
    for (QueueNode* cur = head; cur != nullptr; cur = cur->next) {
        items.push_back(cur->data);
    }
    return items;
}