// Function: je_game_00505920
// Address:  0x00505920 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:59:51.942Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505920
/*
 * Notes:
 * Dispatches an incoming BioWare game-logic or engine protocol message based on its 16-bit opcode at msg+0x08 across a 56-slot (0x01..0x37) C++ member-function pointer table stored at this+0x04, preserving `this` in ECX for the target handler. Unregistered (null) opcodes or opcodes outside 1..55 safely default to returning 1 (no-op success). Modders adding custom message opcodes >= 0x38 must expand both the table allocation backing m_pHandlers (+0x04) and the upper bound guard (0x38).
 */

#include "je_common.h"

struct BioNetMessage {
    uint32_t header0;
    uint32_t header1;
    uint16_t opcode;
};

struct BioMessageDispatcher {
    typedef int (BioMessageDispatcher::*MessageHandlerFn)(void* context, BioNetMessage* msg, void* outResult);

    uint32_t flags;
    MessageHandlerFn* handlers;

    int sub_00505920(void* context, BioNetMessage* msg, void* outResult);
};

int BioMessageDispatcher::sub_00505920(void* context, BioNetMessage* msg, void* outResult) {
    int opcode = msg->opcode;
    if (opcode > 0 && opcode < 0x38) {
        MessageHandlerFn fn = handlers[opcode];
        if (fn) {
            return (this->*fn)(context, msg, outResult);
        }
    }
    return 1;
}
