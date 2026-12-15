// Function: je_render_005a1390
// Address:  0x005a1390 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:50:47.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1390
/*
 * Notes:
 * Formats a signed 32-bit integer followed by a newline (`"%d\n"`) into a 32-byte stack buffer and emits it through the renderer's virtual text output method (`vtable+0x200`) in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Role and Subsystem:
 * Helper method on `CAuroraRenderer` used for writing diagnostic, shader, or serialization text output lines containing integer values to an output stream or file handle.
 * 
 * Parameters and Stack Layout:
 * - `this` (`CAuroraRenderer*`, in `ECX`, saved in `ESI`): renderer object whose vtable entry at offset `+0x200` (slot 128) is `WriteTextStream(void* pStream, const char* pszText)`.
 * - `pStream` (`void*`, `[esp+0x2c]` after prologue): destination stream/file handle forwarded to `WriteTextStream`.
 * - `nValue` (`int`, `[esp+0x30]` after prologue): integer formatted with `"%d\n"`.
 * - Local frame (`0x24` bytes): `char szBuffer[32]` (`0x20` bytes) plus a 4-byte `/GS` security cookie at `[esp+0x24]`.
 * 
 * Algorithm and Edge Cases:
 * 1. Saves the `/GS` stack cookie from `__security_cookie` into the local frame.
 * 2. Calls `AuroraFormatString(szBuffer, 32, "%d\n", nValue)` (`__cdecl`, 16 bytes cleaned via `add esp, 0x10`), bounding output to 32 bytes to prevent buffer overflow.
 * 3. Invokes `this->WriteTextStream(pStream, szBuffer)` via virtual dispatch (`call DWORD PTR [edx+0x200]`).
 * 4. Validates the stack cookie via `__security_check_cookie`, restores `ESI` and `ESP`, and returns cleaning 8 bytes (`ret 0x8`).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (`/O2 /Ob2 /GS`) automatically enables the `/GS` 1.0 stack cookie because `szBuffer` is a local `char` array of 32 bytes (>= 5 bytes), interleaves the reload of `pStream` and `this`'s vtable pointer before `add esp, 0x10`, and calls `__security_check_cookie` right before tearing down the 36-byte stack frame.
 */

extern "C" int AuroraFormatString(char* pszDest, int nMaxCount, const char* pszFormat, ...);

#define RENDER_VSLOT_4(base) \
    virtual void VSlot_##base##_0(); \
    virtual void VSlot_##base##_1(); \
    virtual void VSlot_##base##_2(); \
    virtual void VSlot_##base##_3();

#define RENDER_VSLOT_16(base) \
    RENDER_VSLOT_4(base##_a) \
    RENDER_VSLOT_4(base##_b) \
    RENDER_VSLOT_4(base##_c) \
    RENDER_VSLOT_4(base##_d)

class CAuroraRenderer {
public:
    RENDER_VSLOT_16(g0)
    RENDER_VSLOT_16(g1)
    RENDER_VSLOT_16(g2)
    RENDER_VSLOT_16(g3)
    RENDER_VSLOT_16(g4)
    RENDER_VSLOT_16(g5)
    RENDER_VSLOT_16(g6)
    RENDER_VSLOT_16(g7)
    virtual void WriteTextStream(void* pStream, const char* pszText);

    void WriteFormattedIntLine(void* pStream, int nValue);
};

void CAuroraRenderer::WriteFormattedIntLine(void* pStream, int nValue) {
    char szBuffer[32];
    AuroraFormatString(szBuffer, 32, "%d\n", nValue);
    WriteTextStream(pStream, szBuffer);
}
