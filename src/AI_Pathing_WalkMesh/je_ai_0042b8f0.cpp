// Function: je_ai_0042b8f0
// Address:  0x0042b8f0 (405 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:54:50.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0042b8f0
/*
 * Notes:
 * CAreaObjectManager::SetAreaObjectsActive (0x0042b8f0, 405 B) in AI_Pathing_WalkMesh.cpp toggles active flag bit 0 on all type-4 (creature/actor) objects within the current area, saving deactivated object IDs to an embedded linked list at +0x1f8 so they can later be restored.
 * 
 * Parameters & Key Struct Offsets (CAreaObjectManager):
 * - this (ECX -> EDI): area/object manager (+0x11c CObjectId m_areaId; +0x1f8 CObjectIdLinkedList m_savedIds with RemoveHead 0x00654cb0 and AddTail 0x00654ab0).
 * - bActivate (int, [esp+4]): 1 restores previously saved objects; any other value deactivates active objects in the area and records their IDs.
 * - Object ID extraction globals: g_dwObjIdExtFlag (0x006e8350 = 0x20000), extended mask/shift (0x006e8368 / 0x006e836c), standard mask/shift (0x006e8360 / 0x006e8364), invalid ID sentinel (0x006e832c = 0xffffffff).
 * - CGameObject: +0x04 m_nFlags (bit 0 toggled), +0x08 m_nObjectId, vtable +0x94 IsActiveFlagSet().
 * 
 * Algorithm & Side Effects:
 * - When bActivate == 1: drains m_savedIds via RemoveHead(), resolves each CGameObject* via GetGameObjectById (0x00461950), sets bit 0 of m_nFlags if non-NULL, and deletes the heap-allocated CObjectId.
 * - Otherwise: initializes an iterator index to 0, queries GetFirstObjectInArea(areaIdx, 4, &iterIndex) (0x00461200) and then loops with GetNextObjectInArea(areaIdx, 4, &iterIndex) (0x00460410) until NULL. For each object where IsActiveFlagSet() != 0, allocates a new CObjectId (initialized to g_dwInvalidObjectId then assigned pObj->m_nObjectId), appends it to m_savedIds, and clears bit 0 of pObj->m_nFlags.
 * 
 * Compiler Codegen & Modding Notes:
 * - Placing the initial GetNextObjectInArea call before while (pObj != 0) with a second GetNextObjectInArea at the loop tail reproduces MSVC 7.1's exact peeled loop layout, EBX = 0xfffffffe mask hoisting, and 3x inlined ExtractAreaIndex() across all 127 instructions.
 * - Modders scripting cutscenes or area freezes can hook this method to control which type-4 actors get paused or restored.
 */

extern unsigned long g_dwInvalidObjectId;
extern unsigned long g_dwObjIdExtFlag;
extern unsigned long g_dwObjIdStdMask;
extern unsigned long g_nObjIdStdShift;
extern unsigned long g_dwObjIdExtMask;
extern unsigned long g_nObjIdExtShift;

struct CObjectId {
    unsigned long m_nId;

    CObjectId() {
        m_nId = g_dwInvalidObjectId;
    }

    unsigned long ExtractAreaIndex() const {
        if ((m_nId & g_dwObjIdExtFlag) != 0) {
            return (m_nId & g_dwObjIdExtMask) >> g_nObjIdExtShift;
        }
        return (m_nId & g_dwObjIdStdMask) >> g_nObjIdStdShift;
    }
};

class CGameObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0a() = 0; virtual void Pad0b() = 0;
    virtual void Pad0c() = 0; virtual void Pad0d() = 0; virtual void Pad0e() = 0; virtual void Pad0f() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1a() = 0; virtual void Pad1b() = 0;
    virtual void Pad1c() = 0; virtual void Pad1d() = 0; virtual void Pad1e() = 0; virtual void Pad1f() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0;
    virtual int IsActiveFlagSet() = 0;

    unsigned int m_nFlags;
    unsigned long m_nObjectId;
};

class CObjectIdLinkedList {
public:
    void* m_pHead;

    void AddTail(CObjectId* pId);
    CObjectId* RemoveHead();
};

class CAreaObjectManager {
public:
    unsigned char m_pad00[0x11c];
    CObjectId m_areaId;
    unsigned char m_pad120[0xd8];
    CObjectIdLinkedList m_savedIds;

    CGameObject* GetGameObjectById(const CObjectId* pId);
    CGameObject* GetFirstObjectInArea(unsigned long nAreaIdx, int nTypeMask, int* pIterIndex);
    CGameObject* GetNextObjectInArea(unsigned long nAreaIdx, int nTypeMask, int* pIterIndex);

    void SetAreaObjectsActive(int bActivate);
};

void CAreaObjectManager::SetAreaObjectsActive(int bActivate) {
    if (bActivate == 1) {
        while (m_savedIds.m_pHead != 0) {
            CObjectId* pId = m_savedIds.RemoveHead();
            CGameObject* pObj = GetGameObjectById(pId);
            if (pObj != 0) {
                pObj->m_nFlags |= 1;
            }
            delete pId;
        }
    } else {
        int nIterIndex = 0;
        CGameObject* pObj = GetFirstObjectInArea(m_areaId.ExtractAreaIndex(), 4, &nIterIndex);
        if (pObj != 0 && pObj->IsActiveFlagSet() != 0) {
            CObjectId* pSaved = new CObjectId();
            pSaved->m_nId = pObj->m_nObjectId;
            m_savedIds.AddTail(pSaved);
            pObj->m_nFlags &= ~1u;
        }
        pObj = GetNextObjectInArea(m_areaId.ExtractAreaIndex(), 4, &nIterIndex);
        while (pObj != 0) {
            if (pObj->IsActiveFlagSet() != 0) {
                CObjectId* pSaved = new CObjectId();
                pSaved->m_nId = pObj->m_nObjectId;
                m_savedIds.AddTail(pSaved);
                pObj->m_nFlags &= ~1u;
            }
            pObj = GetNextObjectInArea(m_areaId.ExtractAreaIndex(), 4, &nIterIndex);
        }
    }
}
