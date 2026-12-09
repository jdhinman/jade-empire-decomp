// Function: je_crt_0040b640
// Address:  0x0040b640 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:15:48.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040b640
/*
 * Notes:
 * CGameApp::ResetAreaAnimationSpeeds (0x0040b640, 203 bytes) iterates all creatures/world objects of type 9 in the currently loaded area and restores normal animation playback speed (1.0f) for every object marked as time-slowed (e.g., when exiting Focus Mode).
 * 
 * Parameters & Key Offsets:
 * - Void member function on CGameApp (this in ecx).
 * - Reads CGameApp::m_pObjectManager (+0xa0), fetches the active area via GetCurrentArea() (0x004246d0), and extracts its object-table index from CAreaObject::m_oidSelf (+0x08) via CObjectID::GetIndex() using global dynamic/static bitmask and shift constants (0x006e8350, 0x006e8360..0x006e836c).
 * - Iterates type-9 objects via CObjectManager::GetFirstObjectInArea (0x00461200) and GetNextObjectInArea (0x00460410).
 * - On CWorldObject, reads/clears int m_bTimeSlowed (+0x504), fetches equipment manager via virtual slot 51 (+0xcc), queries slot 0xFF via virtual slot 3 (+0x0c), and sets animation speed via virtual slot 69 (+0x114).
 * 
 * Algorithm & Side Effects:
 * 1. Computes nAreaIndex from the current area's CObjectID.
 * 2. Walks every type-9 object in that area using stack iterator nIter.
 * 3. For each object with m_bTimeSlowed != 0, if GetEquipmentManager() and GetSlot(0xFF) are non-null, invokes SetAnimationSpeed(1.0f), then clears m_bTimeSlowed = 0.
 * 
 * Codegen Notes:
 * Inlining `CAreaObject::GetObjectID()` returning `const CObjectID&` reproduces `add eax, 8; mov eax, [eax]`, and caching `CObjectManager* pMgr = m_pObjectManager` in `edi` aligns all 69 instructions identically.
 */

#include "je_common.h"

extern uint32_t g_nObjectDynamicFlag;
extern uint32_t g_nDynamicIndexMask;
extern uint32_t g_nDynamicIndexShift;
extern uint32_t g_nStaticIndexMask;
extern uint32_t g_nStaticIndexShift;

struct CObjectID {
    uint32_t m_nID;

    uint32_t GetIndex() const {
        if (m_nID & g_nObjectDynamicFlag) {
            return (m_nID & g_nDynamicIndexMask) >> g_nDynamicIndexShift;
        }
        return (m_nID & g_nStaticIndexMask) >> g_nStaticIndexShift;
    }
};

struct CAreaObject {
    uint8_t m_pad00[0x08];
    CObjectID m_oidSelf; // +0x08

    const CObjectID& GetObjectID() const { return m_oidSelf; }
};

struct CAnimController {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void SetAnimationSpeed(float fSpeed); // +0x114 (slot 69)
};

struct CEquipmentManager {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual CAnimController* GetSlot(int nSlotId); // +0x0c (slot 3)
};

struct CWorldObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50();
    virtual CEquipmentManager* GetEquipmentManager(); // +0xcc (slot 51)

    uint8_t m_pad04[0x500];
    int m_bTimeSlowed; // +0x504
};

struct CObjectManager {
    CAreaObject* GetCurrentArea();
    CWorldObject* GetFirstObjectInArea(uint32_t nAreaIndex, int nObjectType, int* pIter);
    CWorldObject* GetNextObjectInArea(uint32_t nAreaIndex, int nObjectType, int* pIter);
};

class CGameApp {
public:
    uint8_t m_pad00[0xA0];
    CObjectManager* m_pObjectManager; // +0xA0

    void ResetAreaAnimationSpeeds();
};

void CGameApp::ResetAreaAnimationSpeeds() {
    CObjectManager* pMgr = m_pObjectManager;
    uint32_t nAreaIndex = pMgr->GetCurrentArea()->GetObjectID().GetIndex();

    int nIter;
    for (CWorldObject* pObj = pMgr->GetFirstObjectInArea(nAreaIndex, 9, &nIter);
         pObj != 0;
         pObj = pMgr->GetNextObjectInArea(nAreaIndex, 9, &nIter)) {
        if (pObj->m_bTimeSlowed != 0) {
            if (pObj->GetEquipmentManager() != 0 &&
                pObj->GetEquipmentManager()->GetSlot(0xFF) != 0) {
                pObj->GetEquipmentManager()->GetSlot(0xFF)->SetAnimationSpeed(1.0f);
            }
            pObj->m_bTimeSlowed = 0;
        }
    }
}
