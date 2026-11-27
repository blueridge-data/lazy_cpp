#include <chrono>
#include <cmath>
#include <iostream>
#include <numeric> // for std::accumulate
#include <ranges>

using Clock = std::chrono::high_resolution_clock;

int main()
{
    constexpr std::size_t N = 50'000'000;

    // ------------------------------------------------------------
    // Classic loop
    // ------------------------------------------------------------
    auto start_loop = Clock::now();

    double sum_loop = 0.0;
    for (std::size_t i = 0; i < N; ++i)
    {
        sum_loop += std::sqrt(static_cast<double>(i));
    }

    auto end_loop = Clock::now();
    auto time_loop = std::chrono::duration<double>(end_loop - start_loop).count();

    // ------------------------------------------------------------
    // Ranges / Views version
    // ------------------------------------------------------------

    // Infinite-style counting range [0, N)
    std::ranges::iota_view<std::size_t, std::size_t> nums(0, N);

    // Lazily transform each i -> sqrt(i)
    auto sqrt_view = std::ranges::transform_view(nums, [](std::size_t i) { return std::sqrt(static_cast<double>(i)); });

    auto start_range = Clock::now();

    double sum_range = std::accumulate(std::ranges::begin(sqrt_view), std::ranges::end(sqrt_view), 0.0);

    auto end_range = Clock::now();
    auto time_range = std::chrono::duration<double>(end_range - start_range).count();

    // ------------------------------------------------------------
    // Results
    // ------------------------------------------------------------
    std::cout << "Loop sum:   " << sum_loop << "\n";
    std::cout << "Loop time:  " << time_loop << " s\n\n";

    std::cout << "Range sum:  " << sum_range << "\n";
    std::cout << "Range time: " << time_range << " s\n";

    auto even_num = [](int x) { return x % 2 == 0; };
    auto square = [](int x) { return x * x; };

    auto r = std::views::iota(0, 100)        //
             | std::views::filter(even_num)  //
             | std::views::transform(square) //
             | std::views::take(5);

    for (auto i : r)
    {
        std::cout << i << ' ';
    }
    std::cout << std::endl;

    for (int i = 0; i < 10; i = i + 2)
    {
        std::cout << square(i) << ' ';
    }
    std::cout << std::endl;
}
