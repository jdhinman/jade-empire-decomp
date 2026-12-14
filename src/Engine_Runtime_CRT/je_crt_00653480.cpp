// Function: je_crt_00653480
// Address:  0x00653480 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:45:06.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653480
/*
 * Notes:
 * Subsystem & Role:
 * Default constructor for `CExoLocString` (or localized string container) in Engine_Runtime_CRT.cpp. Initializes the string list pointer and element count to zero, and assigns the string reference ID either from a one-shot global pending override (if armed) or to `-1` (no TLK string reference).
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CExoLocString` instance being constructed; returned in `eax`.
 *   - Offset +0x00 (`void* m_pStringList`): Pointer to the localized string entry list, initialized to `NULL`.
 *   - Offset +0x04 (`unsigned int m_nStringCount`): Entry count or buffer length, initialized to `0`.
 *   - Offset +0x08 (`int m_nStringRef`): Dialog/TLK string reference ID, initialized to `g_nPendingStringRef` if armed, otherwise `-1`.
 * - Globals:
 *   - `g_bUsePendingStringRef`: One-shot flag (`1` when a pending default string ref is queued).
 *   - `g_nPendingStringRef`: Pending string reference value consumed on the next construction.
 * 
 * Algorithm & Side Effects:
 * 1. Clears `m_pStringList` and `m_nStringCount` to `0` using a shared zero register (`xor ecx, ecx`).
 * 2. Checks `g_bUsePendingStringRef == 1`. If true, resets `g_bUsePendingStringRef = 0` and loads `g_nPendingStringRef` into `nRef`.
 * 3. Otherwise sets `nRef = -1`.
 * 4. Stores `nRef` into `m_nStringRef` and returns `this` in `eax`.
 * 
 * Edge Cases & Codegen Details:
 * - Computing the selected value into a single local `nRef` (or ternary/inline helper) before storing to `m_nStringRef` causes MSVC 7.1 (/O2) to emit `or ecx, -1; mov [eax+8], ecx` on the fallback path and tail-duplicate the store + `ret` into both branches.
 */

extern int g_bUsePendingStringRef;
extern int g_nPendingStringRef;

class CExoLocString {
public:
    void* m_pStringList;
    unsigned int m_nStringCount;
    int m_nStringRef;

    CExoLocString();
};

CExoLocString::CExoLocString() {
    m_pStringList = 0;
    m_nStringCount = 0;
    int nRef;
    if (g_bUsePendingStringRef == 1) {
        g_bUsePendingStringRef = 0;
        nRef = g_nPendingStringRef;
    } else {
        nRef = -1;
    }
    m_nStringRef = nRef;
}
