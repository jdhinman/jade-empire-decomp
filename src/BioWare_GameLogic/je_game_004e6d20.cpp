// Function: je_game_004e6d20
// Address:  0x004e6d20 (255 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:50:01.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6d20
/*
 * Notes:
 * Role & Subsystem:
 * CCombatReactionHandler::PlayStaggerAnim (VA 0x004e6d20, 255 bytes, BioWare_GameLogic.cpp) triggers a creature's hit-reaction/stagger animation via its animation controller, selecting between animation ID `0xbf` at speed `1.5f` (`bFlag != 0`) or animation ID `0xc0` at speed `2.5f` (`bFlag == 0`) unless the creature is already in immune/protected state 8 or 9.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CCombatReactionHandler*`): unused inside the method body.
 * - `bFlag` (`int32_t`, `[esp+0x48]`): selects reaction variant (`!= 0` -> anim `0xbf`, speed `1.5f`, calls `ResetState(0, 0)`; `== 0` -> anim `0xc0`, speed `2.5f`, sets `m_nAnimMode = 8`).
 * - `pCreature` (`CCreature*`, `[esp+0x4c]`): queried via `HasState(int32_t)` (`0x004b81f0`), virtual `GetCombatStyle()` (vtable `+0x11c`), virtual `GetMirrorFlag()` (vtable `+0x124`), and `CCreatureAnimController* m_pAnimController` at `+0x358`.
 * - `CCreatureAnimController`: holds `int32_t m_nAnimMode` at `+0x338`, exposes `ResetState(0, 0)` (`0x00440fd0`) and `QueueAnimation(SAnimRequest*, int32_t)` (`0x00443d80`).
 * - Local `SAnimRequest` (size `0x40` bytes): `m_nAnimId` (`+0x00`), `m_nLayer = -1` (`+0x04`), `m_nStyleId` (`+0x08`), `m_bMirrored` (`+0x0c`), `m_fSpeed = 1.0f` (`+0x10`), `m_nFlag1C = 1` (`+0x1c`), with remaining fields zeroed.
 * 
 * Algorithm & Side Effects:
 * Returns immediately if `pCreature->HasState(9)` or `pCreature->HasState(8)` is nonzero. Otherwise constructs a default `SAnimRequest`, sets `nAnimId = 0xbf` (overridden to `0xc0` if `bFlag == 0`) and `fSpeed = 1.5f` (overridden to `2.5f` if `bFlag == 0`), populates `m_nAnimId`, `m_nStyleId`, `m_bMirrored`, `m_nField20 = 0`, and `m_fSpeed`. Calls `ResetState(0, 0)` when `bFlag != 0` or writes `m_pAnimController->m_nAnimMode = 8` when `bFlag == 0`, then submits the request via `QueueAnimation(&cReq, 0)`.
 * 
 * Edge Cases & Codegen Details:
 * Relying on natural 4-byte alignment of `float m_fSpeed` after `uint8_t m_bMirrored` instead of an explicit `uint8_t[3]` array prevents MSVC 7.1 from emitting a `/GS` stack cookie. Writing separate `if (bFlag == 0)` override blocks instead of ternary operators avoids branchless `sbb` folding on `0xbf`/`0xc0` and spills `fSpeed` into the dead `pCreature` argument slot (`[esp+0x54]`).
 */

#include "je_common.h"

struct SAnimRequest {
    int32_t  m_nAnimId;
    int32_t  m_nLayer;
    uint32_t m_nStyleId;
    uint8_t  m_bMirrored;
    float    m_fSpeed;
    int32_t  m_nField14;
    int32_t  m_nField18;
    int32_t  m_nFlag1C;
    int32_t  m_nField20;
    int32_t  m_nField24;
    int32_t  m_nField28;
    int32_t  m_nField2C;
    int32_t  m_nField30;
    int32_t  m_nField34;
    int32_t  m_nField38;
    int32_t  m_nField3C;

    SAnimRequest() {
        m_nLayer = -1;
        m_nStyleId = 0;
        m_bMirrored = 0;
        m_fSpeed = 1.0f;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nFlag1C = 1;
        m_nField20 = 0;
        m_nField24 = 0;
        m_nField28 = 0;
        m_nField2C = 0;
        m_nField30 = 0;
        m_nField34 = 0;
        m_nField38 = 0;
        m_nField3C = 0;
    }
};

struct CCreatureAnimController {
    uint8_t m_pad00[0x338];
    int32_t m_nAnimMode;

    void ResetState(int32_t nArg0, int32_t nArg1);
    void QueueAnimation(SAnimRequest* pReq, int32_t nArg1);
};

struct CCreature {
    uint8_t                  m_pad00[0x354];
    CCreatureAnimController* m_pAnimController;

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
    virtual void UnusedVfn28();
    virtual void UnusedVfn2C();
    virtual void UnusedVfn30();
    virtual void UnusedVfn34();
    virtual void UnusedVfn38();
    virtual void UnusedVfn3C();
    virtual void UnusedVfn40();
    virtual void UnusedVfn44();
    virtual void UnusedVfn48();
    virtual void UnusedVfn4C();
    virtual void UnusedVfn50();
    virtual void UnusedVfn54();
    virtual void UnusedVfn58();
    virtual void UnusedVfn5C();
    virtual void UnusedVfn60();
    virtual void UnusedVfn64();
    virtual void UnusedVfn68();
    virtual void UnusedVfn6C();
    virtual void UnusedVfn70();
    virtual void UnusedVfn74();
    virtual void UnusedVfn78();
    virtual void UnusedVfn7C();
    virtual void UnusedVfn80();
    virtual void UnusedVfn84();
    virtual void UnusedVfn88();
    virtual void UnusedVfn8C();
    virtual void UnusedVfn90();
    virtual void UnusedVfn94();
    virtual void UnusedVfn98();
    virtual void UnusedVfn9C();
    virtual void UnusedVfnA0();
    virtual void UnusedVfnA4();
    virtual void UnusedVfnA8();
    virtual void UnusedVfnAC();
    virtual void UnusedVfnB0();
    virtual void UnusedVfnB4();
    virtual void UnusedVfnB8();
    virtual void UnusedVfnBC();
    virtual void UnusedVfnC0();
    virtual void UnusedVfnC4();
    virtual void UnusedVfnC8();
    virtual void UnusedVfnCC();
    virtual void UnusedVfnD0();
    virtual void UnusedVfnD4();
    virtual void UnusedVfnD8();
    virtual void UnusedVfnDC();
    virtual void UnusedVfnE0();
    virtual void UnusedVfnE4();
    virtual void UnusedVfnE8();
    virtual void UnusedVfnEC();
    virtual void UnusedVfnF0();
    virtual void UnusedVfnF4();
    virtual void UnusedVfnF8();
    virtual void UnusedVfnFC();
    virtual void UnusedVfn100();
    virtual void UnusedVfn104();
    virtual void UnusedVfn108();
    virtual void UnusedVfn10C();
    virtual void UnusedVfn110();
    virtual void UnusedVfn114();
    virtual void UnusedVfn118();
    virtual uint32_t GetCombatStyle();
    virtual void UnusedVfn120();
    virtual uint8_t GetMirrorFlag();

    int32_t HasState(int32_t nState);
};

struct CCombatReactionHandler {
    void PlayStaggerAnim(int32_t bFlag, CCreature* pCreature);
};

void CCombatReactionHandler::PlayStaggerAnim(int32_t bFlag, CCreature* pCreature) {
    if (pCreature->HasState(9) || pCreature->HasState(8)) {
        return;
    }

    SAnimRequest cReq;
    int32_t nAnimId = 0xbf;
    if (bFlag == 0) {
        nAnimId = 0xc0;
    }
    float fSpeed = 1.5f;
    if (bFlag == 0) {
        fSpeed = 2.5f;
    }

    cReq.m_nAnimId = nAnimId;
    cReq.m_nStyleId = pCreature->GetCombatStyle();
    cReq.m_bMirrored = pCreature->GetMirrorFlag();
    cReq.m_nField20 = 0;
    cReq.m_fSpeed = fSpeed;

    if (bFlag != 0) {
        pCreature->m_pAnimController->ResetState(0, 0);
    } else {
        pCreature->m_pAnimController->m_nAnimMode = 8;
    }

    pCreature->m_pAnimController->QueueAnimation(&cReq, 0);
}
