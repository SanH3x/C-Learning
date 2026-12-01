// std::priority_queue: fila de prioridade; o maior valor sai primeiro.

#include <iostream>
#include <queue>

int main() {
    std::priority_queue<int> queue;
    queue.push(10);
    queue.push(30);
    queue.push(20);

    while (!queue.empty()) {
        std::cout << queue.top() << " ";  // sempre o maior primeiro
        queue.pop();
    }
    std::cout << "\n";  // saída: 30 20 10
    return 0;
}
