// SRCI Robot Library - C++ client: the clock of the timers
// SPDX-License-Identifier: MIT
#include "srci/iec/standard.hpp"

namespace srci {

namespace {
Clock system_clock;
Clock* active_clock = &system_clock;
}  // namespace

Clock* current_clock() { return active_clock; }
void set_clock(Clock& clock) { active_clock = &clock; }

}  // namespace srci
