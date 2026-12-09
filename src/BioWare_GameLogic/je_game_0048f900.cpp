// Function: je_game_0048f900
// Address:  0x0048f900 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:10:31.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f900
/*
 * Notes:
 * CScriptCommands::ExecuteCommandRestoreCreature(int32_t nCommandId, int32_t nParameters) (0x0048f900, 235 bytes) implements a NWScript virtual machine command in BioWare_GameLogic.cpp that sets a creature's health and chi/focus fractions from optional percentage arguments and refreshes its vitality state.
 * 
 * Parameters & Key Offsets:
 * - nCommandId, nParameters (stack +0x4, +0x8, callee-cleaned via ret 0x8): standard VM command arguments; when nParameters == 3, two integer percentage parameters are popped in addition to the target object ID.
 * - g_pAppManager (0x0076c924): provides CVirtualMachine* m_pVirtualMachine (+0x9c) and CGameObjectArray* m_pObjectArray (+0xa0).
 * - CGameObject: vtable slot +0x40 (AsCreature) returns a CCreatureStats* (or null if the object is not a creature), with m_fHealthFraction at +0x58, m_fChiFraction at +0x5c, and RefreshVitality at 0x004f9c70.
 * 
 * Algorithm & Side Effects:
 * 1. Defaults nHealthPct and nChiPct to 100 and pops nObjectId via StackPopObject (0x00694ca0).
 * 2. If nParameters == 3, pops nHealthPct and nChiPct via StackPopInteger (0x006948f0). Any failed pop returns -100 (0xffffff9c).
 * 3. Resolves the target object via GetGameObject(CObjectId(nObjectId)) (0x00461950). If non-null and AsCreature() is non-null, updates m_fHealthFraction = nHealthPct * 0.01f (when nHealthPct > 0), updates m_fChiFraction = nChiPct * 0.01f (when nChiPct > 0), and invokes RefreshVitality(). Returns 0.
 * 
 * Codegen Notes:
 * Separate if-checks keep the -100 epilogue inline, assigning nHealthPct = 100 before nChiPct = 100 matches the [esp+0x8]/[esp+0xc] initialization order, and calling g_pAppManager->GetObjectArray() via an inline getter aligns the edx/eax register phase around the CObjectId temporary.
 */

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPopObject(uint32_t* pObjectId);
};

class CCreatureStats {
public:
    uint8_t m_pad00[0x58];
    float   m_fHealthFraction;
    float   m_fChiFraction;

    void RefreshVitality();
};

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual CCreatureStats* AsCreature();
};

class CGameObjectArray {
public:
    CGameObject* GetGameObject(const CObjectId& id);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine*  m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

class CScriptCommands {
public:
    int32_t ExecuteCommandRestoreCreature(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandRestoreCreature(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t nObjectId;
    int32_t nChiPct;
    int32_t nHealthPct;
    nHealthPct = 100;
    nChiPct = 100;

    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }
    if (nParameters == 3) {
        if (!pVM->StackPopInteger(&nHealthPct)) {
            return -100;
        }
        if (!pVM->StackPopInteger(&nChiPct)) {
            return -100;
        }
    }

    CGameObject* pObj = g_pAppManager->GetObjectArray()->GetGameObject(CObjectId(nObjectId));
    if (pObj != 0 && pObj->AsCreature() != 0) {
        if (nHealthPct > 0) {
            pObj->AsCreature()->m_fHealthFraction = (float)nHealthPct * 0.01f;
        }
        if (nChiPct > 0) {
            pObj->AsCreature()->m_fChiFraction = (float)nChiPct * 0.01f;
        }
        pObj->AsCreature()->RefreshVitality();
    }
    return 0;
}
