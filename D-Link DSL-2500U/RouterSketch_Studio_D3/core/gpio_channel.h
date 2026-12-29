#pragma once
#include <stdint.h>

namespace RouterSketchIO {
struct Request { uint8_t op, argument; };
static_assert(sizeof(Request) == 2, "Supervisor GPIO request layout");
constexpr unsigned maxRequests = 29;  // Eight data clocks (up to 3 requests each) plus ACK.
// Each request must have a one-byte reply. A batch fits in one atomic pipe write.
bool transfer(const Request *requests, unsigned count, uint8_t *responses);
}
