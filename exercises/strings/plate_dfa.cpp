#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

bool accepts(std::string_view input) {
    constexpr std::string_view letters = "ABEKMHOPCTXY";
    std::size_t state = 0;
    for (const auto symbol : input) {
        if (state == 6) {
            return false;
        }
        const auto expects_digit = state >= 2 && state <= 4;
        const auto accepted = expects_digit ? symbol >= '0' && symbol <= '9'
                                            : letters.find(symbol) != std::string_view::npos;
        if (!accepted) {
            return false;
        }
        ++state;
    }
    return state == 6;
}

}

int main() try {
    std::string input;
    if (!std::getline(std::cin, input)) {
        throw std::invalid_argument("Expected a line containing a plate.");
    }
    if (!input.empty() && input.back() == '\r') {
        input.pop_back();
    }
    std::cout << (accepts(input) ? "ACCEPT\n" : "REJECT\n");
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
