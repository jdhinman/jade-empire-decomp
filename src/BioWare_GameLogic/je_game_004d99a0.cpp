// Function: je_game_004d99a0
// Address:  0x004d99a0 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:24:56.833Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d99a0
/*
 * Notes:
 * Subsystem & Purpose: CGameObject_AI::AIActionTakeItem (VA 0x004d99a0, 260 bytes, 77 instructions, BioWare_GameLogic.cpp / BioWare AI action queue execution) executes the TakeItem AI action node, transferring one unit of a named item template from a source game object's inventory to the owning actor's inventory and returning action status 2 (complete) on success or 3 (failed) if parameters are missing or the source object cannot be resolved.
 * 
 * Calling Convention & Registers: Standard MSVC __thiscall taking CGameObject_AI* this in ECX (saved in EBX) and CAIActionNode* pNode at [esp+0x4] (callee-cleaned via ret 0x4). Allocates an EH-guarded 0x0c-byte local frame for CExoString sItemTag (unwind state 0) plus the SEH registration record (fs:0x0). Preserves pSource in ESI and the 16-bit item template ID in EDI; returns int32_t in EAX.
 * 
 * Struct Layouts & Callees:
 * - CGameObject_AI: CGameObject* m_pOwner at +0x00 (vtable slot 30 / +0x78 is virtual CInventory* GetInventory()).
 * - CAIActionNode: CExoString* m_psItemTag at +0x34, uint32_t m_oidSource at +0x38, uint16_t m_wNumParameters at +0x66.
 * - CAppManager (g_pAppManager): CClientExoApp* m_pClient at +0xa0 (GetObjectByID at 0x00461950).
 * - Callees: CExoString ctor/assign/dtor (0x00653480, 0x00653700, 0x005a1a50), LogError (0x00654070), LookupItemTemplateId (0x004e1de0, returning uint16_t), CInventory::RemoveItemUses (0x004e1c40, taking uint16_t, unsigned char), and CInventory::AddItemCount (0x004e2370, taking uint16_t, unsigned char, int32_t).
 * 
 * Edge Cases & MSVC .NET 2003 Codegen: Logs an error and returns 3 if m_wNumParameters < 2; returns 3 without modifying inventories if GetObjectByID returns NULL. Under cl.exe 13.10 (/O2 /EHsc), using the authentic uint16_t return type on LookupItemTemplateId and (uint16_t, unsigned char) parameter types on RemoveItemUses/AddItemCount resolves the list-scheduler tie after LookupItemTemplateId so mov edi, eax schedules strictly after push 0x1; mov ecx, esi (L51..L53), matching all 77/77 instructions (260/260 bytes, stack_delta=0).
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CExoBase {
    char m_pad0[0x8];
    void* m_pDebug;
    void* GetDebug() { return m_pDebug; }
};

extern CExoBase* g_pExoBase;
void __cdecl LogError(void* pDebug, const char* szMsg, ...);
uint16_t __cdecl LookupItemTemplateId(CExoString* psItemTag);

struct CInventory {
    void RemoveItemUses(uint16_t nItemId, unsigned char nCount);
    void AddItemCount(uint16_t nItemId, unsigned char nCount, int32_t bSilent);
};

struct CGameObject {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74();
    virtual CInventory* GetInventory();
};

struct CClientExoApp {
    CGameObject* GetObjectByID(const uint32_t& rID);
};

struct CAppManager {
    char m_pad0[0xa0];
    CClientExoApp* m_pClient;
    CClientExoApp* GetClient() { return m_pClient; }
};

extern CAppManager* g_pAppManager;

struct CAIActionNode {
    char m_pad0[0x34];
    CExoString* m_psItemTag;
    uint32_t m_oidSource;
    char m_pad3C[0x66 - 0x3c];
    uint16_t m_wNumParameters;

    uint32_t GetSourceId() { return m_oidSource; }
};

struct CGameObject_AI {
    CGameObject* m_pOwner;

    int32_t AIActionTakeItem(CAIActionNode* pNode);
};

int32_t CGameObject_AI::AIActionTakeItem(CAIActionNode* pNode) {
    CExoString sItemTag;
    if (pNode->m_wNumParameters < 2) {
        LogError(g_pExoBase->GetDebug(), "err");
        return 3;
    }
    sItemTag = *pNode->m_psItemTag;
    CGameObject* pSource = g_pAppManager->GetClient()->GetObjectByID(pNode->GetSourceId());
    if (pSource != 0) {
        uint16_t nItemId = LookupItemTemplateId(&sItemTag);
        pSource->GetInventory()->RemoveItemUses(nItemId, 1);
        m_pOwner->GetInventory()->AddItemCount(nItemId, 1, 0);
        return 2;
    }
    return 3;
}
