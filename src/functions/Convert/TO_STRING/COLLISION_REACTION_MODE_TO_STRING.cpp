// SRCI Robot Library - C++ client: COLLISION_REACTION_MODE_TO_STRING (ST source: Functions/Convert/TO_STRING/COLLISION_REACTION_MODE_TO_STRING.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/TO_STRING/COLLISION_REACTION_MODE_TO_STRING.hpp"
#include "srci/functions/String/StrReplace.hpp"

namespace srci {

STRING<80> COLLISION_REACTION_MODE_TO_STRING(CollisionReactionMode Value) {
    STRING<80> COLLISION_REACTION_MODE_TO_STRING = STRING<80>();
    switch (Value) {
        case CollisionReactionMode::REVERSED_MOVEMENT: {
            COLLISION_REACTION_MODE_TO_STRING = StrReplace("REVERSED_MOVEMENT ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        case CollisionReactionMode::STANDING_STILL: {
            COLLISION_REACTION_MODE_TO_STRING = StrReplace("STANDING_STILL ({0})", "{0}", INT_TO_STRING(to_int(Value)));
            break;
        }
        default: {
            COLLISION_REACTION_MODE_TO_STRING = CONCAT("COLLISION_REACTION_MODE_TO_STRING Function: Error -> no parsing for value ", INT_TO_STRING(to_int(Value)));
            break;
        }
    }
    return COLLISION_REACTION_MODE_TO_STRING;
}

}  // namespace srci
