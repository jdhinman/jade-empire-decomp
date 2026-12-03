// Function: je_ai_0042d250
// Address:  0x0042d250 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T05:09:18.573Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042d250
/*
 * Notes:
 * Purpose: AI tick dispatcher (je_ai_0042d250, 28 bytes) — when the subsystem/controller pointer at +0x120 of the owning game object is attached, first runs the subsystem's per-frame update (je_game_006828a0, a __thiscall receiving the SUBSYSTEM as its this), then tail-jumps into the owner's own completion handler with this restored in ECX. When no subsystem is attached both steps are skipped and the method returns immediately — an optional-driver pattern used by walkmesh/AI composites that only advance while a controller owns them. ABI: __thiscall, this in ECX, 0 stack args. ECX is reloaded from [esi+0x120] for the inner call, then mov ecx,esi restores the owner before the tail jmp, so the final handler receives the original owner; ESI is pinned across the two calls via push/pop esi (the callee clobbers caller-saved registers). Invariants: subsystem pointer must be null or a constructed object; the owner's completion handler runs exactly once per non-null tick; controller attach/detach mid-tick affects only subsequent ticks since the pointer was loaded up front. Codegen notes (MSVC .NET 2003 /O2): declaring Sub::update and Big::finish out-of-line (declared, no body in this TU) forces the real call + tail jmp; a null-checked member if with a trailing member call reproduces the je-to-pop/ret cold exit exactly. The forwarder shape matches the je_ai_00425xxx family idiom.
 */

#include "je_common.h"
struct Sub { void update(); };
struct Big {
    uint8_t raw[0x120];
    Sub* sub;        // +0x120
    void finish();
    void tick();
};
void Big::tick() {
    if (sub != 0) {
        sub->update();
        finish();
    }
}
