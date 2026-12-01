#pragma once

#include <cstddef>
#include <optional>

namespace memory {

// Array dinâmico de int com gerenciamento manual de memória.
// Implementa a Regra dos Cinco: destrutor, cópia (construtor e atribuição)
// e movimento (construtor e atribuição).
class Buffer {
public:
    Buffer() noexcept = default;
    explicit Buffer(std::size_t size);  // elementos inicializados com zero
    ~Buffer();

    Buffer(const Buffer& other);
    Buffer& operator=(const Buffer& other);

    Buffer(Buffer&& other) noexcept;
    Buffer& operator=(Buffer&& other) noexcept;

    // Retorna false se o índice estiver fora do intervalo.
    bool set(std::size_t index, int value) noexcept;

    // Retorna std::nullopt se o índice estiver fora do intervalo.
    std::optional<int> get(std::size_t index) const noexcept;

    std::size_t size() const noexcept { return size_; }
    const int* data() const noexcept { return data_; }

    friend void swap(Buffer& a, Buffer& b) noexcept;

private:
    std::size_t size_ = 0;
    int* data_ = nullptr;
};

}  // namespace memory
