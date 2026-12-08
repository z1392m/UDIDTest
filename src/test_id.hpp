#pragma once
#include <array>
#include <cstdint>
#include <optional>
namespace offlineqa {
using Bytes = std::array<std::uint8_t, 8>;
using HexId = std::array<char, 17>;
HexId encode(const Bytes& bytes) noexcept;
std::optional<HexId> generate() noexcept;
}
