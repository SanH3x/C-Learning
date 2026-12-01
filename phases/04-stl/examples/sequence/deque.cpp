// std::deque: fila dupla; inserções/remoções eficientes nas duas extremidades.

#include <deque>
#include <iostream>

int main() {
    std::deque<int> queue;
    queue.push_back(2);
    queue.push_back(3);
    queue.push_front(1);  // O(1), diferente do vector

    for (int v : queue) {
        std::cout << v << " ";
    }
    std::cout << "\n";  // saída: 1 2 3
    return 0;
}
