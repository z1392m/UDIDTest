#include "test_id.hpp"
#include <cerrno>
#include <cstddef>
#include <fcntl.h>
#include <unistd.h>

namespace offlineqa {
namespace {
class FileDescriptor {
public:
    explicit FileDescriptor(int fd) noexcept : fd_(fd) {}
    ~FileDescriptor() { if (fd_ >= 0) ::close(fd_); }
    FileDescriptor(const FileDescriptor&) = delete;
    FileDescriptor& operator=(const FileDescriptor&) = delete;
    int get() const noexcept { return fd_; }
private:
    int fd_;
};
}
HexId encode(const Bytes& bytes) noexcept {
    constexpr char alphabet[] = "0123456789abcdef";
    HexId result{};
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        result[i * 2] = alphabet[bytes[i] >> 4];
        result[i * 2 + 1] = alphabet[bytes[i] & 15];
    }
    return result;
}
std::optional<HexId> generate() noexcept {
    FileDescriptor fd(::open("/dev/urandom", O_RDONLY | O_CLOEXEC));
    if (fd.get() < 0) return std::nullopt;
    Bytes bytes{};
    std::size_t received = 0;
    unsigned attempts = 0;
    while (received < bytes.size() && attempts++ < 32) {
        const auto n = ::read(fd.get(), bytes.data() + received, bytes.size() - received);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return std::nullopt;
        received += static_cast<std::size_t>(n);
    }
    if (received != bytes.size()) return std::nullopt;
    return encode(bytes);
}
}
