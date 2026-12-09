// Function: je_crt_004bbfc0
// Address:  0x004bbfc0 (876 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:13:15.250Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bbfc0
/*
 * Notes:
 * Role & Subsystem:
 * CCreature::IsPositionClearOfCreatures (Engine_Runtime_CRT.cpp) tests whether a candidate 3D world position is free of overlapping active creatures in the current area (and optionally the player character), used by movement, spawning, and pathfinding placement queries.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CCreature* in ECX): querying creature; reads m_fRadius (+0x380) and virtual IsPlayer() (vtable+0x28).
 * - pPos (const GameVec3*, stack +0x04): candidate 3D world coordinates to validate.
 * - bAllowFlag40 (int, stack +0x08): when non-zero, bypasses action-state filtering for creatures without object flag 0x40.
 * - nIgnoreObjectId (uint32_t, stack +0x0c): object ID to skip during overlap testing (compared against CGameObject::m_nObjectId at +0x08).
 * - CGameObject fields: m_nFlags (+0x04, bit 0x40), m_nObjectId (+0x08), vtable+0x18 AsCreature(), vtable+0x94 IsActive().
 * - CCreature fields: m_nRoomId (+0x38), m_vPos (+0x44), m_fRadius (+0x380), vtable+0x7c GetActionQueue(), vtable+0xa4 IsDead(), vtable+0xdc GetRadius().
 * - CGameWorld (+0xa0 on CAppManager): m_nCurrentAreaId (+0x11c), GetFirstObjectInArea(), GetNextObjectInArea(), GetAreaByIndex(), GetPlayerObject().
 * 
 * Algorithm & Side Effects:
 * 1. Decodes the current area index from CGameWorld::m_nCurrentAreaId using the global bitmask/shift table (selecting high-bit or low-bit mask/shift pairs).
 * 2. Begins iterating type-2 (creature) objects in the current area via GetFirstObjectInArea and retrieves the CArea object; if CArea is non-null, resolves the room index for *pPos via CArea::FindRoomForPosition and immediately returns 0 if room index == -1 (off-walkmesh).
 * 3. Loops over active, living creatures in the same room (excluding self and nIgnoreObjectId) while bIsClear remains 1. Skips creatures unless (bAllowFlag40 && !(flags & 0x40)) or (action != 5 && action != 1 && !(flags & 0x40)).
 * 4. Computes vDiff = other->m_vPos - *pPos and fMinDist = other->GetRadius() + this->m_fRadius, updating bIsClear = (LengthSq(vDiff) > fMinDist * fMinDist - 0.2f).
 * 5. If bIsClear is still 1 after the area loop and !this->IsPlayer(), repeats the same activity/state/radius overlap test against CGameWorld::GetPlayerObject().
 * 6. Returns bIsClear (1 if clear, 0 if blocked or invalid room).
 * 
 * Compiler & Codegen Details (MSVC 7.1 /O2):
 * Local frame is 0x2c bytes. Defining GameVec3 operator- without forceinline naturally causes MSVC 7.1 to inline the hot subtraction inside the creature loop while emitting an out-of-line call in the colder post-loop player block, and splitting GameVec3 vDiff declaration from assignment preserves the 12-byte return temporary copy. Evaluating pPlayer->AsCreature() into a local before operator- preserves push edi ordering after the virtual call.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct CActionQueue {
    int GetCurrentAction();
};

struct CCreature {
    virtual ~CCreature();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual int IsPlayer(); // +0x28
    virtual void Stub0B();
    virtual void Stub0C();
    virtual void Stub0D();
    virtual void Stub0E();
    virtual void Stub0F();
    virtual void Stub10();
    virtual void Stub11();
    virtual void Stub12();
    virtual void Stub13();
    virtual void Stub14();
    virtual void Stub15();
    virtual void Stub16();
    virtual void Stub17();
    virtual void Stub18();
    virtual void Stub19();
    virtual void Stub1A();
    virtual void Stub1B();
    virtual void Stub1C();
    virtual void Stub1D();
    virtual void Stub1E();
    virtual CActionQueue* GetActionQueue(); // +0x7c
    virtual void Stub20();
    virtual void Stub21();
    virtual void Stub22();
    virtual void Stub23();
    virtual void Stub24();
    virtual void Stub25();
    virtual void Stub26();
    virtual void Stub27();
    virtual void Stub28();
    virtual int IsDead(); // +0xa4
    virtual void Stub2A();
    virtual void Stub2B();
    virtual void Stub2C();
    virtual void Stub2D();
    virtual void Stub2E();
    virtual void Stub2F();
    virtual void Stub30();
    virtual void Stub31();
    virtual void Stub32();
    virtual void Stub33();
    virtual void Stub34();
    virtual void Stub35();
    virtual void Stub36();
    virtual float GetRadius(); // +0xdc

    uint8_t m_pad04[0x34];
    int m_nRoomId; // +0x38
    uint8_t m_pad3C[0x08];
    GameVec3 m_vPos; // +0x44
    uint8_t m_pad50[0x330];
    float m_fRadius; // +0x380

    int IsPositionClearOfCreatures(const GameVec3* pPos, int bAllowFlag40, uint32_t nIgnoreObjectId);
};

struct CGameObject {
    virtual ~CGameObject();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual CCreature* AsCreature(); // +0x18
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual void Stub0A();
    virtual void Stub0B();
    virtual void Stub0C();
    virtual void Stub0D();
    virtual void Stub0E();
    virtual void Stub0F();
    virtual void Stub10();
    virtual void Stub11();
    virtual void Stub12();
    virtual void Stub13();
    virtual void Stub14();
    virtual void Stub15();
    virtual void Stub16();
    virtual void Stub17();
    virtual void Stub18();
    virtual void Stub19();
    virtual void Stub1A();
    virtual void Stub1B();
    virtual void Stub1C();
    virtual void Stub1D();
    virtual void Stub1E();
    virtual void Stub1F();
    virtual void Stub20();
    virtual void Stub21();
    virtual void Stub22();
    virtual void Stub23();
    virtual void Stub24();
    virtual int IsActive(); // +0x94

    uint8_t m_nFlags; // +0x04
    uint8_t m_pad05[3];
    uint32_t m_nObjectId; // +0x08
};

struct CArea {
    int FindRoomForPosition(const GameVec3* pPos);
};

extern uint32_t g_nAreaHighBitMask;
extern uint32_t g_nAreaMaskHigh;
extern uint32_t g_nAreaShiftHigh;
extern uint32_t g_nAreaMaskLow;
extern uint32_t g_nAreaShiftLow;

struct CGameWorld {
    uint8_t m_pad00[0x11c];
    uint32_t m_nCurrentAreaId; // +0x11c

    uint32_t GetCurrentAreaIndex() const {
        if (m_nCurrentAreaId & g_nAreaHighBitMask) {
            return (m_nCurrentAreaId & g_nAreaMaskHigh) >> g_nAreaShiftHigh;
        }
        return (m_nCurrentAreaId & g_nAreaMaskLow) >> g_nAreaShiftLow;
    }

    CGameObject* GetFirstObjectInArea(uint32_t nAreaIndex, int nType, int* pIter);
    CGameObject* GetNextObjectInArea(uint32_t nAreaIndex, int nType, int* pIter);
    CArea* GetAreaByIndex(uint32_t nAreaIndex);
    CGameObject* GetPlayerObject();
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld; // +0xa0
};

extern CAppManager* g_pAppManager;

int CCreature::IsPositionClearOfCreatures(const GameVec3* pPos, int bAllowFlag40, uint32_t nIgnoreObjectId) {
    CGameWorld* pWorld = g_pAppManager->m_pWorld;
    int nRoomId = 0;
    uint32_t nAreaIdx = pWorld->GetCurrentAreaIndex();

    int nIter;
    CGameObject* pObj = pWorld->GetFirstObjectInArea(nAreaIdx, 2, &nIter);
    int bIsClear = 1;

    CArea* pArea = g_pAppManager->m_pWorld->GetAreaByIndex(nAreaIdx);
    if (pArea) {
        nRoomId = pArea->FindRoomForPosition(pPos);
        if (nRoomId == -1) {
            return 0;
        }
    }

    while (pObj != NULL && bIsClear) {
        if (pObj != (CGameObject*)this &&
            pObj->IsActive() &&
            !pObj->AsCreature()->IsDead() &&
            pObj->m_nObjectId != nIgnoreObjectId &&
            (!pArea || pObj->AsCreature()->m_nRoomId == nRoomId))
        {
            if ((bAllowFlag40 && !(pObj->m_nFlags & 0x40)) ||
                (pObj->AsCreature()->GetActionQueue()->GetCurrentAction() != 5 &&
                 pObj->AsCreature()->GetActionQueue()->GetCurrentAction() != 1 &&
                 !(pObj->m_nFlags & 0x40)))
            {
                GameVec3 vDiff;
                vDiff = pObj->AsCreature()->m_vPos - *pPos;
                float fMinDist = pObj->AsCreature()->GetRadius() + this->m_fRadius;
                bIsClear = (vDiff.x * vDiff.x + vDiff.y * vDiff.y + vDiff.z * vDiff.z > fMinDist * fMinDist - 0.2f);
            }
        }
        pObj = pWorld->GetNextObjectInArea(nAreaIdx, 2, &nIter);
    }

    if (bIsClear && !this->IsPlayer()) {
        CGameObject* pPlayer = g_pAppManager->m_pWorld->GetPlayerObject();
        if (pPlayer->IsActive() &&
            !pPlayer->AsCreature()->IsDead() &&
            pPlayer->m_nObjectId != nIgnoreObjectId)
        {
            if ((bAllowFlag40 && !(pPlayer->m_nFlags & 0x40)) ||
                (pPlayer->AsCreature()->GetActionQueue()->GetCurrentAction() != 5 &&
                 pPlayer->AsCreature()->GetActionQueue()->GetCurrentAction() != 1 &&
                 !(pPlayer->m_nFlags & 0x40)))
            {
                GameVec3 vDiff;
                CCreature* pPlayerCreature = pPlayer->AsCreature();
                vDiff = pPlayerCreature->m_vPos - *pPos;
                float fMinDist = pPlayer->AsCreature()->GetRadius() + this->m_fRadius;
                bIsClear = (vDiff.x * vDiff.x + vDiff.y * vDiff.y + vDiff.z * vDiff.z > fMinDist * fMinDist - 0.2f);
            }
        }
    }

    return bIsClear;
}
