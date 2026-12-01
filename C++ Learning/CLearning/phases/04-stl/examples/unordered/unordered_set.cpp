// std::unordered_set: valores únicos sem ordem; busca média O(1) (tabela hash).

#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    std::unordered_set<std::string> registered_emails;
    registered_emails.insert("heitor@email.com");
    registered_emails.insert("outro@email.com");

    if (registered_emails.count("heitor@email.com") > 0) {
        std::cout << "Email já cadastrado\n";
    }
    return 0;
}
