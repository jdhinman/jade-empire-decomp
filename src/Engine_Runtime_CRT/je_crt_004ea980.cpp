// Function: je_crt_004ea980
// Address:  0x004ea980 (451 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:40:30.482Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ea980
/*
 * Notes:
 * Subsystem & Purpose: CPlayerCreature::UpdateBreadcrumbs() (VA 0x004ea980, 451 bytes, Engine_Runtime_CRT.cpp / CPlayerCreature) maintains a bounded trail of up to 5 world-space Vec3 breadcrumb positions behind the player creature so the active follower/henchman can follow the player's path through areas.
 * 
 * Calling Convention & Registers: MSVC __thiscall (this in ECX, preserved in ESI; 0 stack args, plain ret; local frame 0xC bytes for the temporary subtracted Vec3 return value; returns void). Uses 64-bit unsigned game-time arithmetic (add/adc + hi/lo cmp) and x87 fcomp against 1.0f.
 * 
 * Struct Layout & Callees:
 * - CPlayerCreature: +0x44 Vec3 m_vPosition; +0x588 int m_bInCombat; +0xA34 SHenchmanSlot m_aHenchmen[12] (stride 0x8C = 140 bytes: +0x00 uint8_t m_aFlags[0x54], +0x54 uint8_t m_nSubIndex, +0x78 int m_bAllowInCombat); +0x1144 uint8_t m_nActiveHenchman (0xFF = none); +0x1148 CExoLinkedList<Vec3> m_lBreadcrumbs (+0x00 m_pHead, +0x04 m_pTail, +0x08 uint32_t m_nCount); +0x1158 uint64_t m_qwLastBreadcrumbTime.
 * - CFollowerCreature: vtable +0x94 virtual int IsActiveFollower(); +0x588 int m_bInCombat.
 * - CAppManager (g_pAppManager): +0xA0 CGameObjectArray* -> +0x1EC uint32_t m_nModuleCount.
 * - Callees: GetHenchmanBySlot (je_game_004e8220), ClearBreadcrumbs (je_anim_004e64c0), operator delete (je_crt_006b2306), CExoLinkedList::RemoveHead (je_game_00654cb0), operator new (je_crt_006b27aa), CExoLinkedList::AddTail (je_game_00654ab0), SubtractVec3 (je_render_00402ce0), VectorLengthSq (je_render_005c0960).
 * 
 * Edge Cases & Invariants: Returns early if no active henchman (0xFF), the henchman's sub-flag is 0, the henchman is null/inactive, or world flag +0x1EC > 0. If the henchman is in combat without combat-following enabled, calls ClearBreadcrumbs() and exits. Samples every 10 ticks in combat or 30 ticks out of combat, evicts the oldest breadcrumb when m_nCount > 4, and only appends a new breadcrumb if the list is empty or squared distance from the tail exceeds 1.0f.
 * 
 * MSVC .NET 2003 Codegen Notes: Implementing CExoLinkedList<T>::GetHead() and GetTail() with BioWare's exact early-return idiom (`if (!m_pTail) return 0; return (T*)m_pTail->m_pObject;`, matching sibling CPlayerCreature::~CPlayerCreature at 0x004ed840) allows MSVC 7.1 (/O2 /G7) to reuse the null-tested node register without emitting a redundant `jmp / xor ecx, ecx` while preserving `pPos` in EBP, `&m_lBreadcrumbs` in EDI, and `&m_vPosition` in EAX for a 126/126 (100%) full-TU match.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

extern Vec3 SubtractVec3(const Vec3* pA, const Vec3* pB);
extern float VectorLengthSq(const Vec3& rVec);

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;
};

template <class T>
struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    uint32_t m_nCount;

    T* GetHead() {
        if (!m_pHead)
            return 0;
        return (T*)m_pHead->m_pObject;
    }
    T* GetTail() {
        if (!m_pTail)
            return 0;
        return (T*)m_pTail->m_pObject;
    }
    void RemoveHead();
    void AddTail(T* pData);
};

struct SHenchmanSlot {
    uint8_t m_aFlags[0x54];
    uint8_t m_nSubIndex;
    unsigned char m_pad55[0x23];
    int m_bAllowInCombat;
    unsigned char m_pad7C[0x10];
};

struct CGameObjectArray {
    unsigned char m_pad00[0x1ec];
    uint32_t m_nModuleCount;
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;
extern uint64_t g_qwGameTime;

class CFollowerCreature {
public:
    virtual void V00()=0; virtual void V04()=0; virtual void V08()=0; virtual void V0C()=0;
    virtual void V10()=0; virtual void V14()=0; virtual void V18()=0; virtual void V1C()=0;
    virtual void V20()=0; virtual void V24()=0; virtual void V28()=0; virtual void V2C()=0;
    virtual void V30()=0; virtual void V34()=0; virtual void V38()=0; virtual void V3C()=0;
    virtual void V40()=0; virtual void V44()=0; virtual void V48()=0; virtual void V4C()=0;
    virtual void V50()=0; virtual void V54()=0; virtual void V58()=0; virtual void V5C()=0;
    virtual void V60()=0; virtual void V64()=0; virtual void V68()=0; virtual void V6C()=0;
    virtual void V70()=0; virtual void V74()=0; virtual void V78()=0; virtual void V7C()=0;
    virtual void V80()=0; virtual void V84()=0; virtual void V88()=0; virtual void V8C()=0;
    virtual void V90()=0;
    virtual int IsActiveFollower() = 0;

    unsigned char m_pad04[0x584];
    int m_bInCombat;
};

class CPlayerCreature {
public:
    unsigned char m_pad00[0x44];
    Vec3 m_vPosition;
    unsigned char m_pad50[0x538];
    int m_bInCombat;
    unsigned char m_pad58C[0x4a8];
    SHenchmanSlot m_aHenchmen[12];
    unsigned char m_pad10C4[0x80];
    uint8_t m_nActiveHenchman;
    unsigned char m_pad1145[0x3];
    CExoLinkedList<Vec3> m_lBreadcrumbs;
    unsigned char m_pad1154[0x4];
    uint64_t m_qwLastBreadcrumbTime;

    CFollowerCreature* GetHenchmanBySlot(int nSlot);
    void ClearBreadcrumbs();
    void UpdateBreadcrumbs();
};

void CPlayerCreature::UpdateBreadcrumbs() {
    CFollowerCreature* pHenchman = GetHenchmanBySlot(m_nActiveHenchman);
    if (m_nActiveHenchman == 0xff) {
        return;
    }
    if (m_aHenchmen[m_nActiveHenchman].m_aFlags[m_aHenchmen[m_nActiveHenchman].m_nSubIndex] == 0) {
        return;
    }
    if (pHenchman == NULL || !pHenchman->IsActiveFollower()) {
        return;
    }
    if (pHenchman->m_bInCombat != 0 && m_aHenchmen[m_nActiveHenchman].m_bAllowInCombat == 0) {
        ClearBreadcrumbs();
        return;
    }
    if (g_pAppManager->m_pObjectArray->m_nModuleCount > 0) {
        return;
    }

    int nInterval = 30;
    if (m_bInCombat != 0) {
        nInterval = 10;
    }
    if (m_qwLastBreadcrumbTime + nInterval >= g_qwGameTime) {
        return;
    }

    if (m_lBreadcrumbs.m_nCount > 4) {
        delete m_lBreadcrumbs.GetHead();
        m_lBreadcrumbs.RemoveHead();
    }

    Vec3* pPos = new Vec3();
    *pPos = m_vPosition;

    if (m_lBreadcrumbs.m_pHead == NULL) {
        m_lBreadcrumbs.AddTail(pPos);
    } else {
        if (VectorLengthSq(SubtractVec3(m_lBreadcrumbs.GetTail(), &m_vPosition)) > 1.0f) {
            m_lBreadcrumbs.AddTail(pPos);
        } else {
            delete pPos;
        }
    }

    m_qwLastBreadcrumbTime = g_qwGameTime;
}
