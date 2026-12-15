// Function: je_render_005a1340
// Address:  0x005a1340 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:59:37.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1340
/*
 * Notes:
 * CAuroraRenderer::OutputDebugInt is a virtual diagnostic logging helper in Aurora_Renderer_D3D9.cpp (shared across the three renderer vtables at 0x00707268, 0x0070aa00, and 0x0070f1d8). It accepts a single 32-bit signed integer parameter (nValue) via __thiscall (this in ECX, stack cleaned with ret 4).
 * 
 * Implementation details:
 * - Allocates a 32-byte local character buffer (char szBuffer[32]) on the stack, which triggers MSVC 7.1 /GS stack-cookie protection (sub esp, 0x24: 0x20 bytes for szBuffer plus 4 bytes for the saved security cookie checked via __security_check_cookie on exit).
 * - Calls the engine's bounded formatting helper SafeSnprintf (0x005d5030, a wrapper around _vsnprintf that guarantees NUL termination at buffer[size - 1]) with format string "%d/n" (0x0070649c) and buffer capacity 32. Notably, the format literal contains a forward slash ("%d/n") rather than a newline escape, unlike the adjacent channel-aware sibling method which uses "%d\n" and dispatches to vtable offset +0x200.
 * - Dispatches the formatted string to the virtual string-output method at vtable offset +0x1f4 (slot 125, OutputDebugString(const char*)), preserving this in ESI across the cdecl formatting call.
 * 
 * Edge cases and invariants:
 * - Because SafeSnprintf enforces a 32-byte cap and writes a trailing NUL byte, any 32-bit signed integer (at most 11 characters plus "/n" and NUL) always fits without truncation.
 * - No heap allocations, exception-handling frames, or member-field mutations occur directly in this wrapper; all side effects are delegated to the virtual output target at +0x1f4.
 */

#include "je_common.h"

extern "C" void SafeSnprintf(char* pBuffer, int nBufferSize, const char* szFormat, ...);

class CAuroraRenderer {
public:
    virtual void VSlot000() = 0;
    virtual void VSlot001() = 0;
    virtual void VSlot002() = 0;
    virtual void VSlot003() = 0;
    virtual void VSlot004() = 0;
    virtual void VSlot005() = 0;
    virtual void VSlot006() = 0;
    virtual void VSlot007() = 0;
    virtual void VSlot008() = 0;
    virtual void VSlot009() = 0;
    virtual void VSlot010() = 0;
    virtual void VSlot011() = 0;
    virtual void VSlot012() = 0;
    virtual void VSlot013() = 0;
    virtual void VSlot014() = 0;
    virtual void VSlot015() = 0;
    virtual void VSlot016() = 0;
    virtual void VSlot017() = 0;
    virtual void VSlot018() = 0;
    virtual void VSlot019() = 0;
    virtual void VSlot020() = 0;
    virtual void VSlot021() = 0;
    virtual void VSlot022() = 0;
    virtual void VSlot023() = 0;
    virtual void VSlot024() = 0;
    virtual void VSlot025() = 0;
    virtual void VSlot026() = 0;
    virtual void VSlot027() = 0;
    virtual void VSlot028() = 0;
    virtual void VSlot029() = 0;
    virtual void VSlot030() = 0;
    virtual void VSlot031() = 0;
    virtual void VSlot032() = 0;
    virtual void VSlot033() = 0;
    virtual void VSlot034() = 0;
    virtual void VSlot035() = 0;
    virtual void VSlot036() = 0;
    virtual void VSlot037() = 0;
    virtual void VSlot038() = 0;
    virtual void VSlot039() = 0;
    virtual void VSlot040() = 0;
    virtual void VSlot041() = 0;
    virtual void VSlot042() = 0;
    virtual void VSlot043() = 0;
    virtual void VSlot044() = 0;
    virtual void VSlot045() = 0;
    virtual void VSlot046() = 0;
    virtual void VSlot047() = 0;
    virtual void VSlot048() = 0;
    virtual void VSlot049() = 0;
    virtual void VSlot050() = 0;
    virtual void VSlot051() = 0;
    virtual void VSlot052() = 0;
    virtual void VSlot053() = 0;
    virtual void VSlot054() = 0;
    virtual void VSlot055() = 0;
    virtual void VSlot056() = 0;
    virtual void VSlot057() = 0;
    virtual void VSlot058() = 0;
    virtual void VSlot059() = 0;
    virtual void VSlot060() = 0;
    virtual void VSlot061() = 0;
    virtual void VSlot062() = 0;
    virtual void VSlot063() = 0;
    virtual void VSlot064() = 0;
    virtual void VSlot065() = 0;
    virtual void VSlot066() = 0;
    virtual void VSlot067() = 0;
    virtual void VSlot068() = 0;
    virtual void VSlot069() = 0;
    virtual void VSlot070() = 0;
    virtual void VSlot071() = 0;
    virtual void VSlot072() = 0;
    virtual void VSlot073() = 0;
    virtual void VSlot074() = 0;
    virtual void VSlot075() = 0;
    virtual void VSlot076() = 0;
    virtual void VSlot077() = 0;
    virtual void VSlot078() = 0;
    virtual void VSlot079() = 0;
    virtual void VSlot080() = 0;
    virtual void VSlot081() = 0;
    virtual void VSlot082() = 0;
    virtual void VSlot083() = 0;
    virtual void VSlot084() = 0;
    virtual void VSlot085() = 0;
    virtual void VSlot086() = 0;
    virtual void VSlot087() = 0;
    virtual void VSlot088() = 0;
    virtual void VSlot089() = 0;
    virtual void VSlot090() = 0;
    virtual void VSlot091() = 0;
    virtual void VSlot092() = 0;
    virtual void VSlot093() = 0;
    virtual void VSlot094() = 0;
    virtual void VSlot095() = 0;
    virtual void VSlot096() = 0;
    virtual void VSlot097() = 0;
    virtual void VSlot098() = 0;
    virtual void VSlot099() = 0;
    virtual void VSlot100() = 0;
    virtual void VSlot101() = 0;
    virtual void VSlot102() = 0;
    virtual void VSlot103() = 0;
    virtual void VSlot104() = 0;
    virtual void VSlot105() = 0;
    virtual void VSlot106() = 0;
    virtual void VSlot107() = 0;
    virtual void VSlot108() = 0;
    virtual void VSlot109() = 0;
    virtual void VSlot110() = 0;
    virtual void VSlot111() = 0;
    virtual void VSlot112() = 0;
    virtual void VSlot113() = 0;
    virtual void VSlot114() = 0;
    virtual void VSlot115() = 0;
    virtual void VSlot116() = 0;
    virtual void VSlot117() = 0;
    virtual void VSlot118() = 0;
    virtual void VSlot119() = 0;
    virtual void VSlot120() = 0;
    virtual void VSlot121() = 0;
    virtual void VSlot122() = 0;
    virtual void VSlot123() = 0;
    virtual void VSlot124() = 0;
    virtual void OutputDebugString(const char* szMessage) = 0;

    void OutputDebugInt(int nValue);
};

void CAuroraRenderer::OutputDebugInt(int nValue) {
    char szBuffer[32];
    SafeSnprintf(szBuffer, 32, "%d/n", nValue);
    OutputDebugString(szBuffer);
}
