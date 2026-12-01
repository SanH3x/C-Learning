// std::tuple: como o pair, mas com quantidade arbitrária de valores.

#include <iostream>
#include <string>
#include <tuple>

int main() {
    const std::tuple<std::string, int, double> record = {"Heitor", 21, 8.7};

    const auto& [name, age, average] = record;  // structured binding (C++17)
    std::cout << name << ", " << age << " anos, média " << average << "\n";
    return 0;
}
