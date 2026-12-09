// Function: je_crt_004be9a0
// Address:  0x004be9a0 (600 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:24:45.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004be9a0
/*
 * Notes:
 * Role & Subsystem:
 * CJECreature::SelectHitReactionAnimation (VA 0x004be9a0, 600 bytes) selects the hit-reaction animation ID and reaction mode for a creature receiving an attack in the Jade Empire combat system (Engine_Runtime_CRT).
 * 
 * Parameters & Key Offsets:
 * - `this` (ecx): `CJECreature*` with `m_oidSelf` (`CObjectID` at +0x08), `m_nCombatStance` (`uint16_t` at +0x384), `m_pCombatState` (`CCombatState*` at +0x574, containing `m_nReactionFlag` at +0x50), `m_Effects` (`CEffectList` at +0x678), and virtual `GetMaxHitPoints()` at vtable offset +0xe0.
 * - `nDamage` (uint32_t): incoming hit damage.
 * - `nHitType` (int): 0..10 hit classification driving the 11-entry jump table at 0x004bebcc.
 * - `nDirection` (int): directional flag tested in cases 8, 9, and 10.
 * - `nUnused` (int): reserved/unused parameter retained by the ABI.
 * - `pOutReactionType` / `pOutAnimID` (int*): output pointers for reaction mode and animation ID.
 * - Global `g_pAppManager` (0x0076c924) holds `m_oidFocusTarget` at +0xeb88, compared against `g_InvalidObjectID` (0x006e832c = 0xffffffff).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_Effects.HasEffect(0x11)` is nonzero and `nDamage == 0`, checks `m_nCombatStance == 0x4a` and whether `g_pAppManager->m_oidFocusTarget` is valid and differs from `m_oidSelf`; sets `*pOutReactionType = 0xd` and `*pOutAnimID` to 0x4c/0x49 (non-self focus) or 0x4b/0x48 (self or invalid focus).
 * 2. Otherwise, computes `bHeavyHit = ((nDamage / GetMaxHitPoints()) >= 0.2)` using unsigned integer division promoted to IEEE-754 double, sets `*pOutReactionType = 1`, and dispatches on `nHitType` (source case order 0, 2, 9, 10, 1, 3, 4, 6, 8, 5, 7, default). Cases 5 and 7 additionally clear `*pOutReactionType = 0` and `m_pCombatState->m_nReactionFlag = 0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /Oy` reuses the dead incoming `nDirection` stack slot for the address-taken `CObjectID` temporary created by the inlined self-assignment check in `CObjectID::operator=`, reuses `nDamage`'s stack slot for `fild` unsigned-to-double conversion (with `4294967296.0` bias), and tail-merges cases 5 and 7 while emitting independent epilogues for the other cases.
 */

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef int BOOL;

struct CObjectID {
    uint32_t m_nID;

    CObjectID() {}
    CObjectID(uint32_t id) : m_nID(id) {}

    CObjectID& operator=(const CObjectID& rhs) {
        if (this != &rhs) {
            m_nID = rhs.m_nID;
        }
        return *this;
    }

    bool operator==(const CObjectID& rhs) const {
        return m_nID == rhs.m_nID;
    }

    bool operator!=(const CObjectID& rhs) const {
        return m_nID != rhs.m_nID;
    }
};

extern CObjectID g_InvalidObjectID;

struct CAppManager {
    unsigned char m_pad00[0xeb88];
    CObjectID m_oidFocusTarget;
};

extern CAppManager* g_pAppManager;

struct CEffectList {
    int HasEffect(int nEffectType);
};

struct CCombatState {
    unsigned char m_pad00[0x50];
    int m_nReactionFlag;
};

class CJECreature {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual void VFunc55() {}
    virtual uint32_t GetMaxHitPoints();

    void SelectHitReactionAnimation(
        uint32_t nDamage,
        int nHitType,
        int nDirection,
        int nUnused,
        int* pOutReactionType,
        int* pOutAnimID);

    unsigned char m_pad04[0x4];
    CObjectID m_oidSelf;
    unsigned char m_pad0c[0x378];
    uint16_t m_nCombatStance;
    unsigned char m_pad386[0x1ee];
    CCombatState* m_pCombatState;
    unsigned char m_pad578[0x100];
    CEffectList m_Effects;
};

void CJECreature::SelectHitReactionAnimation(
    uint32_t nDamage,
    int nHitType,
    int nDirection,
    int nUnused,
    int* pOutReactionType,
    int* pOutAnimID)
{
    if (m_Effects.HasEffect(0x11) && nDamage == 0) {
        BOOL bSpecialStance = (m_nCombatStance == 0x4a);
        CObjectID oidFocus;
        if (g_pAppManager->m_oidFocusTarget != g_InvalidObjectID) {
            oidFocus = g_pAppManager->m_oidFocusTarget;
            if (m_oidSelf != oidFocus) {
                *pOutAnimID = bSpecialStance ? 0x4c : 0x49;
                *pOutReactionType = 0xd;
                return;
            }
        }
        *pOutAnimID = bSpecialStance ? 0x4b : 0x48;
        *pOutReactionType = 0xd;
        return;
    }

    BOOL bHeavyHit = 0;
    if ((nDamage / GetMaxHitPoints()) >= 0.2) {
        bHeavyHit = 1;
    }

    *pOutReactionType = 1;
    switch (nHitType) {
    case 0:
        *pOutAnimID = bHeavyHit ? 0x10 : 0x0e;
        break;
    case 2:
        *pOutAnimID = bHeavyHit ? 0x18 : 0x16;
        break;
    case 9:
        if (nDirection == 1) {
            *pOutAnimID = bHeavyHit ? 2 : 0;
        } else {
            *pOutAnimID = 0xc;
        }
        break;
    case 10:
        if (nDirection != 0) {
            *pOutAnimID = bHeavyHit ? 2 : 0;
        } else {
            *pOutAnimID = 0xa;
        }
        break;
    case 1:
        *pOutAnimID = bHeavyHit ? 0x14 : 0x12;
        break;
    case 3:
        *pOutAnimID = bHeavyHit ? 0x1c : 0x1a;
        break;
    case 4:
        *pOutAnimID = 0x9e;
        break;
    case 6:
        *pOutAnimID = 0x9e;
        break;
    case 8:
        if (nDirection != 0) {
            *pOutAnimID = bHeavyHit ? 6 : 4;
        } else {
            *pOutAnimID = 0xc;
        }
        break;
    case 5:
        *pOutAnimID = 0x9e;
        *pOutReactionType = 0;
        m_pCombatState->m_nReactionFlag = 0;
        break;
    case 7:
        *pOutAnimID = 0xa2;
        *pOutReactionType = 0;
        m_pCombatState->m_nReactionFlag = 0;
        break;
    default:
        *pOutAnimID = 0;
        break;
    }
}
