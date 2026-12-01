// Demonstração: cópia vs. movimento no Buffer (Regra dos Cinco).
// Compare os resultados: cópia aloca bloco novo, movimento reaproveita o existente.

#include <iostream>
#include <utility>

#include "buffer/buffer.hpp"

namespace {

memory::Buffer make_buffer() {
    memory::Buffer temp(10);
    temp.set(0, 42);
    return temp;  // RVO/NRVO ou construtor de movimento
}

}  // namespace

int main() {
    memory::Buffer a(5);
    a.set(0, 10);
    a.set(1, 20);

    memory::Buffer b = a;  // construtor de cópia
    std::cout << std::boolalpha << "cópia     -> mesmo bloco de memória? " << (a.data() == b.data())
              << "\n";

    memory::Buffer c = make_buffer();  // movimento (ou RVO)

    memory::Buffer d;
    d = c;  // atribuição por cópia
    std::cout << "atribuição -> mesmo bloco de memória? " << (c.data() == d.data()) << "\n";

    const int* original = c.data();
    memory::Buffer e;
    e = std::move(c);  // atribuição por movimento
    std::cout << "movimento  -> bloco reaproveitado? " << (e.data() == original)
              << ", origem esvaziada? " << (c.size() == 0) << "\n";

    std::cout << "b[0] = " << b.get(0).value_or(-1) << "\n"
              << "e[0] = " << e.get(0).value_or(-1) << "\n";
    return 0;
}
