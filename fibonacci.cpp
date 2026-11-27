#include <iostream>
#include <iterator>
#include <memory>
#include <ranges>
#include <vector>

struct FibonacciView : std::ranges::view_interface<FibonacciView>
{
    using cache_t = std::vector<long long>;

    // Shared cache of Fibonacci numbers: F(0), F(1), F(2), ...
    std::shared_ptr<cache_t> cache_;

    FibonacciView() : cache_(std::make_shared<cache_t>())
    {
        // Initialize cache with F(0) and F(1)
        cache_->push_back(0);
        cache_->push_back(1);
    }

    struct iterator
    {
        using value_type = long long;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;

        std::size_t index = 0;          // which Fibonacci number
        std::shared_ptr<cache_t> cache; // shared cache

        // Ensure cache contains at least F(index)
        void ensure(std::size_t upto) const
        {
            auto &c = *cache;
            while (c.size() <= upto)
            {
                auto sz = c.size();
                long long next = c[sz - 1] + c[sz - 2];
                c.push_back(next);
            }
        }

        value_type operator*() const
        {
            ensure(index);
            return (*cache)[index];
        }

        iterator &operator++()
        {
            ++index;
            ensure(index);
            return *this;
        }

        void operator++(int)
        {
            ++(*this);
        }

        bool operator==(std::default_sentinel_t) const
        {
            // Infinite sequence: never equal sentinel
            return false;
        }
    };

    iterator begin() const
    {
        return iterator{0, cache_};
    }
    std::default_sentinel_t end() const
    {
        return {};
    }
};

int main()
{
    FibonacciView fib;

    // First 92 Fibonacci numbers, F(0)..F(91). F(92) is the largest that fits
    // in a long long, and operator++ computes one value ahead, so 92 is the
    // most this loop can take without signed overflow.
    for (long long x : fib | std::views::take(92))
    {
        std::cout << x << " ";
    }
    std::cout << "\n";

    // Later, we take more — the cache already holds previous values
    for (long long x : fib | std::views::take(20))
    {
        std::cout << x << " ";
    }
    std::cout << "\n";
}
