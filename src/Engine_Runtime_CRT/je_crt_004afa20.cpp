// Function: je_crt_004afa20
// Address:  0x004afa20 (878 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:41:18.658Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004afa20
/*
 * Notes:
 * CArea::LoadObjectListFromGff (VA 0x004afa20, 878 bytes, Engine_Runtime_CRT.cpp) loads a typed category of static and dynamic area objects from a GFF container struct into the active Jade Empire area.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CArea*` holding `m_oidArea` (+0x08, 32-bit packed `CAurObjectId`) and `m_resAreaTag` (+0x20, `CResRef`).
 * - `pGff` (`CGffFile*`, stack +0x04), `pParentStruct` (`CGffStruct*`, +0x08), `pszFieldName` (`const char*`, +0x0c), and `nObjectType` (`uint32_t`, +0x10).
 * - `CAurObjectId` bitfield layout: type (`0xf8000000 >> 27`), area (`0x07f80000 >> 19`), loaded flag (`0x00040000`), static flag (`0x00020000`), dynamic sub-ID (`0x0001c000 >> 14`), static index (`0x0001ffff`), and dynamic index (`0x00003fff`).
 * 
 * Algorithm & Side Effects:
 * 1. Looks up the named sub-struct `listStruct` in `pParentStruct`, then reads both `"StaticList"` and `"DynamicList"` GFF lists; returns 0 if any lookup fails.
 * 2. Reads static and dynamic entry counts and pre-allocates object slots in `g_pApp->m_pWorld->AllocateAreaObjects(m_oidArea.GetAreaIndex(), nObjectType, nStaticCount, nDynamicCount)`.
 * 3. For each static object `i < nStaticCount`, reads the list element, builds a packed static `CAurObjectId` via `SetAll(areaIdx, nObjectType, i, 0, 1, 1)`, retrieves the `CGameObject*`, binds its ID (`SetObjectId`), and loads it via `LoadFromGff` (returning 0 on failure).
 * 4. Clamps `nDynamicCount` against `GetAreaObjectCount(m_oidArea.GetObjectIndex(), nObjectType, 0)`.
 * 5. For each dynamic object `i < nDynamicCount`, reads the list element, constructs the dynamic `CAurObjectId` step-by-step (`SetAreaIndex`, `SetObjectType`, `SetIndex`, `SetLoaded(false)`, `SetStatic(false)`, `SetDynSubId(1)`), looks up the `CGameObject*` (returning 0 if null), marks it loaded (`SetLoaded(true)`), binds its ID, and invokes `LoadFromGff`. Returns 1 on success.
 * 
 * Compiler Codegen Notes:
 * Defining `CAurObjectId::SetIndex` inline in the TU lets MSVC 7.1 `/O2` emit it out-of-line (due to its branchy body) while still proving via intra-TU mod/ref analysis that `SetIndex` does not mutate `g_oidInvalid`, allowing `esi = g_oidInvalid` to stay live across `call SetIndex` and matching all 281 instructions exactly.
 */

#include "je_common.h"

extern const uint32_t g_oidInvalid;
extern const uint32_t g_nTypeMask;
extern const uint32_t g_nTypeShift;
extern const uint32_t g_nAreaMask;
extern const uint32_t g_nAreaShift;
extern const uint32_t g_nLoadedFlag;
extern const uint32_t g_nStaticFlag;
extern const uint32_t g_nDynSubMask;
extern const uint32_t g_nDynSubShift;
extern const uint32_t g_nDynIndexMask;
extern const uint32_t g_nDynIndexShift;
extern const uint32_t g_nStaticIndexMask;
extern const uint32_t g_nStaticIndexShift;

struct CAurObjectId {
    uint32_t m_nId;

    inline CAurObjectId() : m_nId(g_oidInvalid) {}

    inline uint32_t GetAreaIndex() const {
        return (m_nId & g_nAreaMask) >> g_nAreaShift;
    }

    inline uint32_t GetObjectIndex() const {
        if (m_nId & g_nStaticFlag) {
            return (m_nId & g_nStaticIndexMask) >> g_nStaticIndexShift;
        }
        return (m_nId & g_nDynIndexMask) >> g_nDynIndexShift;
    }

    inline void SetAreaIndex(uint32_t nArea) {
        if (m_nId == g_oidInvalid) {
            m_nId = 0;
        }
        m_nId = (m_nId & ~g_nAreaMask) | ((nArea << g_nAreaShift) & g_nAreaMask);
    }

    inline void SetObjectType(uint32_t nType) {
        if (m_nId == g_oidInvalid) {
            m_nId = 0;
        }
        m_nId = (m_nId & ~g_nTypeMask) | ((nType << g_nTypeShift) & g_nTypeMask);
    }

    inline void SetLoaded(bool bLoaded) {
        if (m_nId == g_oidInvalid) {
            m_nId = 0;
        }
        if (bLoaded) {
            m_nId |= g_nLoadedFlag;
        } else {
            m_nId &= ~g_nLoadedFlag;
        }
    }

    inline void SetStatic(bool bStatic) {
        if (m_nId == g_oidInvalid) {
            m_nId = 0;
        }
        if (bStatic) {
            m_nId |= g_nStaticFlag;
        } else {
            m_nId &= ~g_nStaticFlag;
        }
    }

    inline void SetDynSubId(uint32_t nSub) {
        if (m_nId == g_oidInvalid) {
            m_nId = 0;
        }
        if (!(m_nId & g_nStaticFlag)) {
            m_nId = (m_nId & ~g_nDynSubMask) | ((nSub << g_nDynSubShift) & g_nDynSubMask);
        }
    }

    void SetAll(uint32_t nArea, uint32_t nType, uint32_t nIndex, int bLoaded, int bStatic, int nSub);
    inline void SetIndex(uint32_t nIndex) {
        if (m_nId == g_oidInvalid) {
            m_nId = 0;
        }
        if (m_nId & g_nStaticFlag) {
            m_nId &= ~g_nStaticIndexMask;
            m_nId |= (nIndex << g_nStaticIndexShift) & g_nStaticIndexMask;
        } else {
            m_nId &= ~g_nDynIndexMask;
            m_nId |= (nIndex << g_nDynIndexShift) & g_nDynIndexMask;
        }
    }
};

struct CGffStruct {
    int m_nStructIndex;

    inline CGffStruct() : m_nStructIndex(-1) {}
};

struct CGffList {
    int m_nListIndex;
    int m_nEntryCount;

    inline CGffList() : m_nListIndex(-1), m_nEntryCount(-1) {}
};

struct CGffFile {
    int GetStruct(CGffStruct* pOutStruct, CGffStruct* pParent, const char* pszLabel);
    int GetList(CGffList* pOutList, CGffStruct* pParent, const char* pszLabel);
    uint32_t GetListCount(CGffList* pList);
    int GetListElement(CGffStruct* pOutStruct, CGffList* pList, uint32_t nIndex);
};

struct CGameObject {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad10() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual int LoadFromGff(CGffFile* pGff, CGffStruct* pStruct) = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual void VPad22() = 0;
    virtual void VPad23() = 0;
    virtual void VPad24() = 0;
    virtual void VPad25() = 0;
    virtual void VPad26() = 0;
    virtual void VPad27() = 0;
    virtual void VPad28() = 0;
    virtual void VPad29() = 0;
    virtual void VPad30() = 0;
    virtual void VPad31() = 0;
    virtual void VPad32() = 0;
    virtual void VPad33() = 0;
    virtual void VPad34() = 0;
    virtual void VPad35() = 0;
    virtual void VPad36() = 0;
    virtual void VPad37() = 0;
    virtual void SetObjectId(const CAurObjectId& oid) = 0;
};

struct CGameWorld {
    void AllocateAreaObjects(uint32_t nAreaIndex, uint32_t nType, uint32_t nStaticCount, uint32_t nDynamicCount);
    uint32_t GetAreaIndexByRef(const CResRef* pResRef);
    CGameObject* GetObjectById(const CAurObjectId& oid);
    uint32_t GetAreaObjectCount(uint32_t nAreaIndex, uint32_t nType, int bStatic);
};

struct CAppBase {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CAppBase* g_pApp;

class CArea {
public:
    uint8_t m_pad00[0x8];
    CAurObjectId m_oidArea;
    uint8_t m_pad0c[0x14];
    CResRef m_resAreaTag;

    int LoadObjectListFromGff(CGffFile* pGff, CGffStruct* pParentStruct, const char* pszFieldName, uint32_t nObjectType);
};

int CArea::LoadObjectListFromGff(CGffFile* pGff, CGffStruct* pParentStruct, const char* pszFieldName, uint32_t nObjectType) {
    CGffList staticList;
    CGffList dynamicList;
    CGffStruct listStruct;

    if (!pGff->GetStruct(&listStruct, pParentStruct, pszFieldName)) {
        return 0;
    }

    if (!pGff->GetList(&staticList, &listStruct, "StaticList")) {
        return 0;
    }

    if (!pGff->GetList(&dynamicList, &listStruct, "DynamicList")) {
        return 0;
    }

    uint32_t nStaticCount = pGff->GetListCount(&staticList);
    uint32_t nDynamicCount = pGff->GetListCount(&dynamicList);

    g_pApp->m_pWorld->AllocateAreaObjects(m_oidArea.GetAreaIndex(), nObjectType, nStaticCount, nDynamicCount);

    CGffStruct itemStruct;
    for (uint32_t i = 0; i < nStaticCount; ++i) {
        if (!pGff->GetListElement(&itemStruct, &staticList, i)) {
            return 0;
        }

        CAurObjectId oid;
        CGameWorld* pWorld = g_pApp->m_pWorld;
        uint32_t nAreaIdx = pWorld->GetAreaIndexByRef(&m_resAreaTag);
        oid.SetAll(nAreaIdx, nObjectType, i, 0, 1, 1);

        CGameWorld* pW = g_pApp->m_pWorld;
        CGameObject* pObj = pW->GetObjectById(oid);
        pObj->SetObjectId(oid);
        if (!pObj->LoadFromGff(pGff, &itemStruct)) {
            return 0;
        }
    }

    if (nDynamicCount > g_pApp->m_pWorld->GetAreaObjectCount(m_oidArea.GetObjectIndex(), nObjectType, 0)) {
        nDynamicCount = g_pApp->m_pWorld->GetAreaObjectCount(m_oidArea.GetObjectIndex(), nObjectType, 0);
    }

    for (uint32_t i = 0; i < nDynamicCount; ++i) {
        if (!pGff->GetListElement(&itemStruct, &dynamicList, i)) {
            return 0;
        }

        CAurObjectId oid;
        oid.SetAreaIndex(g_pApp->m_pWorld->GetAreaIndexByRef(&m_resAreaTag));
        oid.SetObjectType(nObjectType);
        oid.SetIndex(i);
        oid.SetLoaded(false);
        oid.SetStatic(false);
        oid.SetDynSubId(1);

        CGameWorld* pW2 = g_pApp->m_pWorld;
        CGameObject* pObj = pW2->GetObjectById(oid);
        if (!pObj) {
            return 0;
        }

        oid.SetLoaded(true);
        pObj->SetObjectId(oid);
        if (!pObj->LoadFromGff(pGff, &itemStruct)) {
            return 0;
        }
    }

    return 1;
}
