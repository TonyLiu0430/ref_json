#include <print>

int main() {
    constexpr auto r = ^^int;
    typename[:r:] x = 42;       // Same as: int x = 42;
    typename[:^^char:] c = '*';  // Same as: char c = '*';
    std::println("{}", x);
}