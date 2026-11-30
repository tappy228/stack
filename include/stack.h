#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class Stack {
private:
    std::vector<T> data_;

public:
    void push(const T& value) { data_.push_back(value); }
    void pop() {
        if (empty()) throw std::out_of_range("Stack is empty");
        data_.pop_back();
    }
    T& top() {
        if (empty()) throw std::out_of_range("Stack is empty");
        return data_.back();
    }
    const T& top() const {
        if (empty()) throw std::out_of_range("Stack is empty");
        return data_.back();
    }
    bool empty() const noexcept { return data_.empty(); }
    std::size_t size() const noexcept { return data_.size(); }
    void swap(Stack& other) noexcept { data_.swap(other.data_); }
    bool operator==(const Stack& other) const { return data_ == other.data_; }
    bool operator!=(const Stack& other) const { return !(*this == other); }
    bool operator<(const Stack& other) const { return data_ < other.data_; }
    bool operator>(const Stack& other) const { return other < *this; }
};

#endif
