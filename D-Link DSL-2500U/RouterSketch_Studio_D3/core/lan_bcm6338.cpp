#include "RouterSketch.h"
#include "os.h"

namespace {
// Linux MIPS o32 UAPI. This freestanding core builds without libc or kernel headers.
constexpr int afInet = 2, sockDgram = 1;
constexpr unsigned siocEthtool = 0x8946, ethtoolGetLink = 0x0000000a;

struct EthtoolValue {
    uint32_t command, data;
};
struct InterfaceRequest {
    char name[16];
    union {
        EthtoolValue *value;
        uint8_t storage[16];
    } payload;
};
static_assert(sizeof(void *) == 4 && sizeof(InterfaceRequest) == 32, "Linux MIPS o32 ifreq");
}

RouterSketch::LinkState RouterSketch::lanLink(unsigned port) {
    if (port != 1) return LinkState::Unknown;
    int fd = os_socket(afInet, sockDgram, 0);
    if (fd < 0) return LinkState::Unknown;

    EthtoolValue link = {ethtoolGetLink, 0};
    InterfaceRequest request = {"eth0", {&link}};
    int result = os_ioctl(fd, siocEthtool, &request);
    os_close(fd);
    if (result < 0) return LinkState::Unknown;
    return link.data ? LinkState::Up : LinkState::Down;
}
