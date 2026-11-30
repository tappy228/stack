#include <iostream>

#include "include/queue.h"
#include "include/stack.h"

int main() {
    Stack<int> stack;
    stack.push(3);
    stack.push(1);

    Queue<int> queue(5);
    queue.push(4);
    queue.push(2);
    queue.push(5);

    std::cout << "Top of stack: " << stack.top() << '\n';
    std::cout << "Queue minimum: " << queue.min() << '\n';
    queue.pop();
    std::cout << "Queue minimum after pop: " << queue.min() << '\n';
}
