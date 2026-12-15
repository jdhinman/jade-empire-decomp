// Function: je_anim_004a8c70
// Address:  0x004a8c70 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:52:13.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8c70
/*
 * Notes:
 * `CAnimationController::PlayReactionAnimation` (VA `0x004a8c70`, 173 bytes, `Animation_Skeleton.cpp`) selects and triggers a target creature's combat reaction animation based on the attacker's active combat style category and hit/reaction subtype.
 * 
 * ### Parameters & Struct Offsets
 * - ABI: `__thiscall` (`this` in `ecx`, 2 stack args `CNWSCreature* pTarget` at `[esp+0x04]` and `int nHitType` at `[esp+0x08]`, callee cleanup `ret 0x8`).
 * - `this+0x3CC`: `CCombatStyleData* m_pStyleData` — active combat style descriptor.
 * - `m_pStyleData+0xC0`: `int m_nStyleCategory` — style classification (`1`, `2`, or `3`).
 * 
 * ### Dispatch Table & Animation IDs
 * All matched cases invoke `CNWSCreature::PlayAnimation(nAnimId, 1.0f, 1, 0, 0)` (`0x4b72a0`, speed `1.0f` = `0x3F800000`, priority/flag `1`):
 * - `m_nStyleCategory == 1`:
 *   - `nHitType == 0` -> animation `0xD8` (216)
 *   - `nHitType == 2` -> animation `0xDA` (218)
 * - `m_nStyleCategory == 2`:
 *   - Any `nHitType` -> animation `0x33` (51)
 * - `m_nStyleCategory == 3`:
 *   - `nHitType == 0` -> animation `0xD7` (215)
 *   - `nHitType == 1` -> animation `0xD8` (216)
 *   - `nHitType == 2` -> animation `0xDA` (218)
 * - Unhandled style categories or hit types return cleanly with no animation triggered.
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy /G7`: both nested `switch` statements lower into sequential `sub eax, imm; je` chains (`sub eax, 0x1` under `/G7`), and identical `PlayAnimation` call blocks for `0xD8` and `0xDA` across categories `1` and `3` are tail-merged by the optimizer into shared call/return blocks.
 */

class CCombatStyleData {
public:
    unsigned char m_pad00[0xC0];
    int m_nStyleCategory;
};

class CNWSCreature {
public:
    void PlayAnimation(int nAnimId, float fSpeed, int nFlag, int nParam3, int nParam4);
};

class CAnimationController {
public:
    void PlayReactionAnimation(CNWSCreature* pTarget, int nHitType);

    unsigned char m_pad00[0x3CC];
    CCombatStyleData* m_pStyleData;
};

void CAnimationController::PlayReactionAnimation(CNWSCreature* pTarget, int nHitType) {
    switch (m_pStyleData->m_nStyleCategory) {
        case 1:
            switch (nHitType) {
                case 0:
                    pTarget->PlayAnimation(0xD8, 1.0f, 1, 0, 0);
                    break;
                case 2:
                    pTarget->PlayAnimation(0xDA, 1.0f, 1, 0, 0);
                    break;
            }
            break;
        case 2:
            pTarget->PlayAnimation(0x33, 1.0f, 1, 0, 0);
            break;
        case 3:
            switch (nHitType) {
                case 0:
                    pTarget->PlayAnimation(0xD7, 1.0f, 1, 0, 0);
                    break;
                case 1:
                    pTarget->PlayAnimation(0xD8, 1.0f, 1, 0, 0);
                    break;
                case 2:
                    pTarget->PlayAnimation(0xDA, 1.0f, 1, 0, 0);
                    break;
            }
            break;
    }
}
