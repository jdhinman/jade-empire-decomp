// Function: je_crt_004afd90
// Address:  0x004afd90 (667 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:15:43.096Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004afd90
/*
 * Notes:
 * Subsystem & Role:
 * CAreaObject::SaveObjectListsToGFF (VA 0x004afd90, 667 bytes, __thiscall, 4 stack args, ret 0x10) serializes all static and dynamic objects of a given object type within the area into a GFF container struct containing "StaticList" and "DynamicList" sub-lists.
 * 
 * Parameters & Key Struct Layouts:
 * - Parameters: (CResGFF* pRes, CResStruct* pParentStruct, const char* szFieldName, uint32_t nObjType).
 * - CAreaObject (this in ECX): +0x08 (CObjectId, 4 bytes) m_oidSelf, encoding area ID (mask 0x07f80000 >> 19), extended flag (0x20000), local index (0x1ffff vs 0x3fff), and static flag (0x40000) via external constant masks/shifts.
 * - CAppManager (global pointer at 0x0076c924): +0xa0 (CObjectArray*) accessed through inline GetObjectArray().
 * - CResStruct (4 bytes, m_nId initialized to 0xffffffff) and CResList (8 bytes, both fields initialized to 0xffffffff).
 * - CGameObject: polymorphic virtual SaveToGFF(CResGFF*, CResStruct*) at vtable +0x50.
 * 
 * Algorithm & Side Effects:
 * 1. Adds a child struct (szFieldName) to pParentStruct via CResGFF::AddStruct (0x00652490) and creates "StaticList" and "DynamicList" lists via CResGFF::AddList (0x006523f0); returns 0 immediately if any creation fails.
 * 2. Iterates i = 0..GetObjectCount(areaId, nObjType, 1)-1 (0x00460630): appends an element struct to StaticList (0x00651140), constructs a CObjectId via SetFields (0x004237b0) using m_oidSelf.GetLocalIndex(), probes GetObject (0x00461950), sets the static bit if not found, fetches the object again, and calls SaveToGFF(pRes, &elemStruct). Returns 0 on any failure.
 * 3. Iterates i = 0..GetObjectCount(areaId, nObjType, 0)-1: appends an element struct to DynamicList, fetches the dynamic object via GetObjectByIndex (0x004601b0), and invokes SaveToGFF. Returns 1 on success.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2). Declaring staticList, dynamicList, then listStruct with separate early-return checks keeps the initial return-0 epilogue inline.
 * - MSVC overlays elemStruct and the loop-local CObjectId onto the dead pParentStruct and szFieldName parameter slots, keeping the local frame to 0x14 bytes.
 * - Calling GetObjectArray() inline schedules loading m_pObjectArray prior to the variable-shift GetAreaId() expression.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nAreaIdMask;
extern uint32_t g_nAreaIdShift;
extern uint32_t g_nStaticFlagMask;
extern uint32_t g_nExtendedFlagMask;
extern uint32_t g_nStandardIndexMask;
extern uint32_t g_nStandardIndexShift;
extern uint32_t g_nExtendedIndexMask;
extern uint32_t g_nExtendedIndexShift;

struct CObjectId {
    uint32_t m_nId;

    CObjectId() : m_nId(g_nInvalidObjectId) {}

    uint32_t GetAreaId() const {
        return (m_nId & g_nAreaIdMask) >> g_nAreaIdShift;
    }

    uint32_t GetLocalIndex() const {
        if (m_nId & g_nExtendedFlagMask) {
            return (m_nId & g_nExtendedIndexMask) >> g_nExtendedIndexShift;
        }
        return (m_nId & g_nStandardIndexMask) >> g_nStandardIndexShift;
    }

    void SetStaticFlag() {
        if (m_nId == g_nInvalidObjectId) {
            m_nId = 0;
        }
        m_nId |= g_nStaticFlagMask;
    }

    void SetFields(uint32_t nLocalIdx, uint32_t nObjType, uint32_t nListIdx, int a, int b, int c);
};

struct CResStruct {
    uint32_t m_nId;
    CResStruct() : m_nId(0xffffffffu) {}
};

struct CResList {
    uint32_t m_nId;
    uint32_t m_nIndex;
    CResList() : m_nId(0xffffffffu), m_nIndex(0xffffffffu) {}
};

struct CResGFF {
    int AddStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* szFieldName, uint32_t nType);
    int AddList(CResList* pOutList, CResStruct* pParentStruct, const char* szFieldName);
    int AddStructToList(CResStruct* pOutStruct, CResList* pList, uint32_t nType);
};

struct CGameObject {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual int SaveToGFF(CResGFF* pRes, CResStruct* pStruct); // +0x50
};

struct CObjectArray {
    uint32_t GetObjectCount(uint32_t nAreaId, uint32_t nObjType, int bStatic);
    CGameObject* GetObject(const CObjectId& oid);
    CGameObject* GetObjectByIndex(uint32_t nLocalIdx, uint32_t nObjType, uint32_t nIndex, int bStatic);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CObjectArray* m_pObjectArray;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;

struct CAreaObject {
    unsigned char m_pad00[0x08];
    CObjectId m_oidSelf;

    int SaveObjectListsToGFF(CResGFF* pRes, CResStruct* pParentStruct, const char* szFieldName, uint32_t nObjType);
};

int CAreaObject::SaveObjectListsToGFF(CResGFF* pRes, CResStruct* pParentStruct, const char* szFieldName, uint32_t nObjType) {
    CResList staticList;
    CResList dynamicList;
    CResStruct listStruct;

    if (!pRes->AddStruct(&listStruct, pParentStruct, szFieldName, 0)) {
        return 0;
    }
    if (!pRes->AddList(&staticList, &listStruct, "StaticList")) {
        return 0;
    }
    if (!pRes->AddList(&dynamicList, &listStruct, "DynamicList")) {
        return 0;
    }

    CResStruct elemStruct;
    for (uint32_t i = 0; i < g_pAppManager->GetObjectArray()->GetObjectCount(m_oidSelf.GetAreaId(), nObjType, 1); i++) {
        if (!pRes->AddStructToList(&elemStruct, &staticList, 0)) {
            return 0;
        }

        CObjectId oid;
        oid.SetFields(m_oidSelf.GetLocalIndex(), nObjType, i, 0, 1, 1);
        if (!g_pAppManager->GetObjectArray()->GetObject(oid)) {
            oid.SetStaticFlag();
        }

        CGameObject* pObj = g_pAppManager->GetObjectArray()->GetObject(oid);
        if (!pObj) {
            return 0;
        }
        if (!pObj->SaveToGFF(pRes, &elemStruct)) {
            return 0;
        }
    }

    for (uint32_t i = 0; i < g_pAppManager->GetObjectArray()->GetObjectCount(m_oidSelf.GetAreaId(), nObjType, 0); i++) {
        if (!pRes->AddStructToList(&elemStruct, &dynamicList, 0)) {
            return 0;
        }

        CGameObject* pObj = g_pAppManager->GetObjectArray()->GetObjectByIndex(m_oidSelf.GetLocalIndex(), nObjType, i, 0);
        if (!pObj) {
            return 0;
        }
        if (!pObj->SaveToGFF(pRes, &elemStruct)) {
            return 0;
        }
    }

    return 1;
}
