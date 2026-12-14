// Function: je_game_00681580
// Address:  0x00681580 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:10:27.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681580
/*
 * Notes:
 * Subsystem & Role:
 * Aurora minigame subsystem destructor (`CMinigameDataOwner::~CMinigameDataOwner`). Releases the single heap-allocated buffer pointer stored at offset `+0x10` via global `operator delete`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`): `CMinigameDataOwner` instance.
 *   - `+0x10`: `int* m_pDataBuffer` (trivially destructible heap allocation).
 * 
 * Algorithm & Side Effects:
 * - Loads `m_pDataBuffer` from `[ecx+0x10]` and passes it directly to `operator delete` (`0x6B2306`), which safely handles `NULL` pointers without a caller-side null check because `int` has a trivial destructor.
 * 
 * Compiler Codegen Details:
 * - MSVC emits `mov eax, [ecx+0x10]; push eax; call operator delete; pop ecx; ret` (11 bytes, using `pop ecx` as a 1-byte stack cleanup instead of `add esp, 4`).
 */

class CMinigameDataOwner {
public:
    unsigned char m_pad00[0x10];
    int* m_pDataBuffer;

    ~CMinigameDataOwner();
};

CMinigameDataOwner::~CMinigameDataOwner() {
    delete m_pDataBuffer;
}
