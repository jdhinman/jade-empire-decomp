// Function: je_game_00460df0
// Address:  0x00460df0 (581 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:30:46.384Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460df0
/*
 * Notes:
 * ObjectPool::sub_00460df0 (VA 0x00460DF0, 581 bytes, BioWare_GameLogic.cpp) is a __thiscall pooled game-object allocator with LRU eviction, timestamp wraparound renormalization, and bit-packed 32-bit handle (CObjectId) generation. Struct layout of ObjectPool (ECX = this, 0 stack args): +0x00 GameObject** m_pObjects (array of pooled object pointers), +0x04 uint32_t m_nStart (first slot index of this pool slice), +0x08 uint32_t m_nCount (number of slots in the slice), +0x0C uint32_t* m_pTimestamps (parallel LRU access-counter array), +0x10 uint32_t m_nCounter (monotonically increasing LRU clock). GameObject layout: +0x00 vtable (+0x04 Cleanup, +0x08 Reset, +0x98 SetObjectId(const CObjectId&)), +0x08 CObjectId m_id (32-bit bit-packed handle with runtime-loaded mask/shift globals). Behavior and edge cases: (1) If m_nCount == 0, reports an assertion/error via global engine logger ([g_pEngine+0x8]) at source line 0x3dc (988) and returns NULL. (2) Scans [m_nStart, m_nStart + m_nCount) for the first object whose handle has the free-bit mask set; if all slots are in use, scans m_pTimestamps for the minimum unsigned timestamp to evict the LRU slot. (3) Records m_pTimestamps[slot] = m_nCounter; if m_nCounter == 0xFFFFFFFF, computes [minVal, maxVal] across the slice, clamps minVal >= 0x80000000, subtracts minVal saturating at 0 for every entry, resets m_nCounter = maxVal - minVal, and increments m_nCounter. (4) Constructs a fresh CObjectId initialized to g_InvalidId, copies type and subtype fields from the reused object, clears the static and free flags, encodes the relative index (slot - m_nStart), and increments the generation counter (starting from 0 if the previous handle had the static flag set). (5) Invokes obj->Cleanup(), obj->Reset(), and obj->SetObjectId(newId), then returns obj. ABI/codegen notes: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /G7); passing const uint32_t& to CObjectId setters with while-loops in the wraparound pass and separate generation increment reproduces the exact 210-instruction schedule, stack frame (0xc), load-folded AND operands, and redundant ebp reload at L177.
 */

#include "je_common.h"

extern uint32_t g_InvalidId;
extern uint32_t g_FreeMask;
extern uint32_t g_TypeMask;
extern uint32_t g_TypeShift;
extern uint32_t g_SubTypeMask;
extern uint32_t g_SubTypeShift;
extern uint32_t g_StaticMask;
extern uint32_t g_Flag4Mask;
extern uint32_t g_StaticIndexShift;
extern uint32_t g_StaticIndexMask;
extern uint32_t g_DynIndexShift;
extern uint32_t g_DynIndexMask;
extern uint32_t g_GenMask;
extern uint32_t g_GenShift;

struct ErrorLogger {
    void Report(int line, const char* file, const char* msg);
};

struct EngineSystem {
    uint32_t m_pad0;
    uint32_t m_pad4;
    ErrorLogger* m_pLogger;
};

extern EngineSystem* g_pEngine;

class CObjectId {
public:
    uint32_t m_nValue;

    CObjectId() : m_nValue(g_InvalidId) {}

    bool IsFree() const { return (m_nValue & g_FreeMask) != 0; }

    uint32_t GetType() const { return (g_TypeMask & m_nValue) >> g_TypeShift; }
    void SetType(const uint32_t& val) {
        if (m_nValue == g_InvalidId) m_nValue = 0;
        m_nValue = (m_nValue & ~g_TypeMask) | ((val << g_TypeShift) & g_TypeMask);
    }

    uint32_t GetSubType() const { return (g_SubTypeMask & m_nValue) >> g_SubTypeShift; }
    void SetSubType(const uint32_t& val) {
        if (m_nValue == g_InvalidId) m_nValue = 0;
        m_nValue = (m_nValue & ~g_SubTypeMask) | ((val << g_SubTypeShift) & g_SubTypeMask);
    }

    void SetStatic(bool bStatic) {
        if (m_nValue == g_InvalidId) m_nValue = 0;
        if (bStatic) m_nValue |= g_StaticMask; else m_nValue &= ~g_StaticMask;
    }

    void SetFlag4(bool bFlag) {
        if (m_nValue == g_InvalidId) m_nValue = 0;
        if (bFlag) m_nValue |= g_Flag4Mask; else m_nValue &= ~g_Flag4Mask;
    }

    void SetIndex(const uint32_t& idx) {
        if (m_nValue == g_InvalidId) m_nValue = 0;
        if (m_nValue & g_StaticMask) {
            m_nValue = (m_nValue & ~g_StaticIndexMask) | ((idx << g_StaticIndexShift) & g_StaticIndexMask);
        } else {
            m_nValue = (m_nValue & ~g_DynIndexMask) | ((idx << g_DynIndexShift) & g_DynIndexMask);
        }
    }

    uint32_t GetGeneration() const {
        return (m_nValue & g_StaticMask) ? 0 : ((m_nValue & g_GenMask) >> g_GenShift);
    }

    void SetGeneration(const uint32_t& gen) {
        if (m_nValue == g_InvalidId) m_nValue = 0;
        if (!(m_nValue & g_StaticMask)) {
            m_nValue = (m_nValue & ~g_GenMask) | ((gen << g_GenShift) & g_GenMask);
        }
    }
};

class GameObject {
public:
    virtual void VFunc00();
    virtual void Cleanup();
    virtual void Reset();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void SetObjectId(const CObjectId& id);

    uint32_t m_pad04;
    CObjectId m_id;
};

class ObjectPool {
public:
    GameObject** m_pObjects;
    uint32_t m_nStart;
    uint32_t m_nCount;
    uint32_t* m_pTimestamps;
    uint32_t m_nCounter;

    GameObject* sub_00460df0();
};

GameObject* ObjectPool::sub_00460df0() {
    if (m_nCount == 0) {
        g_pEngine->m_pLogger->Report(0x3dc, "BioWare_GameLogic.cpp", "Pool empty");
        return 0;
    }

    uint32_t end = m_nStart + m_nCount;
    CObjectId newId;

    uint32_t slot = end;
    for (uint32_t i = m_nStart; i < end; ++i) {
        if (m_pObjects[i]->m_id.IsFree()) {
            slot = i;
            break;
        }
    }

    if (slot == end) {
        uint32_t bestSlot = m_nStart;
        uint32_t minTime = m_pTimestamps[m_nStart];
        for (uint32_t i = m_nStart + 1; i < end; ++i) {
            if (m_pTimestamps[i] < minTime) {
                minTime = m_pTimestamps[i];
                bestSlot = i;
            }
        }
        slot = bestSlot;
    }

    m_pTimestamps[slot] = m_nCounter;
    if (m_nCounter == 0xffffffff) {
        uint32_t minVal = m_pTimestamps[m_nStart];
        uint32_t maxVal = minVal;
        uint32_t i = m_nStart;
        while (i < end) {
            uint32_t val = m_pTimestamps[i];
            if (val < minVal) {
                minVal = val;
            } else if (val > maxVal) {
                maxVal = val;
            }
            ++i;
        }
        if (minVal <= 0x80000000) {
            minVal = 0x80000000;
        }
        i = m_nStart;
        while (i < end) {
            if (minVal < m_pTimestamps[i]) {
                m_pTimestamps[i] -= minVal;
            } else {
                m_pTimestamps[i] = 0;
            }
            ++i;
        }
        m_nCounter = maxVal - minVal;
    }
    ++m_nCounter;

    GameObject* obj = m_pObjects[slot];
    newId.SetType(obj->m_id.GetType());
    newId.SetSubType(obj->m_id.GetSubType());
    newId.SetStatic(false);
    newId.SetFlag4(false);
    newId.SetIndex(slot - m_nStart);
    uint32_t gen = obj->m_id.GetGeneration();
    ++gen;
    newId.SetGeneration(gen);

    obj->Cleanup();
    obj->Reset();
    obj->SetObjectId(newId);
    return obj;
}
