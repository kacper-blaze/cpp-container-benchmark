#ifndef CONTAINER_WRAPPER_H
#define CONTAINER_WRAPPER_H

#include <vector>
#include <list>
#include <deque>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <iterator>
#include <cstddef>
#include <cstdint>

class IContainerWrapper
{
public:
    using value_type = std::int64_t;

    virtual ~IContainerWrapper() = 0;

    virtual void push_back(const value_type& element) = 0;
    virtual void push_front(const value_type& element) = 0;

    /// @brief metoda mająca za zadanie wstawienie elementu we wskazanej pozycji.
    virtual void insert(const value_type& element, std::size_t position) = 0;

    virtual std::size_t size() const = 0;

    virtual value_type& at(std::size_t position) = 0;

    /// @brief metoda mająca za zadanie posortowanie wszystkich elementów
    virtual void sort() = 0;

    virtual void erase(std::size_t position) = 0;

    /// @brief metoda mająca za zadanie zwrócenie sumy wszystkich elementów
    virtual value_type count() const = 0;

    /// @brief metoda mająca za zadanie pozycji znalezionego elementu lub maksymalnej wartości typu `size_t`
    virtual std::size_t find(const value_type& needle) const = 0;

    /// @brief metody mające za zadanie usunąć element z początku/końca i go zwrócić.
    virtual value_type pop_front() = 0;
    virtual value_type pop_back() = 0;
};

/// @brief Klasa ktora nic nie robi - aby sie kompilowalo
class LazyContainerWrapper: IContainerWrapper
{
public:
    LazyContainerWrapper() = default;
    LazyContainerWrapper(const value_type /*elements*/[], std::size_t /*N*/) {}

    void push_back(const value_type& /*element*/) override {}
    void push_front(const value_type& /*element*/) override {}

    void insert(const value_type& /*element*/, std::size_t /*position*/) override {}

    std::size_t size() const override { return {}; }

    value_type& at(std::size_t /*position*/) override
    {
        static value_type zero{};
        return zero;
    }

    void sort() override {}

    void erase(std::size_t /*position*/) override {}

    value_type count() const override { return {}; }
    std::size_t find(const value_type& /*needle*/) const override { return {}; }

    value_type pop_front() override { return {}; }
    value_type pop_back() override { return {}; }
};

/// @brief Wrapper do std::vector
class VectorWrapper: IContainerWrapper
{
public:
    using value_type = IContainerWrapper::value_type;

    VectorWrapper() = default;
    VectorWrapper(const value_type* data, std::size_t length)
    {
        impl_.assign(data, data + length);
    }

    void push_back(const value_type& value) override {impl_.push_back(value);}
    void push_front(const value_type& value) override
    {
        impl_.emplace(impl_.begin(), value);
    }
    void insert(const value_type& value, std::size_t index) override
    {
        if (index > impl_.size()) {
            throw std::out_of_range("insert: index out of bounds");
        }
        impl_.insert(impl_.begin() + index, value);
    }
    std::size_t size() const override { return {impl_.size()}; }
    value_type& at(std::size_t index) override { return impl_.at(index); }
    void sort() override { std::sort(impl_.begin(), impl_.end()); }
    void erase(std::size_t index) override { impl_.erase(impl_.begin() + index); }
    value_type count() const override
    {
        if (impl_.empty()) { return {}; }
        value_type sum = 0;
        for (std::size_t i = 0; i < impl_.size(); i++) {
            sum += impl_.at(i);
        }
        return sum;
    }
    std::size_t find(const value_type& value) const override
    {
        if (impl_.empty()) { return std::numeric_limits<std::size_t>::max(); }
        for (std::size_t i = 0; i < impl_.size(); i++) { if (impl_.at(i) == value) { return i; } }
        return std::numeric_limits<std::size_t>::max();
    }
    value_type pop_front() override
    {
        if (impl_.empty()) { throw std::out_of_range("pop_front from empty vector");}
        value_type val = impl_.front();
        impl_.erase(impl_.begin());
        return val;
    }
    value_type pop_back() override
    {
        if (impl_.empty()) { throw std::out_of_range("pop_back from empty vector"); }
        value_type val = impl_.back();
        impl_.pop_back();
        return val;
    }

protected:
    std::vector<value_type> impl_;
};

/// @brief Wrapper do std::vector, ktory dokonuje pre-allokacji w konstruktorze
class VectorPreallocatedWrapper: public VectorWrapper
{
    constexpr static std::size_t preallocationSize = 1'000'000;

public:
    VectorPreallocatedWrapper() { impl_.reserve(preallocationSize); }
    
    VectorPreallocatedWrapper(const value_type* data, std::size_t length) : VectorWrapper(data, length)
    {
        impl_.reserve(preallocationSize);
    }
};

/// @brief Wrapper do std::list
class ListWrapper: IContainerWrapper
{
public:
    using value_type = IContainerWrapper::value_type;
    
    ListWrapper() = default;
    ListWrapper(const value_type* data, std::size_t length)
    {
        impl_.assign(data, data + length);
    }
    
    void push_back(const value_type& value) override { impl_.push_back(value); }
    void push_front(const value_type& value) override { impl_.push_front(value); }
    
    void insert(const value_type& value, std::size_t position) override
    {
        if (position > impl_.size()) {
            throw std::out_of_range("insert: position out of bounds");
        }
        auto it = impl_.begin();
        std::advance(it, position);
        impl_.insert(it, value);
    }
    
    std::size_t size() const override { return impl_.size(); }
    
    value_type& at(std::size_t position) override
    {
        if (position >= impl_.size()) {
            throw std::out_of_range("at: position out of bounds");
        }
        auto it = impl_.begin();
        std::advance(it, position);
        return *it;
    }
    
    void sort() override { impl_.sort(); }
    
    void erase(std::size_t position) override
    {
        if (position >= impl_.size()) {
            throw std::out_of_range("erase: position out of bounds");
        }
        auto it = impl_.begin();
        std::advance(it, position);
        impl_.erase(it);
    }
    
    value_type count() const override
    {
        if (impl_.empty()) { return {}; }
        value_type sum = 0;
        for (const auto& elem : impl_) {
            sum += elem;
        }
        return sum;
    }
    
    std::size_t find(const value_type& value) const override
    {
        std::size_t pos = 0;
        for (const auto& elem : impl_) {
            if (elem == value) {
                return pos;
            }
            pos++;
        }
        return std::numeric_limits<std::size_t>::max();
    }
    
    value_type pop_front() override
    {
        if (impl_.empty()) {
            throw std::out_of_range("pop_front from empty list");
        }
        value_type val = impl_.front();
        impl_.pop_front();
        return val;
    }
    
    value_type pop_back() override
    {
        if (impl_.empty()) {
            throw std::out_of_range("pop_back from empty list");
        }
        value_type val = impl_.back();
        impl_.pop_back();
        return val;
    }

private:
    std::list<value_type> impl_;
};

/// @brief Wrapper do std::deque
class DequeWrapper: IContainerWrapper
{
public:
    using value_type = IContainerWrapper::value_type;
    
    DequeWrapper() = default;
    DequeWrapper(const value_type* data, std::size_t length)
    {
        impl_.assign(data, data + length);
    }
    
    void push_back(const value_type& value) override { impl_.push_back(value); }
    void push_front(const value_type& value) override { impl_.push_front(value); }
    
    void insert(const value_type& value, std::size_t position) override
    {
        if (position > impl_.size()) {
            throw std::out_of_range("insert: position out of bounds");
        }
        impl_.insert(impl_.begin() + position, value);
    }
    
    std::size_t size() const override { return impl_.size(); }
    
    value_type& at(std::size_t position) override { return impl_.at(position); }
    
    void sort() override { std::sort(impl_.begin(), impl_.end()); }
    
    void erase(std::size_t position) override
    {
        if (position >= impl_.size()) {
            throw std::out_of_range("erase: position out of bounds");
        }
        impl_.erase(impl_.begin() + position);
    }
    
    value_type count() const override
    {
        if (impl_.empty()) { return {}; }
        value_type sum = 0;
        for (std::size_t i = 0; i < impl_.size(); i++) {
            sum += impl_[i];
        }
        return sum;
    }
    
    std::size_t find(const value_type& value) const override
    {
        if (impl_.empty()) { return std::numeric_limits<std::size_t>::max(); }
        for (std::size_t i = 0; i < impl_.size(); i++) {
            if (impl_[i] == value) {
                return i;
            }
        }
        return std::numeric_limits<std::size_t>::max();
    }
    
    value_type pop_front() override
    {
        if (impl_.empty()) {
            throw std::out_of_range("pop_front from empty deque");
        }
        value_type val = impl_.front();
        impl_.pop_front();
        return val;
    }
    
    value_type pop_back() override
    {
        if (impl_.empty()) {
            throw std::out_of_range("pop_back from empty deque");
        }
        value_type val = impl_.back();
        impl_.pop_back();
        return val;
    }

private:
    std::deque<value_type> impl_;
};

/// @brief Alias typu, ktory bedzie podlegac testom (odkomentuj wybrany)
// using ContainerWrapper = LazyContainerWrapper;
 // using ContainerWrapper = VectorWrapper;
// using ContainerWrapper = VectorPreallocatedWrapper;
// using ContainerWrapper = ListWrapper;
// using ContainerWrapper = DequeWrapper;

#endif // CONTAINER_WRAPPER_H
