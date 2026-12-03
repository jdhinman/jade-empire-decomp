// Function: je_game_004bc330
// Address:  0x004bc330 (523 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:15:49.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc330
/*
 * Notes:
 * Purpose: BioWare_GameLogic.cpp __thiscall method sub_004bc330 (VA 0x004BC330, 523 bytes, ret 0x10) checks whether a target game object (identified by oidTarget) is in the same area, optionally in line of sight, and within interaction/reach range of the calling GameObject. Returns 1 if reachable/in-range and 0 otherwise.
 * 
 * Struct & Global Offsets:
 * - g_pAppManager (global pointer): +0xA0 holds ObjectTable* m_pObjectTable, providing __thiscall GetObjectById(uint32_t* pOid) (je_game_00461950).
 * - GameObject (this in ECX, target in ESI): +0x00 vtable with slot 6 (+0x18) virtual void* AsCreature() and slot 9 (+0x24) virtual TriggerObject* AsTrigger(); +0x44 Vector3 m_vPosition (12 bytes: x +0x44, y +0x48, z +0x4C). Non-virtual methods: GetArea() (je_game_004d8180) and GetTargetPositionAndRadius(uint32_t oidTarget, Vector3* outPos, float* outRadius) (je_game_004b7050).
 * - GameArea: +0x08 uint32_t m_nAreaId; provides __thiscall CheckLineOfSight(const Vector3& start, const Vector3& end, Vector3& hit) (je_game_004ad500).
 * - TriggerObject: provides __thiscall HasGeometry() (je_anim_0045eb40) and ContainsPoint(const Vector3& pt).
 * 
 * ABI & MSVC 2003 Codegen Rationale:
 * - Takes 4 stack arguments (ret 0x10): oidTarget (+0x44), fRange (+0x48), an unused 32-bit argument (+0x4C), and bIgnoreLOS (+0x50), with a 0x34-byte local frame (tmpOid at -0x34, vEnd at -0x30, vStart at -0x24, vTargetPos at -0x18, vHit at -0x0C).
 * - Binding ObjectTable* pTable = g_pAppManager->m_pObjectTable before calling GetObjectById(&tmpOid) schedules mov eax, ds:<addr> ahead of push ebp and matches register allocation across the function.
 * - Storing pTargetArea = pTarget->GetArea() and pMyArea = this->GetArea() causes MSVC 7.1 to assign oidTarget to EBP and shrink-wrap push/pop EBX around the area ID comparison.
 * - Declaring vHit before vEnd reproduces the interleaved zero-initialization of vHit during the vEnd.z + 1.0f FPU latency slots. Scoping fTargetRadius so its lifetime ends before fDistSq packs fDistSq into the dead oidTarget/fTargetRadius slot ([esp+0x44]), while keeping vStart/vEnd in an inner block preserves L105-L111 scheduling of the vtable load (mov edx, [esi]; mov ecx, esi) ahead of the vEnd.z/vStart.z zero stores.
 * - Using the exact squared-range tolerances (fTotalRangeSq * 5.0f + 0.5f for creatures via AsCreature(), fTotalRangeSq * 10.0f + 0.5f for non-creatures) preserves both separate fcomp/return-1 epilogues.
 * 
 * Edge Cases:
 * - Returns 0 immediately if oidTarget fails lookup, pTarget->GetArea() is null, or area IDs differ.
 * - Adds 0.1f range bias before delegating trigger targets with geometry directly to TriggerObject::ContainsPoint(&this->m_vPosition).
 * - Offsets both ray endpoints by +1.0f in Z for line-of-sight testing (skipped when bIgnoreLOS != 0), then zeroes Z on both endpoints and evaluates squared 2D XY distance against the creature (5x + 0.5) or non-creature (10x + 0.5) squared combined-range threshold.
 */

#include "je_common.h"

struct GameArea {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nAreaId;

    int32_t CheckLineOfSight(const Vector3 &start, const Vector3 &end, Vector3 &hit);
};

struct TriggerObject {
    int32_t HasGeometry();
    int32_t ContainsPoint(const Vector3 &pt);
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void *AsCreature();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual TriggerObject *AsTrigger();

    uint8_t m_pad04[0x40];
    Vector3 m_vPosition;

    GameArea *GetArea();
    void GetTargetPositionAndRadius(uint32_t oidTarget, Vector3 *outPos, float *outRadius);
    int32_t sub_004bc330(uint32_t oidTarget, float fRange, int32_t nUnused, int32_t bIgnoreLOS);
};

struct ObjectTable {
    GameObject *GetObjectById(uint32_t *pOid);
};

struct AppManager {
    uint8_t m_pad00[0xa0];
    ObjectTable *m_pObjectTable;
};

extern AppManager *g_pAppManager;

int32_t GameObject::sub_004bc330(uint32_t oidTarget, float fRange, int32_t nUnused, int32_t bIgnoreLOS) {
    uint32_t tmpOid = oidTarget;
    ObjectTable *pTable = g_pAppManager->m_pObjectTable;
    GameObject *pTarget = pTable->GetObjectById(&tmpOid);
    {
        Vector3 vStart;
        Vector3 vEnd;
        float dx, dy, fTotalRangeSq;
        {
            Vector3 vTargetPos;
            vTargetPos.x = 0.0f;
            vTargetPos.y = 0.0f;
            vTargetPos.z = 0.0f;
            float fTargetRadius = 0.0f;
            if (!pTarget) return 0;
            if (!pTarget->GetArea()) return 0;
            GameArea *pTargetArea = pTarget->GetArea();
            GameArea *pMyArea = this->GetArea();
            if (pMyArea->m_nAreaId != pTargetArea->m_nAreaId) return 0;
            fRange += 0.1f;
            if (pTarget->AsTrigger() && pTarget->AsTrigger()->HasGeometry()) {
                return pTarget->AsTrigger()->ContainsPoint(this->m_vPosition);
            }
            this->GetTargetPositionAndRadius(oidTarget, &vTargetPos, &fTargetRadius);
            vStart = this->m_vPosition;
            vStart.z += 1.0f;
            Vector3 vHit;
            vHit.x = 0.0f;
            vHit.y = 0.0f;
            vHit.z = 0.0f;
            vEnd = vTargetPos;
            vEnd.z += 1.0f;
            if (!bIgnoreLOS && !pTarget->GetArea()->CheckLineOfSight(vStart, vEnd, vHit)) {
                return 0;
            }
            dx = vEnd.x - vStart.x;
            dy = vEnd.y - vStart.y;
            vEnd.z = 0.0f;
            vStart.z = 0.0f;
            float fTotalRange = fTargetRadius + fRange;
            fTotalRangeSq = fTotalRange * fTotalRange;
        }
        float fDistSq = dx * dx + dy * dy;
        if (pTarget->AsCreature() != 0) {
            if (fDistSq <= fTotalRangeSq * 5.0f + 0.5f) {
                return 1;
            }
        } else {
            if (fDistSq <= fTotalRangeSq * 10.0f + 0.5f) {
                return 1;
            }
        }
    }
    return 0;
}
