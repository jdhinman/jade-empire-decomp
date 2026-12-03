// Function: je_ai_004259b0
// Address:  0x004259b0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:57:49.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004259b0
/*
 * Notes:
 * sixth and final thunk of the 0x004259xx WalkMesh forwarder family, closing the sextet at 0x004259b0. Loads the +0x310 sub-controller pointer and tail-jumps to its terminal entry (status/poll routine in the reconstructed facade). Byte-identical template to je_ai_00425930: mov ecx,DWORD PTR [ecx+0x310]; jmp rel32 — twin re-verification yields 100 in one attempt. The facade class holds no state relevant to these wrappers beyond the +0x310 pointer, so all six are pure delegations with no argument translation: ecx is the only live input, EAX/stack belong to the final callee. Non-virtual, unguarded, no frame — safe to call only after construction installs the sub-controller. Source spelling (MSVC .NET 2003 /O2): out-of-line return-position member call on a pointer member; cdecl wrappers instead spill the self pointer through [esp+4] and fail the byte match.
 */

#include "je_common.h"
struct Callee { int run(); };
struct Big {
    uint8_t raw[0x310];
    Callee *sub;
    int go();
};
int Big::go() { return sub->run(); }
