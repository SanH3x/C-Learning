#pragma once

#include <vector>

namespace repo {

// Interface do padrão Repository: esconde de onde os dados vêm (memória, arquivo, banco).
template <typename T>
class Repository {
public:
    virtual ~Repository() = default;

    virtual void save(const T& entity) = 0;
    virtual std::vector<T> list() const = 0;
    virtual void clear() = 0;
};

}  // namespace repo
