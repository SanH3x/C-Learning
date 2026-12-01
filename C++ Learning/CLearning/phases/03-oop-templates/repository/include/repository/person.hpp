#pragma once

#include <istream>
#include <ostream>
#include <string>
#include <utility>

namespace repo {

// Entidade simples. Formato textual: "<id>,<nome>" (uma pessoa por linha).
class Person {
public:
    Person() = default;
    Person(int id, std::string name) : id_(id), name_(std::move(name)) {}

    int id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }

    friend bool operator==(const Person& a, const Person& b) {
        return a.id_ == b.id_ && a.name_ == b.name_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        return os << p.id_ << ',' << p.name_;
    }

    // Lê "<id>,<nome>"; em caso de formato inválido, marca failbit no stream.
    friend std::istream& operator>>(std::istream& is, Person& p) {
        int id = 0;
        char separator = '\0';
        if (!(is >> id >> separator) || separator != ',') {
            is.setstate(std::ios::failbit);
            return is;
        }
        std::string name;
        std::getline(is, name);
        p = Person(id, std::move(name));
        return is;
    }

private:
    int id_ = 0;
    std::string name_;
};

}  // namespace repo
