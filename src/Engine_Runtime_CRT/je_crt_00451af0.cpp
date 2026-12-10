// Function: je_crt_00451af0
// Address:  0x00451af0 (256 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:05:24.892Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451af0
/*
 * Notes:
 * Role & Subsystem:
 * CPartyController::ResetAreaCreatureAnimations (VA 0x00451af0, 256 bytes, Engine_Runtime_CRT.cpp) looks up the active area from the party leader and resets combat states and animation controllers for every creature currently in the area that is not in protected states 8 or 9 (e.g., dead or disabled).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CPartyController*`): holds `int32_t m_nCount` at `+0x00` and `CPartyMember** m_pMembers` at `+0x08`.
 * - `CPartyMember`: holds `CAreaRef* m_pAreaRef` at `+0x550`, exposing `GetArea(1)` (`0x004fc740`).
 * - `CArea`: holds `CAreaCreatureList* m_pCreatureList` at `+0x1b8`, which stores `int32_t m_nCount` at `+0x28` and exposes `CObjectID GetCreatureID(int32_t)` (`0x004fba30`, returning a non-POD 4-byte `CObjectID` via hidden sret pointer).
 * - `CServerExoApp` (`0x0076c924`): dereferences `m_pInternal` at `+0xa0` and resolves creatures via `GetCreature(const CObjectID&)` (`0x004611b0`).
 * - `CCreature`: provides virtual `IsPlayerCharacter()` (vtable `+0x28`), `HasState(int32_t)` (`0x004b81f0`), `CCreatureAnimController* m_pAnimController` at `+0x358`, and `CCombatState* m_pCombatState` at `+0x620`.
 * - `CCombatState`: exposes reset helpers `0x00439750` and `0x00437900`.
 * - `CCreatureAnimController`: exposes `ResetPlayerAnim(1, 0)` (`0x004430f0`), `ResetNpcAnim(0, 0)` (`0x00440fd0`), and `SetTimer(-1.0f)` (`0x00440730`, passing `0xbf800000`).
 * 
 * Algorithm & Side Effects:
 * Verifies `m_nCount > 0`, `m_pMembers != 0`, and `m_pMembers[0] != 0`, then fetches `pArea = m_pMembers[0]->GetAreaRef()->GetArea(1)`. When non-null, constructs a default `CObjectID` initialized from `g_oidInvalid` (`0x006e832c`) and iterates `i` from `0` to `pArea->m_pCreatureList->m_nCount - 1`. For each creature resolved from `GetCreatureID(i)` that is non-null and lacks states 9 and 8, clears both combat sub-states, resets the animation controller (using the player variant when `IsPlayerCharacter()` is nonzero, else the NPC variant), and clears the animation timer to `-1.0f`.
 * 
 * Edge Cases & Codegen Details:
 * Declaring `CObjectID` with a user-defined constructor (`CObjectID() : m_nID(g_oidInvalid) {}`) makes the 4-byte struct non-POD so `GetCreatureID` returns through a hidden sret stack slot (`sub esp, 0x8`). Using nested `if` blocks instead of early returns plus inline `GetAreaRef()` matches the exact `mov eax, [eax+0x550]; ... mov ecx, eax` sequence and schedules `mov [esp+0x8], eax` after `push edi; xor edi, edi`.
 */

#include "je_common.h"

extern uint32_t g_oidInvalid;

struct CObjectID {
    uint32_t m_nID;

    CObjectID() : m_nID(g_oidInvalid) {}
};

struct CCombatState {
    void ResetA();
    void ResetB();
};

struct CCreatureAnimController {
    void ResetPlayerAnim(int32_t bFlag1, int32_t bFlag2);
    void ResetNpcAnim(int32_t bFlag1, int32_t bFlag2);
    void SetTimer(float fTime);
};

struct CCreature {
    uint8_t                  m_pad00[0x354];
    CCreatureAnimController* m_pAnimController;
    uint8_t                  m_pad35C[0x2c4];
    CCombatState*            m_pCombatState;

    virtual ~CCreature();
    virtual void UnusedVfn04();
    virtual void UnusedVfn08();
    virtual void UnusedVfn0C();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual void UnusedVfn18();
    virtual void UnusedVfn1C();
    virtual void UnusedVfn20();
    virtual void UnusedVfn24();
    virtual int32_t IsPlayerCharacter();

    int32_t HasState(int32_t nState);
};

struct CServerExoAppInternal {
    CCreature* GetCreature(const CObjectID& oidCreature);
};

struct CServerExoApp {
    uint8_t                m_pad00[0xa0];
    CServerExoAppInternal* m_pInternal;

    CServerExoAppInternal* GetInternal() const { return m_pInternal; }
};

extern CServerExoApp* g_pServerExoApp;

struct CAreaCreatureList {
    uint8_t m_pad00[0x28];
    int32_t m_nCount;

    CObjectID GetCreatureID(int32_t nIndex);
};

struct CArea {
    uint8_t            m_pad00[0x1b8];
    CAreaCreatureList* m_pCreatureList;
};

struct CAreaRef {
    CArea* GetArea(int32_t bFlag);
};

struct CPartyMember {
    uint8_t   m_pad00[0x550];
    CAreaRef* m_pAreaRef;

    CAreaRef* GetAreaRef() const { return m_pAreaRef; }
};

struct CPartyController {
    int32_t        m_nCount;
    int32_t        m_nAllocated;
    CPartyMember** m_pMembers;

    void ResetAreaCreatureAnimations();
};

void CPartyController::ResetAreaCreatureAnimations() {
    if (m_nCount > 0 && m_pMembers != 0 && m_pMembers[0] != 0) {
        CArea* pArea = m_pMembers[0]->GetAreaRef()->GetArea(1);
        if (pArea != 0) {
            CObjectID oidCreature;
            for (int32_t i = 0; i < pArea->m_pCreatureList->m_nCount; i++) {
                oidCreature = pArea->m_pCreatureList->GetCreatureID(i);
                CCreature* pCreature = g_pServerExoApp->GetInternal()->GetCreature(oidCreature);
                if (pCreature != 0 && !pCreature->HasState(9) && !pCreature->HasState(8)) {
                    pCreature->m_pCombatState->ResetA();
                    pCreature->m_pCombatState->ResetB();
                    if (pCreature->IsPlayerCharacter()) {
                        pCreature->m_pAnimController->ResetPlayerAnim(1, 0);
                    } else {
                        pCreature->m_pAnimController->ResetNpcAnim(0, 0);
                    }
                    pCreature->m_pAnimController->SetTimer(-1.0f);
                }
            }
        }
    }
}
