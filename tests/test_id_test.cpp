#include "test_id.hpp"
#include <algorithm>
#include <iostream>
#include <string_view>
int main() {
    using namespace offlineqa;
    const auto known = encode(Bytes{0x00, 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd});
    if (known.back() != '\0' || std::string_view(known.data(), 16) != "000123456789abcd") {
        std::cerr << "Encoding failed\n";
        return 1;
    }
    for (int i = 0; i < 1000; ++i) {
        const auto value = generate();
        if (!value || value->back() != '\0' ||
            !std::all_of(value->begin(), value->end() - 1, [](char c) {
                return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
            })) {
            std::cerr << "Invalid generated fixture\n";
            return 1;
        }
    }
    return 0;
}
