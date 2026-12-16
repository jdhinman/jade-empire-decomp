// Function: je_crt_004caad0
// Address:  0x004caad0 (536 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:38:52.533Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004caad0
/*
 * Notes:
 * CCreature::AcquireItem(int32_t nItemId, int32_t nCount, int32_t bSilent) (VA 0x004caad0, 536 bytes, Engine_Runtime_CRT.cpp / Creature & Inventory subsystem) grants an item stack to a creature's inventory and, when the recipient is a player creature, applies up to two passive item effects defined in the 2DA tables. Calling convention: __thiscall (`this` in ECX -> ESI, saved at [esp+0x08]; 3 stack arguments nItemId [esp+0x48], nCount [esp+0x4c], bSilent [esp+0x50]; callee pops 0xc bytes via `ret 0xc`; 0x34-byte local frame plus 12-byte MSVC /EHsc SEH record, epilogue `add esp, 0x40; ret 0xc`). Caller: je_crt_004cd630. Struct layouts: CCreature vtable+0x28 AsPlayer(), vtable+0x78 GetInventory() (0-arg virtual returning CGameObject_Inventory*), +0x08 uint32_t m_nObjectId; C2DAManager +0x00 C2DAList* m_pList (m_nCount +0x04, m_pTables +0x0c); CAppManager +0xa0 CEffectFactory* m_pEffectFactory; CGameEffect +0x0a uint16_t m_wSubTypeFlags (low 3 bits masked with 0xfff8 and OR'd with g_wEffectSubType). Callees: CExoString ctor/dtor (0x00653480 / 0x005a1a50), CExoDebug::Assert (0x006531f0, exobase.h line 0x72b), C2DA::GetIntEntry (0x00658500), C2DAList::Get2DA (0x0065e030, table 0xb0), CEffectFactory::CreateEffect (0x00424c30), CGameEffect::SetCreator (0x0050fe80), CCreature::ApplyEffect (0x004c4eb0), and CGameObject_Inventory::AddItem (0x004e2370, 3 stack args). Edge cases/invariants: non-player creatures skip passive 2DA lookups entirely; each effect slot is applied only when its 2DA effect ID > 0 (failed GetIntEntry lookups default to 0 via branchless neg/sbb/and). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: modeling vtable+0x78 as 0-arg virtual GetInventory() chained into 3-arg CGameObject_Inventory::AddItem(nItemId, nCount, bSilent) naturally causes MSVC to load all three arguments (ecx/edx/eax), push ecx and edx, load vptr into edx (`mov edx, [esi]`), push eax, invoke `call [edx+0x78]`, and forward `eax` in `ecx` to `AddItem` for a 100% byte-for-byte match across all 536 bytes.
 */

#include "je_common.h"

struct CExoString12 {
    uint32_t m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocId;
    CExoString12();
    ~CExoString12();
};

struct CExoString16 : CExoString12 {
    uint32_t m_nExtra;
};

struct CExoDebug {
    void Assert(int32_t nLine, const char *szFile, const char *szMessage);
};

struct CExoBase {
    uint32_t m_pad00;
    uint32_t m_pad04;
    CExoDebug *m_pDebug;
};

struct C2DA {
    int32_t GetIntEntry(int32_t nRow, int32_t nCol, int32_t &nOutVal);
    inline int32_t GetIntOrZero(int32_t nRow, int32_t nCol) {
        int32_t nVal;
        return GetIntEntry(nRow, nCol, nVal) ? nVal : 0;
    }
};

struct C2DAList {
    uint32_t m_pad00;
    int32_t m_nCount;
    uint32_t m_pad08;
    C2DA **m_pTables;
    C2DA *Get2DA(int32_t nTableId);
    inline C2DA *GetAt(int32_t nIndex) {
        if (m_nCount <= nIndex) {
            extern CExoBase *g_pExoBase;
            extern const char g_szExoBasePath[];
            g_pExoBase->m_pDebug->Assert(0x72b, g_szExoBasePath, 0);
        }
        return m_pTables[nIndex];
    }
};

struct C2DAManager {
    C2DAList *m_pList;
};

struct CGameEffect {
    uint8_t m_pad00[0x0a];
    uint16_t m_wSubTypeFlags;
    void SetCreator(uint32_t &nCreatorId);
};

struct CEffectFactory {
    CGameEffect *CreateEffect(int32_t nEffectType, int32_t nParam);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CEffectFactory *m_pEffectFactory;
};

struct CGameObject_Inventory {
    void AddItem(int32_t nItemId, int32_t nCount, int32_t bSilent);
};

extern C2DAManager *g_p2DAManager;
extern CExoBase *g_pExoBase;
extern const char g_szExoBasePath[];
extern CAppManager *g_pAppManager;
extern uint16_t g_wEffectSubType;

struct CCreature {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual int32_t AsPlayer();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual CGameObject_Inventory *GetInventory();

    uint32_t m_pad04;
    uint32_t m_nObjectId;

    void ApplyEffect(CGameEffect *pEffect, int32_t nArgA, int32_t nArgB);
    void AcquireItem(int32_t nItemId, int32_t nCount, int32_t bSilent);
};

void CCreature::AcquireItem(int32_t nItemId, int32_t nCount, int32_t bSilent) {
    CExoString12 sTemp1;
    CExoString12 sTemp2;
    CExoString16 sTemp3;

    if (AsPlayer()) {
        int32_t nEffectRow;
        g_p2DAManager->m_pList->GetAt(0xc)->GetIntEntry(nItemId, 2, nEffectRow);

        C2DA *pEffectTable = g_p2DAManager->m_pList->Get2DA(0xb0);
        int32_t nEff1 = pEffectTable->GetIntOrZero(nEffectRow, 1);
        int32_t nParam1 = pEffectTable->GetIntOrZero(nEffectRow, 2);
        int32_t nEff2 = pEffectTable->GetIntOrZero(nEffectRow, 3);
        int32_t nParam2 = pEffectTable->GetIntOrZero(nEffectRow, 4);

        if (nEff1 > 0) {
            CGameEffect *pEffect = g_pAppManager->m_pEffectFactory->CreateEffect(nEff1, nParam1);
            pEffect->SetCreator(m_nObjectId);
            pEffect->m_wSubTypeFlags = (uint16_t)((pEffect->m_wSubTypeFlags & 0xfff8) | g_wEffectSubType);
            ApplyEffect(pEffect, 0, 0);
        }
        if (nEff2 > 0) {
            CGameEffect *pEffect = g_pAppManager->m_pEffectFactory->CreateEffect(nEff2, nParam2);
            pEffect->SetCreator(m_nObjectId);
            pEffect->m_wSubTypeFlags = (uint16_t)((pEffect->m_wSubTypeFlags & 0xfff8) | g_wEffectSubType);
            ApplyEffect(pEffect, 0, 0);
        }
    }

    GetInventory()->AddItem(nItemId, nCount, bSilent);
}
