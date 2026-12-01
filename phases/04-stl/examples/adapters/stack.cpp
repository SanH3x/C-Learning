// std::stack: pilha (LIFO).

#include <iostream>
#include <stack>

int main() {
    std::stack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.push(3);

    while (!stack.empty()) {
        std::cout << stack.top() << " ";  // acessa o topo
        stack.pop();                      // remove o topo
    }
    std::cout << "\n";  // saída: 3 2 1
    return 0;
}
