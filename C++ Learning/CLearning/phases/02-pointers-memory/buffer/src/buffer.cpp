#include "buffer/buffer.hpp"

#include <algorithm>
#include <utility>

namespace memory {

Buffer::Buffer(std::size_t size) : size_(size), data_(size > 0 ? new int[size]() : nullptr) {}

Buffer::~Buffer() { delete[] data_; }

Buffer::Buffer(const Buffer& other)
    : size_(other.size_), data_(other.size_ > 0 ? new int[other.size_] : nullptr) {
    std::copy(other.data_, other.data_ + size_, data_);
}

// Copy-and-swap: se a alocação falhar, *this permanece intacto (garantia forte).
Buffer& Buffer::operator=(const Buffer& other) {
    if (this != &other) {
        Buffer copy(other);
        swap(*this, copy);
    }
    return *this;
}

// O movimento "rouba" o ponteiro: nenhuma alocação nem cópia de elementos.
Buffer::Buffer(Buffer&& other) noexcept : size_(other.size_), data_(other.data_) {
    other.size_ = 0;
    other.data_ = nullptr;
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        size_ = other.size_;
        data_ = other.data_;
        other.size_ = 0;
        other.data_ = nullptr;
    }
    return *this;
}

bool Buffer::set(std::size_t index, int value) noexcept {
    if (index >= size_) {
        return false;
    }
    data_[index] = value;
    return true;
}

std::optional<int> Buffer::get(std::size_t index) const noexcept {
    if (index >= size_) {
        return std::nullopt;
    }
    return data_[index];
}

void swap(Buffer& a, Buffer& b) noexcept {
    std::swap(a.size_, b.size_);
    std::swap(a.data_, b.data_);
}

}  // namespace memory
