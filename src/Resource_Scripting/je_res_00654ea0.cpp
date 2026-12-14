// Function: je_res_00654ea0
// Address:  0x00654ea0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:44:49.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654ea0
/*
 * Notes:
 * Role & Subsystem:
 * Aurora Engine `CResRef::GetResRefStr` helper (`Resource_Scripting.cpp`), widely called across gameplay, AI, UI, and resource-management routines (`0x004290e0`, `0x0042e8a0`, `0x0043fc10`, `0x00440e00`, `0x00441050`, `0x00444530`, etc.) to convert a fixed-width 16-byte non-terminated resource reference into a NUL-terminated C string for logging, formatting, or lookups.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, zero stack arguments, plain `ret`) and returns `const char*` in `EAX`:
 * - `this + 0x00`: `char m_resRef[16]` — 16-byte resource identifier (not guaranteed to contain a trailing NUL byte when all 16 characters are used).
 * - Static global buffer `0x007ee6d4` (`char g_szResRefBuffer[17]`): 16 payload bytes (`0x007ee6d4..0x007ee6e3`) followed by a guaranteed NUL terminator at `0x007ee6e4`.
 * 
 * Algorithm & Side Effects:
 * Copies all 16 bytes from `[ecx..ecx+0xf]` into the static buffer `0x007ee6d4` as four unrolled 32-bit loads/stores (`eax`, `edx`, `eax`, `ecx`), writes `0x00` to byte 16 (`0x007ee6e4`), and returns the static buffer address `0x007ee6d4` in `EAX`. Because the return buffer is a single shared static array, the method is neither thread-safe nor re-entrant; subsequent calls overwrite the previously returned string.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, assigning the 16-byte POD struct into the static buffer unrolls into four register-pipelined dword moves without `rep movsd`, followed by the byte NUL write and immediate pointer load into `EAX`.
 */

struct CResRefData {
    char m_resRef[16];
};

class CResRefHelper {
public:
    CResRefData m_data;

    const char* GetResRefStr();
};

static char g_szResRefBuffer[17];

const char* CResRefHelper::GetResRefStr() {
    *(CResRefData*)g_szResRefBuffer = m_data;
    g_szResRefBuffer[16] = '\0';
    return g_szResRefBuffer;
}
