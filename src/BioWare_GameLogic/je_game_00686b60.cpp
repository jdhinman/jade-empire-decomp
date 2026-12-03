// Function: je_game_00686b60
// Address:  0x00686b60 (515 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:43:08.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686b60
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x00686B60, 515 bytes, ECX=this, 0 stack args, 0x34-byte local frame) that selects the nearest target entry to this->m_pOwner (+0x10) and stores the winning pointer in this->m_pBestTarget (+0xF4). It initializes bestDistSq to FLT_MAX (0x7F7FFFFF) and dispatches on this->m_nMode (+0x50): Mode 0 iterates i = 0 .. g_pWorld->m_nEntryCount (+0x440) - 1 over the contiguous TargetEntry array at g_pWorld->m_pEntries (+0x444, element stride 0x298 / 664 bytes), querying each entry position via je_game_00685c00 (sret Vec3) and computing squared distance with (pos - m_pOwner->GetPosition()).Dot(pos - m_pOwner->GetPosition()) where m_pOwner->GetPosition() is vtable slot +0xAC. Notably, mode 0 does not reset m_pBestTarget before scanning, preserving any prior pointer if the array is empty or no entry beats FLT_MAX. Mode 1 clears m_pBestTarget to null and iterates g_pWorld->m_EntryList (+0x448) via GetFirst (je_game_0068e4c0) and GetNext (je_game_0068e4f0), filtering to entries whose m_nType (+0x04) is 1, 2, or 4, whose sub-object at +0xE4 has m_nState (+0x30) >= 0, and for which IsValid (je_game_00685cf0) returns true. ABI/codegen note: Vec3 member operator- and Dot(const Vec3&) on MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-) evaluate m_pOwner->GetPosition() twice, spill the first difference vector across the second virtual call into [esp+0x1C..0x24], keep the second difference on the x87 stack, and compare distSq < bestDistSq with fcom/fnstsw/test ah,0x5/jp.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-(const Vec3 &rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    float Dot(const Vec3 &rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

struct TargetSubData {
    uint8_t m_pad00[0x30];
    int32_t m_nState;
};

struct TargetEntry {
    uint32_t m_nPad00;
    int32_t m_nType;
    uint8_t m_pad08[0xdc];
    TargetSubData *m_pSubData;
    uint8_t m_padE8[0x298 - 0xe8];

    Vec3 GetPosition();
    bool IsValid();
};

struct TargetList {
    TargetEntry *GetFirst();
    TargetEntry *GetNext();
};

struct WorldManager {
    uint8_t m_pad00[0x440];
    int32_t m_nEntryCount;
    TargetEntry *m_pEntries;
    TargetList m_EntryList;
};

extern WorldManager *g_pWorld;

struct OwnerObject {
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
    virtual void vfn_28();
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
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
};

struct TargetSelector {
    uint8_t m_pad00[0x10];
    OwnerObject *m_pOwner;
    uint8_t m_pad14[0x3c];
    int32_t m_nMode;
    uint8_t m_pad54[0xa0];
    TargetEntry *m_pBestTarget;

    void sub_00686b60();
};

void TargetSelector::sub_00686b60() {
    float bestDistSq = 3.402823466e+38f;
    if (m_nMode == 0) {
        for (int32_t i = 0; i < g_pWorld->m_nEntryCount; ++i) {
            Vec3 pos = g_pWorld->m_pEntries[i].GetPosition();
            float distSq = (pos - m_pOwner->GetPosition()).Dot(pos - m_pOwner->GetPosition());
            if (distSq < bestDistSq) {
                bestDistSq = distSq;
                m_pBestTarget = &g_pWorld->m_pEntries[i];
            }
        }
    } else if (m_nMode == 1) {
        m_pBestTarget = 0;
        for (TargetEntry *entry = g_pWorld->m_EntryList.GetFirst(); entry != 0; entry = g_pWorld->m_EntryList.GetNext()) {
            if ((entry->m_nType == 1 || entry->m_nType == 2 || entry->m_nType == 4) &&
                entry->m_pSubData->m_nState >= 0 &&
                entry->IsValid()) {
                Vec3 pos = entry->GetPosition();
                float distSq = (pos - m_pOwner->GetPosition()).Dot(pos - m_pOwner->GetPosition());
                if (distSq < bestDistSq) {
                    bestDistSq = distSq;
                    m_pBestTarget = entry;
                }
            }
        }
    }
}
