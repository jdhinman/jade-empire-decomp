// Function: je_crt_004be030
// Address:  0x004be030 (813 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:28:25.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004be030
/*
 * Notes:
 * CCreature::SetCombatStateFlag (813 bytes) enables or clears a combat/status state flag on a creature, managing status UI icons, combat-dirty invalidation, and Focus Mode (flag 0x12) audio, HUD overlay, and shader toggles.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CCreature*`): holds `CCombatInfo* m_pCombatInfo` (`+0x620`, dirty flag at `+0xE0`), `CCombatFlagList m_flagList` (`+0x678`), `int m_nField684` (`+0x684`, icon display toggle), and virtual `GetVisualController()` at vtable `+0xCC` (returning `CVisualController*` with virtual `GetEffect(int)` at `+0x0C`).
 * - `nFlagId` (`uint16_t`): combat state flag identifier (e.g. `5` = status with TalkTable label `0x5212` / icon `0x12`, `0x12` = Focus Mode slow-motion).
 * - `bEnable` (`int`): non-zero to add/enable the flag, zero to remove/clear it.
 * - `nSourceId` (`int`): optional source identifier (`-1` when sourceless).
 * - `nUnused` (`int`): unused 4th stack parameter (`ret 0x10`).
 * 
 * Algorithm & Side Effects:
 * 1. Sets `bHasSource = (nSourceId != -1)`.
 * 2. When `bEnable != 0`: if the flag is absent (or `bHasSource` and absent from that source), for `nFlagId == 5` fetches TalkTable string `0x5212` via `CTlkTable::GetStringUncached` into a 16-byte `CTlkString`, copies it to `CExoString`, and if `m_nField684 != 0` registers icon `0x12` through a stack `CStatusIconHelper`. Appends the entry via `m_flagList.AddFlag(...)` and marks `m_pCombatInfo->m_nFieldE0 = 1` unless `nFlagId` is in `{6, 0x11, 0x18, 0x2C}`.
 * 3. When `bEnable == 0`: if `m_flagList.FindFlag(nFlagId)` exists with a valid icon handle (`!= -1`), removes the status icon via `CStatusIconHelper::RemoveStatusIcon(handle, g_oidInvalid)`, then removes the flag either by source or globally.
 * 4. For `nFlagId == 0x12` (Focus Mode): toggles HUD overlay `0x4F` (respecting `m_pClient->m_nField1A0 <= 1` when enabling), sets or clears `g_pAudioSystem` Focus filter (`1.0f`), toggles visual effects `0xFF` and `0xFE`, and notifies `g_pAppManager->OnFocusStateChanged()`.
 * 
 * Compiler Codegen Notes:
 * - 4 SEH unwind states (`0..3`) under MSVC 7.1 `/O2 /EHsc`; dead-parameter coalescing reuses `nFlagId`'s stack slot (`ebp+0x04`) for the 4-byte `CStatusIconHelper` temporary with virtual destructor.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const CExoString& other);
    ~CExoString();
};

struct CTlkString : public CExoString {
    int m_nStrRef;

    CTlkString() {}
    ~CTlkString() {}
};

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

extern CObjectId g_oidInvalid;

struct CCreature;

struct CStatusIconHelper {
    virtual ~CStatusIconHelper() {}
    int AddStatusIcon(CCreature* pCreature, int nIconId, int nStrRef);
    void RemoveStatusIcon(int nHandle, CObjectId oidTarget);
};

struct CCombatFlagEntry {
    uint16_t m_nFlagId;
    uint16_t m_pad02;
    int m_nIconHandle;
    int m_nSourceId;
};

struct CCombatFlagList {
    CCombatFlagEntry* FindFlag(uint16_t nFlagId);
    int HasFlag(uint16_t nFlagId);
    int HasFlagFromSource(uint16_t nFlagId, int nSourceId);
    void AddFlag(uint16_t nFlagId, int nIconHandle, int nSourceId, int nP4);
    void RemoveFlag(uint16_t nFlagId, int nP2, int nP3);
    void RemoveFlagFromSource(uint16_t nFlagId, int nSourceId, int nP3, int nP4);
};

struct CTlkTable {
    int m_pad00[3];
    unsigned char m_bFlag0C;

    void GetString(int nStrRef, CTlkString* pOut, int nP3, int nP4);
    void GetStringUncached(int nStrRef, CTlkString* pOut, int nP3, int nP4) {
        m_bFlag0C = 0;
        GetString(nStrRef, pOut, nP3, nP4);
    }
};

struct CErrorSystem {
    int m_pad00[4];
    CTlkTable* m_pTlkTable;
};

struct CCombatInfo {
    int m_pad00[56]; // 0x00..0xDF
    int m_nFieldE0;  // 0xE0
};

struct CClientExoApp {
    int m_pad00[104]; // 0x000..0x19F
    int m_nField1A0;  // 0x1A0
};

struct CUIScreenMgr {
    void ShowOverlay(int nId, int nP2);
    void HideOverlay(int nId);
};

struct CAppManager {
    int m_pad00[40];            // 0x00..0x9F
    CClientExoApp* m_pClient;   // 0xA0
    int m_padA4[4];             // 0xA4..0xB3
    CUIScreenMgr* m_pScreenMgr; // 0xB4

    void OnFocusStateChanged();
};

struct CAudioSystem {
    void SetFocusFilter(float fStrength, int nP2, int nP3);
    void ClearFocusFilter(int nP1, int nP2);
};

struct CVisualEffect {
    void SetEnabled(int bEnabled);
};

struct CVisualController {
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual CVisualEffect* GetEffect(int nEffectId); // 0x0C
};

extern CErrorSystem* g_pErrorSystem;
extern CAppManager* g_pAppManager;
extern CAudioSystem* g_pAudioSystem;

struct CCreature {
    int m_pad00[391];            // 0x004..0x61F (vptr at 0x000)
    CCombatInfo* m_pCombatInfo;  // 0x620
    int m_pad624[21];            // 0x624..0x677
    CCombatFlagList m_flagList;  // 0x678
    int m_pad67C[2];             // 0x67C..0x683
    int m_nField684;             // 0x684

    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4C();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5C();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6C();
    virtual void VSlot70();
    virtual void VSlot74();
    virtual void VSlot78();
    virtual void VSlot7C();
    virtual void VSlot80();
    virtual void VSlot84();
    virtual void VSlot88();
    virtual void VSlot8C();
    virtual void VSlot90();
    virtual void VSlot94();
    virtual void VSlot98();
    virtual void VSlot9C();
    virtual void VSlotA0();
    virtual void VSlotA4();
    virtual void VSlotA8();
    virtual void VSlotAC();
    virtual void VSlotB0();
    virtual void VSlotB4();
    virtual void VSlotB8();
    virtual void VSlotBC();
    virtual void VSlotC0();
    virtual void VSlotC4();
    virtual void VSlotC8();
    virtual CVisualController* GetVisualController(); // 0xCC

    void SetCombatStateFlag(uint16_t nFlagId, int bEnable, int nSourceId, int nUnused);
};

void CCreature::SetCombatStateFlag(uint16_t nFlagId, int bEnable, int nSourceId, int nUnused)
{
    int nIconHandle = -1;
    int bHasSource = 0;
    if (nSourceId != -1) {
        bHasSource = 1;
    }

    if (bEnable) {
        if (!m_flagList.HasFlag(nFlagId) || (bHasSource && !m_flagList.HasFlagFromSource(nFlagId, nSourceId))) {
            if (nFlagId == 5) {
                CTlkString sLabel;
                g_pErrorSystem->m_pTlkTable->GetStringUncached(0x5212, &sLabel, 0, 1);
                CExoString sCopy(sLabel);
                if (m_nField684) {
                    CStatusIconHelper helper;
                    nIconHandle = helper.AddStatusIcon(this, 0x12, 0x5212);
                }
            }
            m_flagList.AddFlag(nFlagId, nIconHandle, nSourceId, 0);
            if (nFlagId != 6 && nFlagId != 0x2c && nFlagId != 0x11 && nFlagId != 0x18) {
                m_pCombatInfo->m_nFieldE0 = 1;
            }
        }
    } else {
        if (m_flagList.FindFlag(nFlagId)) {
            int nExistingHandle = m_flagList.FindFlag(nFlagId)->m_nIconHandle;
            if (nExistingHandle != -1) {
                CStatusIconHelper helper;
                helper.RemoveStatusIcon(nExistingHandle, g_oidInvalid);
            }
        }
        if (bHasSource) {
            m_flagList.RemoveFlagFromSource(nFlagId, nSourceId, 0, 0);
        } else {
            m_flagList.RemoveFlag(nFlagId, 0, 1);
        }
    }

    if (nFlagId == 0x12) {
        if (bEnable) {
            if (g_pAppManager->m_pClient->m_nField1A0 <= 1) {
                g_pAppManager->m_pScreenMgr->ShowOverlay(0x4f, 0);
            }
            g_pAudioSystem->SetFocusFilter(1.0f, 1, 0);
            if (GetVisualController()->GetEffect(0xff)) {
                GetVisualController()->GetEffect(0xff)->SetEnabled(1);
            }
            if (GetVisualController()->GetEffect(0xfe)) {
                GetVisualController()->GetEffect(0xfe)->SetEnabled(1);
            }
        } else {
            g_pAppManager->m_pScreenMgr->HideOverlay(0x4f);
            g_pAudioSystem->ClearFocusFilter(1, 0);
            if (GetVisualController()->GetEffect(0xff)) {
                GetVisualController()->GetEffect(0xff)->SetEnabled(0);
            }
            if (GetVisualController()->GetEffect(0xfe)) {
                GetVisualController()->GetEffect(0xfe)->SetEnabled(0);
            }
        }
        g_pAppManager->OnFocusStateChanged();
    }
}
