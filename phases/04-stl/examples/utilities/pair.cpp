// std::pair: agrupa dois valores de tipos distintos.

#include <iostream>
#include <string>
#include <utility>

int main() {
    const std::pair<std::string, int> student = {"Heitor", 2024};
    std::cout << student.first << " - " << student.second << "\n";
    return 0;
}
