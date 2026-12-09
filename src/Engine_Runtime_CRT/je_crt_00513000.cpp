// Function: je_crt_00513000
// Address:  0x00513000 (635 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:21:32.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00513000
/*
 * Notes:
 * Function Role & Subsystem:
 * CGameEffect::Apply activates an Aurora Engine gameplay/combat status effect instance by dispatching to the type-specific application handler for the effect's kind and marking the effect as currently applied. Its immediately adjacent counterpart at 0x005130a0 performs the inverse removal dispatch when m_bApplied is non-zero.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (CGameEffect*, passed in ECX, preserved in ESI):
 *   - `+0x5c` (`BOOL m_bEnabled`): Master activation flag; effects with m_bEnabled == 0 are ignored.
 *   - `+0x85` (`unsigned char m_nEffectType`): Effect type discriminator byte loaded via `movzx eax, BYTE PTR [esi+0x85]`.
 *   - `+0x100` (`BOOL m_bApplied`): Re-entrancy guard preventing an already-applied effect from being applied twice.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `m_bEnabled == 0` or `m_bApplied != 0`.
 * 2. Switches on `m_nEffectType` across cases 1..6 via a 6-entry dense jump table at 0x00513088 (`add eax, -1; cmp eax, 5; ja default`).
 * 3. Dispatches to five distinct member handlers:
 *    - Case 2 -> `ApplyType2()` (0x00512c20), sets `m_bApplied = 1`.
 *    - Case 3 -> `ApplyType3()` (0x00512cb0), sets `m_bApplied = 1`.
 *    - Case 1 -> `ApplyType1()` (0x00512b60), sets `m_bApplied = 1`.
 *    - Case 5 -> `ApplyType5()` (0x00511eb0), sets `m_bApplied = 1`.
 *    - Case 6 -> `ApplyType6()` (0x00511f80), sets `m_bApplied = 1`.
 *    - Case 4 and all values outside 1..6 jump directly to the function epilogue without modifying `m_bApplied`.
 * 
 * Edge Cases & Codegen Details:
 * Each active switch case sets `m_bApplied = 1` before breaking, causing MSVC 7.1 `/O2` to duplicate the short 2-instruction epilogue (`mov DWORD PTR [esi+0x100], 1; pop esi; ret`) directly inside each case arm rather than jumping to a shared tail. Declaring the cases in source order (2, 3, 1, 5, 6) reproduces the exact emitted block ordering and dense 6-entry jump table with zero stack frame.
 */

typedef int BOOL;

class CGameEffect {
public:
    unsigned char m_pad00[0x5c];
    BOOL m_bEnabled;          // +0x5c
    unsigned char m_pad60[0x25];
    unsigned char m_nEffectType; // +0x85
    unsigned char m_pad86[0x7a];
    BOOL m_bApplied;          // +0x100

    void ApplyType1();
    void ApplyType2();
    void ApplyType3();
    void ApplyType5();
    void ApplyType6();

    void Apply();
};

void CGameEffect::Apply()
{
    if (m_bEnabled == 0 || m_bApplied != 0) {
        return;
    }

    switch (m_nEffectType) {
    case 2:
        ApplyType2();
        m_bApplied = 1;
        break;
    case 3:
        ApplyType3();
        m_bApplied = 1;
        break;
    case 1:
        ApplyType1();
        m_bApplied = 1;
        break;
    case 5:
        ApplyType5();
        m_bApplied = 1;
        break;
    case 6:
        ApplyType6();
        m_bApplied = 1;
        break;
    default:
        break;
    }
}
