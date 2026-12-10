// Function: je_game_00512060
// Address:  0x00512060 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:23:53.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00512060
/*
 * Notes:
 * CVisualEffect::AddDuration (0x00512060, 115 B) in cvisualeffect.cpp (BioWare_GameLogic.cpp) accumulates or extends the active lifetime of a CVisualEffect instance when a stacked effect instance with duration nDuration (in milliseconds, or 0 for permanent) is applied.
 * 
 * Parameters & Key Struct Offsets (CVisualEffect):
 * - this (ECX): CVisualEffect* instance.
 * - nDuration (unsigned long, [esp+4]): duration to add; 0 denotes an indefinite/permanent reference rather than a timed duration.
 * - +0x44 (unsigned long m_nRemainingDuration): current remaining countdown timer for timed effects.
 * - +0x48 (unsigned short m_nEffectType): effect duration/stacking mode discriminator (handles 0x191 and 0x192).
 * - +0x64 (int m_bTimerActive): flag set to 1 when a previously inactive timed effect (type 0x192 with m_nMaxDuration == 0) starts counting down.
 * - +0x138 (unsigned long m_nMaxDuration): tracked maximum timed duration across stacked applications.
 * - +0x13c (int m_nPermanentCount): reference count of stacked permanent (nDuration == 0) applications.
 * 
 * Algorithm & Side Effects:
 * - If nDuration == 0, increments m_nPermanentCount and returns 1 without inspecting m_nEffectType.
 * - Otherwise switches on m_nEffectType:
 *   - Case 0x191: sets m_nMaxDuration = max(m_nMaxDuration, nDuration) using unsigned comparison and returns 1.
 *   - Case 0x192: if m_nMaxDuration != 0, takes max(m_nRemainingDuration, nDuration) and writes it to both m_nRemainingDuration and m_nMaxDuration; if m_nMaxDuration == 0, initializes m_nRemainingDuration = nDuration, sets m_bTimerActive = 1, and stores m_nMaxDuration = nDuration; returns 1.
 *   - Default: rejects unsupported effect types by returning 0 immediately without modifying any fields.
 * 
 * Compiler Codegen & Modding Notes:
 * - Initializing int bResult = 1 before the branch with default: return 0 inside the switch while all succeeding paths fall through to return bResult causes MSVC 7.1 /O2 to hoist mov eax, 1 and push esi into the entry block (L2..L3) instead of shrink-wrapping push esi past jne, while reusing eax across add [ecx+0x13c], eax, sub esi, eax, and mov [ecx+0x64], eax.
 * - Modders adjusting visual effect stacking durations or permanent VFX reference counting can hook this method to alter duration max-clamping or allow additional m_nEffectType values.
 */

class CVisualEffect {
public:
    unsigned char m_pad00[0x44];
    unsigned long m_nRemainingDuration;
    unsigned short m_nEffectType;
    unsigned char m_pad4a[0x1a];
    int m_bTimerActive;
    unsigned char m_pad68[0xd0];
    unsigned long m_nMaxDuration;
    int m_nPermanentCount;

    int AddDuration(unsigned long nDuration);
};

int CVisualEffect::AddDuration(unsigned long nDuration) {
    int bResult = 1;
    if (nDuration == 0) {
        m_nPermanentCount++;
    } else {
        switch (m_nEffectType) {
        case 0x191:
            if (m_nMaxDuration > nDuration) {
                nDuration = m_nMaxDuration;
            }
            m_nMaxDuration = nDuration;
            break;
        case 0x192:
            if (m_nMaxDuration != 0) {
                if (m_nRemainingDuration > nDuration) {
                    nDuration = m_nRemainingDuration;
                }
                m_nRemainingDuration = nDuration;
                m_nMaxDuration = nDuration;
            } else {
                m_nRemainingDuration = nDuration;
                m_bTimerActive = 1;
                m_nMaxDuration = nDuration;
            }
            break;
        default:
            return 0;
        }
    }
    return bResult;
}
