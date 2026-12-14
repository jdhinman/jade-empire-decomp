// Function: je_game_00668c90
// Address:  0x00668c90 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:39.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668c90
/*
 * Notes:
 * CSoundResource::IsValid (0x00668c90, 18 B) checks whether a sound resource has an active inner stream wrapper and returns its byte validity flag.
 * 
 * Subsystem & Role:
 * Part of the Aurora audio subsystem (called heavily by `CAudioManager::Update` at 0x0066e720). Provides a null-safe getter that inspects the nested stream state object and zero-extends its `m_bValid` byte flag into a 32-bit integer result.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): pointer to `CSoundResource`.
 * - `this + 0x08` (`m_pWrapper`): nullable pointer to `CSoundStreamWrapper`.
 * - `m_pWrapper + 0x20` (`m_pState`): pointer to `CSoundStreamState`.
 * - `m_pState + 0x29` (`m_bValid`): `unsigned char` boolean flag.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pWrapper` from `[ecx + 0x08]`; if null, returns `0` (`xor eax, eax; ret`).
 * 2. Otherwise dereferences `[eax + 0x20]` (`m_pState`) and returns `movzx eax, BYTE PTR [eax + 0x29]`. Pure read-only accessor.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits an 8-instruction leaf `__thiscall` method with an inline early `ret` on the non-null path and zero stack overhead.
 */

struct CSoundStreamState {
    unsigned char m_pad00[0x29];
    unsigned char m_bValid;
};

struct CSoundStreamWrapper {
    unsigned char m_pad00[0x20];
    CSoundStreamState* m_pState;
};

class CSoundResource {
public:
    unsigned char m_pad00[0x08];
    CSoundStreamWrapper* m_pWrapper;

    int IsValid();
};

int CSoundResource::IsValid() {
    if (m_pWrapper != 0) {
        return m_pWrapper->m_pState->m_bValid;
    }
    return 0;
}
