// Function: je_ai_00401340
// Address:  0x00401340 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T04:58:25.598Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401340
/*
 * Notes:
 * Purpose: tagged-variant accessor in the AI/WalkMesh TU — returns the +0x4 payload dword only when the tag dword at +0x0 equals 4 (the 'valid walk target' variant id in the reconstruction), otherwise reports 0. Typical of a discriminated result struct exposed through a safe getter so callers never read the payload of a non-matching variant. ABI: __thiscall, this in ECX, no stack args, ret (no cleanup); result in EAX. Both returns are materialized as separate 1-byte tails (mov eax,[ecx+4]; ret / xor eax,eax; ret), so the function is 12 bytes with no shared epilogue. Invariants: tag==4 guarantees payload holds a valid dword; any other tag yields exactly 0 — callers rely on 0 as 'none'. No side effects, no ordering constraints; safe to call repeatedly. Codegen notes (MSVC .NET 2003 /O2): `if (kind == 4) return payload; return 0;` emits cmp DWORD PTR [ecx],4 / jne <cold> / mov eax,[ecx+4] / ret / xor eax,eax / ret — the cold xor-return is placed AFTER the hot path, and the comparison stays as a direct [ecx] memory compare (no register load) because the value is used once. Writing the inverse `(kind != 4) ? 0 : payload` produces the same block layout.
 */

#include "je_common.h"
struct Sel {
    int32_t kind;
    int32_t payload;
    int32_t getPayload();
};
int32_t Sel::getPayload() {
    if (kind == 4) {
        return payload;
    }
    return 0;
}
