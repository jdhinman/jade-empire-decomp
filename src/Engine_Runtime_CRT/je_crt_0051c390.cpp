// Function: je_crt_0051c390
// Address:  0x0051c390 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:06.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c390
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x0051C390, 153 bytes, 0 stack args, void return) operating on a runtime entity object with an unsigned 32-bit target/resource identifier at struct offset +0x7C. When `[this+0x7C]` is greater than zero (unsigned `cmp [esi+0x7C], 0; jbe`), the method initializes a 4-byte local status word to -1 (`[esp+0x04]`), constructs a 12-byte BioWare runtime string (`je_crt_006534b0` at `[esp+0x08]`, containing char pointer, buffer length, and allocator tag) from a static C-string, and then constructs a temporary 92-byte (`0x5C`) dispatch/query helper (`je_crt_00470f60` at `[esp+0x14]`) to invoke its 4-argument member function (`je_crt_00472060`) with flags `0x08000000`, `m_nTargetId`, `&name`, and `&status`. Using a temporary `DispatchHelper().Execute(...)` expression is critical for MSVC .NET 2003 codegen: it keeps the constructor's `this` return value in `EAX` live through the stack pushes so the compiler passes `mov ecx, eax` rather than reloading `[esp+0x24]`, matching both the register schedule (`ECX`/`EDX`) and the `/EHsc` two-state SEH unwind table (`fs:0x0`, states 0 and 1) governing automatic destruction via `je_audio_006766e0` and `je_render_005a1a50`. Edge case: when `m_nTargetId == 0`, the branch skips all local construction and exits directly after restoring `fs:0x0`.
 */

#include "je_common.h"

struct RuntimeString {
    char *m_pData;
    uint32_t m_nLength;
    int32_t m_nAllocTag;

    RuntimeString(const char *text);
    ~RuntimeString();
};

struct DispatchHelper {
    uint32_t m_aData[23];

    DispatchHelper();
    ~DispatchHelper();
    void Execute(uint32_t flags, uint32_t targetId, RuntimeString *name, int32_t *outStatus);
};

extern const char g_szDefaultName[];

struct RuntimeEntity {
    uint32_t m_aPad[31];
    uint32_t m_nTargetId;

    void sub_0051c390();
};

void RuntimeEntity::sub_0051c390() {
    if (m_nTargetId > 0) {
        int32_t status = -1;
        RuntimeString name(g_szDefaultName);
        DispatchHelper().Execute(0x08000000, m_nTargetId, &name, &status);
    }
}
