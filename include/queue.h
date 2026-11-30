#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

// Each stack entry stores its value and the minimum of its stack.
template <typename T>
class Queue {
private:
    using Entry = std::pair<T, T>;
    std::vector<Entry> incoming_;
    std::vector<Entry> outgoing_;
    std::size_t capacity_;

    static void pushWithMinimum(std::vector<Entry>& stack, const T& value) {
        T minimum = value;
        if (!stack.empty() && stack.back().second < minimum) {
            minimum = stack.back().second;
        }
        stack.emplace_back(value, minimum);
    }

    void moveIncomingToOutgoing() {
        while (!incoming_.empty()) {
            T value = incoming_.back().first;
            incoming_.pop_back();
            pushWithMinimum(outgoing_, value);
        }
    }

    std::size_t sizeWithoutCheck() const noexcept {
        return incoming_.size() + outgoing_.size();
    }

    const T& at(std::size_t index) const {
        if (index < outgoing_.size()) {
            return outgoing_[outgoing_.size() - 1 - index].first;
        }
        return incoming_[index - outgoing_.size()].first;
    }

public:
    explicit Queue(std::size_t capacity) : capacity_(capacity) {}
    bool isEmpty() const noexcept { return sizeWithoutCheck() == 0; }
    bool isFull() const noexcept { return sizeWithoutCheck() == capacity_; }
    std::size_t size() const noexcept { return sizeWithoutCheck(); }

    void push(const T& value) {
        if (isFull()) throw std::overflow_error("Queue is full");
        pushWithMinimum(incoming_, value);
    }

    void pop() {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        if (outgoing_.empty()) moveIncomingToOutgoing();
        outgoing_.pop_back();
    }

    const T& min() const {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        if (incoming_.empty()) return outgoing_.back().second;
        if (outgoing_.empty() || incoming_.back().second < outgoing_.back().second) {
            return incoming_.back().second;
        }
        return outgoing_.back().second;
    }

    T& first() {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        return outgoing_.empty() ? incoming_.front().first : outgoing_.back().first;
    }
    const T& first() const {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        return outgoing_.empty() ? incoming_.front().first : outgoing_.back().first;
    }
    T& last() {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        return incoming_.empty() ? outgoing_.front().first : incoming_.back().first;
    }
    const T& last() const {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        return incoming_.empty() ? outgoing_.front().first : incoming_.back().first;
    }

    void swap(Queue& other) noexcept {
        incoming_.swap(other.incoming_);
        outgoing_.swap(other.outgoing_);
        std::swap(capacity_, other.capacity_);
    }

    bool operator==(const Queue& other) const {
        if (size() != other.size()) return false;
        for (std::size_t i = 0; i < size(); ++i) {
            if (at(i) != other.at(i)) return false;
        }
        return true;
    }
    bool operator!=(const Queue& other) const { return !(*this == other); }
    bool operator<(const Queue& other) const {
        const std::size_t commonSize = size() < other.size() ? size() : other.size();
        for (std::size_t i = 0; i < commonSize; ++i) {
            if (at(i) < other.at(i)) return true;
            if (other.at(i) < at(i)) return false;
        }
        return size() < other.size();
    }
    bool operator>(const Queue& other) const { return other < *this; }
};

#endif
