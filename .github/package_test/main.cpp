// Program of a user with the installed library: classes, exceptions and the clock across the library border.
#include <cstdio>
#include <cstring>
#include <memory>

#include "srci/api.hpp"
#include "srci/fb.hpp"
#include "srci/iec/standard.hpp"

using namespace srci;

namespace {
class CountingClock : public Clock {
public:
    int calls = 0;
    std::uint64_t milliseconds() override {
        ++calls;
        return Clock::milliseconds();
    }
};
}  // namespace

int main() {
    std::printf("srci_client %s\n", CLIENT_VERSION);
    CountingClock clock;
    set_clock(clock);
    LoopbackTransport silent([](const std::uint8_t*, std::uint8_t* in) { std::memset(in, 0, 256); }, 256, 256);
    bool timeout = false;
    {
        SrciClient client(silent);
        auto& move = client.create<MC_MoveAxesAbsoluteFB>();
        move.ParCmd.JointPosition.J1 = 10.0F;
        client.add(move);
        try {
            client.wait_initialized(0.3);
        } catch (const WaitTimeoutError& e) {
            timeout = true;
            std::printf("%s\n", e.what());
        }
    }
    std::printf("timeout caught: %d, clock calls: %d\n", timeout, clock.calls);
    return timeout && clock.calls > 0 ? 0 : 1;
}
