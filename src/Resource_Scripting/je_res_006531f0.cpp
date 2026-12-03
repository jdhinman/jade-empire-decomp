// Function: je_res_006531f0
// Address:  0x006531f0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:27.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006531f0
/*
 * Notes:
 * Purpose: Displays a fatal/critical scripting or resource error dialog in Resource_Scripting.cpp by formatting diagnostic arguments into a temporary dynamic string and presenting it via Win32 MessageBoxA with uType 0x1010 (MB_ICONERROR | MB_SYSTEMMODAL). ABI & Parameters: __stdcall free function (ret 0xc) taking three 32-bit stack arguments: line at [esp+0x1c], file at [esp+0x20], and an optional detail string at [esp+0x24]. Local Layout & Callees: Allocates a 12-byte (0xc) string object at [esp+0x00] (pointer, length, capacity), constructed by je_crt_00653480, formatted via variadic __cdecl member Format (je_game_00653fc0, which receives this as the first stack argument and cleans 0x10 bytes for 2 format args or 0x14 bytes for 3 format args), converted to a C string via je_crt_00653f10, and destroyed by je_render_005a1a50. Codegen & SEH: Under /EHsc, MSVC emits a 12-byte fs:0x0 registration record at [esp+0x0c..0x17], sets EH state to 0 after construction, and resets it to -1 before destruction. Testing if (!detail) generates test eax, eax / jne with hoisted loads of file (ecx) and &msg (edx) across both branches, and right-to-left __stdcall argument evaluation pushes 0x1010 and the caption before evaluating msg.CStr() for MessageBoxA. Edge cases: Passing NULL for detail selects the shorter two-argument format string without dereferencing detail; MessageBoxA uses a NULL hWnd and blocks until dismissed; any C++ exception during formatting unwinds via the SEH handler to invoke the local string destructor.
 */

#include "je_common.h"

class CFormatString {
public:
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    CFormatString();
    ~CFormatString();
    void Format(const char* fmt, ...);
    const char* CStr() const;
};

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(
    void* hWnd,
    const char* lpText,
    const char* lpCaption,
    uint32_t uType
);

void __stdcall sub_006531f0(int line, const char* file, const char* detail) {
    CFormatString msg;
    if (!detail) {
        msg.Format("Error in %s line %d", file, line);
    } else {
        msg.Format("Error in %s line %d: %s", file, line, detail);
    }
    MessageBoxA(0, msg.CStr(), "Error", 0x1010);
}
