// Function: je_game_00467ca0
// Address:  0x00467ca0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:28:12.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467ca0
/*
 * Notes:
 * Subsystem & Role:
 * Animation reset helper (`CAreaObject::ResetAnimation`, adjacent to `Area`, `Room`, `animloop1..3`, and `"null"`) in `BioWare_GameLogic.cpp` that clears or resets the active animation on the object's Aurora model (`m_pModel` at `+0x30`).
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`):
 * - `this + 0x30` (`m_pModel`): pointer to `CAurModel` (may be `NULL`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pModel` from `[ecx+0x30]` into `ECX` and checks if it is `NULL`.
 * 2. If non-null, pushes `-1.0f` (`0xbf800000`), `0`, `0`, `1.0f` (`0x3f800000`), and the string literal `"null"` (`0x006e8c3c`), then invokes `CAurModel::PlayAnimation` (`0x005eb580`).
 * 3. Returns directly.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, pushing immediate IEEE-754 float bit patterns (`-1.0f` and `1.0f`) alongside integer zeroes and `"null"` emits this exact 10-instruction, 32-byte frameless function with zero stack delta.
 */

class CAurModel {
public:
    void PlayAnimation(const char* szAnimName, float fSpeed, int nArg2, int nArg3, float fBlendTime);
};

class CAreaObject {
public:
    unsigned char m_pad00[0x30];
    CAurModel* m_pModel;

    void ResetAnimation();
};

void CAreaObject::ResetAnimation() {
    if (m_pModel != 0) {
        m_pModel->PlayAnimation("null", 1.0f, 0, 0, -1.0f);
    }
}
