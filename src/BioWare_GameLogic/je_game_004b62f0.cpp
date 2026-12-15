// Function: je_game_004b62f0
// Address:  0x004b62f0 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:09:34.900Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b62f0
/*
 * Notes:
 * PlayDebugSoundCallback is a `__cdecl` callback function in `BioWare_GameLogic.cpp` that triggers one of three test/debug sound effects on an entity's embedded sound emitter based on an integer sound selector.
 * 
 * Parameters & Struct Layout:
 * - `nArg0`, `nArg1` (`int32_t`, `[esp+0x4]`, `[esp+0x8]` at entry): unused callback arguments.
 * - `pOwner` (`CSoundOwner*`, `[esp+0xc]` at entry): target object containing an embedded `CSoundEmitter m_SoundEmitter` at offset `+0x1f8`.
 * - `nSoundType` (`int32_t`, `[esp+0x10]` at entry): selector index (`0`, `1`, or `2`; other values are no-ops).
 * 
 * Algorithm & Side Effects:
 * - `nSoundType == 0`: implicitly constructs `CExoString("amb_clap")` (`0x6534b0`, EH state 0) and calls `pOwner->m_SoundEmitter.PlaySound(..., -1)` (`0x6772c0`).
 * - `nSoundType == 1`: implicitly constructs `CExoString("pl_musket_fire")` (EH state 1) and calls `PlaySound(..., -1)`.
 * - `nSoundType == 2`: implicitly constructs `CExoString("dog")` (EH state 2) and calls `PlaySound(..., -1)`.
 * - Destroys the constructed `CExoString` via `~CExoString()` (`0x5a1a50`) after `PlaySound` returns.
 * 
 * Codegen: Using implicit `const char*` -> `CExoString` conversion (or scoped locals) inside an `if / else if / else if` chain causes MSVC 7.1 to overlap the `0` and `1` string slots (`esp+0x0..0xb`), tail-merge `PlaySound` for cases `0` and `1`, and place case `2` at `esp+0xc..0x17`.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CExoString(const char* pszString);
    ~CExoString();
};

class CSoundEmitter {
public:
    void PlaySound(const CExoString& sSoundName, int32_t nPriority);
};

class CSoundOwner {
public:
    uint8_t m_pad00[0x1f8];
    CSoundEmitter m_SoundEmitter;
};

void PlayDebugSoundCallback(int32_t nArg0, int32_t nArg1, CSoundOwner* pOwner, int32_t nSoundType) {
    (void)nArg0;
    (void)nArg1;
    if (nSoundType == 0) {
        pOwner->m_SoundEmitter.PlaySound("amb_clap", -1);
    } else if (nSoundType == 1) {
        pOwner->m_SoundEmitter.PlaySound("pl_musket_fire", -1);
    } else if (nSoundType == 2) {
        pOwner->m_SoundEmitter.PlaySound("dog", -1);
    }
}
