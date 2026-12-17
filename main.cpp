#include "includes/forwardlist.h"

#include <chrono>
#include <iostream>

int main() {
    const size_t n = 1'000'000;
    ForwardList<int> fl;

    
    for (size_t i = 0; i < n; ++i) {
        fl.push_front(static_cast<int>(i % 5));
    }

    auto start = std::chrono::steady_clock::now();
    fl.sort();
    auto end = std::chrono::steady_clock::now();

    double s = std::chrono::duration<double>(end - start).count();
    std::cout << "Time: " << s << " s\n";

    return 0;
}