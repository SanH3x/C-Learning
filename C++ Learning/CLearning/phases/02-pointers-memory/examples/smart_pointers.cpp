// Smart pointers: posse exclusiva (unique_ptr) e compartilhada (shared_ptr).

#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Sensor {
public:
    explicit Sensor(std::string name) : name_(std::move(name)) {
        std::cout << "Sensor " << name_ << " criado\n";
    }
    ~Sensor() { std::cout << "Sensor " << name_ << " destruído\n"; }

    Sensor(const Sensor&) = delete;
    Sensor& operator=(const Sensor&) = delete;

    void read() const { std::cout << "Lendo dados de " << name_ << "\n"; }

private:
    std::string name_;
};

int main() {
    // unique_ptr: posse exclusiva, liberado automaticamente
    auto temperature = std::make_unique<Sensor>("Temperatura");
    temperature->read();

    // shared_ptr: posse compartilhada, contagem de referências
    auto pressure = std::make_shared<Sensor>("Pressão");
    {
        std::shared_ptr<Sensor> alias = pressure;  // contagem = 2
        alias->read();
        std::cout << "Referências: " << pressure.use_count() << "\n";
    }  // alias sai de escopo, contagem = 1
    std::cout << "Referências: " << pressure.use_count() << "\n";

    return 0;
}  // temperature e pressure são destruídos automaticamente aqui
