#ifndef STACK_H
#define STACK_H

#include <vector>
#include <stdexcept>

template <typename T>
class Stack {
private:
    std::vector<T> data;

public:
    void push(const T& item) { data.push_back(item); }

    T pop() {
        if (data.empty()) throw std::runtime_error("Stack kosong");
        T top = data.back();
        data.pop_back();
        return top;
    }

    const T& peek() const {
        if (data.empty()) throw std::runtime_error("Stack kosong");
        return data.back();
    }

    bool isEmpty() const { return data.empty(); }
    int size() const { return static_cast<int>(data.size()); }
    void clear() { data.clear(); }

    // Untuk ditampilkan di GUI (urutan dari paling baru)
    std::vector<T> toVector() const {
        return std::vector<T>(data.rbegin(), data.rend());
    }
};

#endif