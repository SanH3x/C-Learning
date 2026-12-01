// std::queue: fila (FIFO).

#include <iostream>
#include <queue>
#include <string>

int main() {
    std::queue<std::string> line;
    line.push("Ana");
    line.push("Bruno");

    while (!line.empty()) {
        std::cout << "Atendendo: " << line.front() << "\n";
        line.pop();
    }
    return 0;  // saída: Ana, depois Bruno
}
