#pragma once

#include <vector>

#include "repository/repository.hpp"

namespace repo {

template <typename T>
class InMemoryRepository : public Repository<T> {
public:
    void save(const T& entity) override { items_.push_back(entity); }
    std::vector<T> list() const override { return items_; }
    void clear() override { items_.clear(); }

private:
    std::vector<T> items_;
};

}  // namespace repo
