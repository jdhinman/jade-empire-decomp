// Function: je_anim_004a8410
// Address:  0x004a8410 (1136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:13:30.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8410
/*
 * Notes:
 * Subsystem & Purpose: CArtPlaceable::Save(CResGFF* pResGFF, CResStruct* pResStruct) (VA 0x004a8410, 1136 bytes, Animation_Skeleton.cpp / BioWare placeable serialization) serializes a CArtPlaceable game object (derived from CGameObject) into a BioWare GFF save structure, skipping fields that still hold their default values to keep save-game payloads compact. Calling Convention & Registers: __thiscall (this in ECX, preserved in ESI; stack args pResGFF preserved in EBP and pResStruct in EDI; returns int boolean 0/1 in EAX; callee-cleanup ret 0x8; 0x1c-byte local frame plus /EHsc SEH frame for the temporary CExoLocString comparison). Struct Layouts & Callees: Calls CGameObject::Save (je_game_004d8840) first, then invokes CResGFF writers (WriteFieldCResRef 0x00652760, WriteFieldCExoLocString 0x006528c0, WriteFieldDWORD 0x00652600, WriteFieldBYTE 0x00652510, WriteFieldINT 0x00652650, WriteFieldBlob) across CArtPlaceable fields: m_nCurrentState (+0x28c), m_oidOwner (+0x3c4), m_pModel (+0x3cc, containing CAnimStateTable at +0xa0 and m_nDefaultKey at +0xc4), m_resConversation (+0x3d0), m_resTemplate (+0x3fc), m_resAppearance (+0x40c), four script/event object IDs (+0x41c..+0x428 compared against global invalid-ID defaults), m_bLocked (+0x42c), m_nAppearanceId (+0x430), m_nFactionId (+0x434), m_nHitPoints (+0x438), m_nAnimationState (+0x43c), m_sLocalizedName (+0x440), embedded CPlaceableInventory m_inventory (+0x458), m_bUseable (+0x46c), m_bPlot (+0x470), m_aScriptData (+0x480, 0x68-byte blob), m_sDescription (+0x4e8), m_bStatic (+0x500), m_bActive (+0x508), and m_nTrapType (+0x510). Edge Cases & Invariants: If virtual HasActiveModel() (vtable +0x94) returns non-zero and m_pModel->m_nDefaultKey != 0xffffffff, resolves the final active animation state via PrepareState/IsStateValid/GetNextState (je_game_00474930/00474ba0/00474950), bounding iterations by m_stateTable.m_nCount and asserting via g_pExoBase->m_pDebug->Assert (line 0x153) on cycle/overflow; m_sDescription is only written when non-empty (not equal to a default-constructed CExoLocString); finishes by calling m_inventory.Save(pResGFF, pResStruct) only if all prior writes succeeded. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen: Modeling BioWare's default-skipping GFF writers (WriteFieldBYTEIf, WriteFieldDWORDIf, WriteFieldINTIf) and CExoLocString's default constructor with __forceinline reproduces both the byte-argument spill/reload through [esp+0x40] on conditional WriteFieldBYTE calls and the constant-1 register allocation in EBX around the temporary CExoLocString comparison, achieving a 100% full-TU byte-identical match.
 */

#include "je_common.h"

struct CResStruct;

struct CExoLocStringList {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    CExoLocStringList() throw();
};

struct CExoLocString {
    CExoLocStringList m_list;
    int32_t m_nStrRef;
    int32_t m_nFlags;

    __forceinline CExoLocString() : m_nStrRef(-1), m_nFlags(1) {}
    ~CExoLocString();
    int operator==(const CExoLocString& other);
};

struct CResGFF {
    int WriteFieldCResRef(CResStruct* pStruct, const CResRef* pVal, const char* szTag);
    int WriteFieldCExoLocString(CResStruct* pStruct, const CExoLocString* pVal, const char* szTag);
    int WriteFieldDWORD(CResStruct* pStruct, uint32_t nVal, const char* szTag);
    int WriteFieldBYTE(CResStruct* pStruct, uint8_t nVal, const char* szTag);
    int WriteFieldINT(CResStruct* pStruct, int32_t nVal, const char* szTag);
    int WriteFieldBlob(CResStruct* pStruct, const void* pVal, const char* szTag);

    __forceinline int WriteFieldBYTEIf(CResStruct* pStruct, uint8_t nVal, const char* szTag, uint8_t nDefault) {
        if (nVal != nDefault) {
            return WriteFieldBYTE(pStruct, nVal, szTag);
        }
        return 1;
    }
    __forceinline int WriteFieldDWORDIf(CResStruct* pStruct, uint32_t nVal, const char* szTag, uint32_t nDefault) {
        if (nVal != nDefault) {
            return WriteFieldDWORD(pStruct, nVal, szTag);
        }
        return 1;
    }
    __forceinline int WriteFieldINTIf(CResStruct* pStruct, int32_t nVal, const char* szTag, int32_t nDefault) {
        if (nVal != nDefault) {
            return WriteFieldINT(pStruct, nVal, szTag);
        }
        return 1;
    }
};

struct CAnimStateTable {
    uint32_t m_nPad0;
    int32_t m_nCount;
    void PrepareState(uint32_t nStateId);
    bool IsStateValid(uint32_t nStateId);
    uint32_t GetNextState(uint32_t nKey);
};

struct CPlaceableModel {
    uint8_t m_pad0[0xa0];
    CAnimStateTable m_stateTable;
    uint8_t m_padA8[0x1c];
    uint32_t m_nDefaultKey;
};

struct CExoDebug {
    void Assert(int line, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad0[0x8];
    CExoDebug* m_pDebug;
};

struct CPlaceableInventory {
    uint8_t m_data[0x14];
    int Save(CResGFF* pResGFF, CResStruct* pResStruct);
};

extern uint32_t g_nDef41c;
extern uint32_t g_nDef420;
extern uint32_t g_nDef424;
extern uint32_t g_nDef428;
extern uint32_t g_nDef3c4;
extern CExoBase* g_pExoBase;

struct CGameObject {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6c();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7c();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8c();
    virtual void vf90();
    virtual int HasActiveModel();

    int Save(CResGFF* pResGFF, CResStruct* pResStruct);
};

struct CArtPlaceable : public CGameObject {
    uint8_t m_pad004[0x288];
    uint32_t m_nCurrentState;        // 0x28c
    uint8_t m_pad290[0x134];
    uint32_t m_oidOwner;             // 0x3c4
    uint32_t m_nPad3c8;              // 0x3c8
    CPlaceableModel* m_pModel;       // 0x3cc
    CResRef m_resConversation;       // 0x3d0
    uint8_t m_pad3e0[0x1c];
    CResRef m_resTemplate;           // 0x3fc
    CResRef m_resAppearance;         // 0x40c
    uint32_t m_oidOnUsed;            // 0x41c
    uint32_t m_oidOnClosed;          // 0x420
    uint32_t m_oidOnDamaged;         // 0x424
    uint32_t m_oidOnDeath;           // 0x428
    uint8_t m_bLocked;               // 0x42c
    uint8_t m_pad42d[3];
    uint32_t m_nAppearanceId;        // 0x430
    uint32_t m_nFactionId;           // 0x434
    int32_t m_nHitPoints;            // 0x438
    int32_t m_nAnimationState;       // 0x43c
    CExoLocString m_sLocalizedName;  // 0x440
    uint32_t m_pad454;               // 0x454
    CPlaceableInventory m_inventory; // 0x458
    uint8_t m_bUseable;              // 0x46c
    uint8_t m_pad46d[3];
    uint8_t m_bPlot;                 // 0x470
    uint8_t m_pad471[0xf];
    uint8_t m_aScriptData[0x68];     // 0x480
    CExoLocString m_sDescription;    // 0x4e8
    uint32_t m_pad4fc;               // 0x4fc
    uint8_t m_bStatic;               // 0x500
    uint8_t m_pad501[7];
    uint8_t m_bActive;               // 0x508
    uint8_t m_pad509[7];
    int32_t m_nTrapType;             // 0x510

    int Save(CResGFF* pResGFF, CResStruct* pResStruct);
};

int CArtPlaceable::Save(CResGFF* pResGFF, CResStruct* pResStruct) {
    int bSuccess =
        CGameObject::Save(pResGFF, pResStruct) &&
        pResGFF->WriteFieldCResRef(pResStruct, &m_resTemplate, "Tag1") &&
        pResGFF->WriteFieldCResRef(pResStruct, &m_resAppearance, "Tag2") &&
        pResGFF->WriteFieldCExoLocString(pResStruct, &m_sLocalizedName, "Tag3") &&
        pResGFF->WriteFieldDWORDIf(pResStruct, m_oidOnUsed, "Tag4", g_nDef41c) &&
        pResGFF->WriteFieldDWORDIf(pResStruct, m_oidOnClosed, "Tag5", g_nDef420) &&
        pResGFF->WriteFieldDWORDIf(pResStruct, m_oidOnDamaged, "Tag6", g_nDef424) &&
        pResGFF->WriteFieldDWORDIf(pResStruct, m_oidOnDeath, "Tag7", g_nDef428) &&
        pResGFF->WriteFieldBYTEIf(pResStruct, m_bPlot, "Tag8", 0) &&
        pResGFF->WriteFieldBYTEIf(pResStruct, m_bLocked, "Tag9", 0) &&
        pResGFF->WriteFieldDWORDIf(pResStruct, m_oidOwner, "Tag10", g_nDef3c4) &&
        pResGFF->WriteFieldDWORDIf(pResStruct, m_nAppearanceId, "Tag11", 0) &&
        pResGFF->WriteFieldDWORD(pResStruct, m_nFactionId, "Tag12") &&
        pResGFF->WriteFieldCResRef(pResStruct, &m_resConversation, "Tag13") &&
        pResGFF->WriteFieldBYTEIf(pResStruct, m_bUseable, "Tag14", 0) &&
        pResGFF->WriteFieldINT(pResStruct, m_nHitPoints, "Tag15") &&
        pResGFF->WriteFieldBYTEIf(pResStruct, m_bActive, "Tag16", 1);

    uint32_t nState = m_nCurrentState;
    if (HasActiveModel()) {
        uint32_t nKey = m_pModel->m_nDefaultKey;
        if (nKey != 0xffffffff) {
            int nIter = 0;
            m_pModel->m_stateTable.PrepareState(nState);
            while (m_pModel->m_stateTable.IsStateValid(nState) && nIter < m_pModel->m_stateTable.m_nCount) {
                nState = m_pModel->m_stateTable.GetNextState(nKey);
                nIter++;
            }
            if (nIter >= m_pModel->m_stateTable.m_nCount) {
                g_pExoBase->m_pDebug->Assert(0x153, "cartplaceable.cpp", "Loop exceeded count");
            }
        }
    }

    bSuccess = bSuccess &&
        pResGFF->WriteFieldINTIf(pResStruct, (int32_t)nState, "Tag17", 0) &&
        pResGFF->WriteFieldINT(pResStruct, m_nTrapType, "Tag18") &&
        pResGFF->WriteFieldINTIf(pResStruct, m_nAnimationState, "Tag19", 1) &&
        pResGFF->WriteFieldBYTEIf(pResStruct, m_bStatic, "Tag20", 1) &&
        pResGFF->WriteFieldBlob(pResStruct, &m_aScriptData, "Tag21") &&
        ((m_sDescription == CExoLocString()) || pResGFF->WriteFieldCExoLocString(pResStruct, &m_sDescription, "Tag22"));

    if (bSuccess && m_inventory.Save(pResGFF, pResStruct)) {
        return 1;
    }
    return 0;
}
