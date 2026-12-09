// Function: je_crt_004ca550
// Address:  0x004ca550 (514 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:15:07.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ca550
/*
 * Notes:
 * CCreatureNode::OnStyleChanged handles the bookkeeping, duration tracking, visual refresh, event notification, and transformation state transition when a creature switches combat styles (514 bytes, __thiscall with `this` in ECX, 3 stack parameters cleaned via `ret 0xc`).
 * 
 * Key Subsystem & Parameters:
 * - `nNewStyleIndex` (`[esp+0x14]`): target index into `m_aStyles` (`CExoArrayList` at `0x464`).
 * - `nActionParam` (`[esp+0x20]`): combat/style action parameter passed to `ResolveStyleEvent` and attached as event parameter 1.
 * - `nReserved`: third 32-bit stack parameter (unused in this function).
 * - Previous style tracking: when `nNewStyleIndex != m_nCurrentStyleIndex` (`0x584`), if `m_nTransformTimer` (`0x630`) is 0, copies the outgoing style's `m_nStyleId` into `m_nPreviousStyleId` (`0x628`). If `m_nCurrentStyleIndex >= 0` and the outgoing style is non-temporary (sign bit 31 clear), computes `(float)(GetMicroseconds() - m_nStyleStartTime) * 1.0e-6f` using the engine timer (`g_pGameEngine->m_pTimer` at `+0xd0`) and accumulates it into `m_fActiveDuration` (`+0x70`).
 * - Transformation & timestamp update: if `m_nTransformTimer != 0`, invokes `EndTransformStyle(m_nCurrentStyleIndex)`. Refreshes `m_nStyleStartTime` (`0x638`, 64-bit microsecond timestamp).
 * - Active visual refresh: queries `m_activeEffects` (`0x698`) for the primary effect; if present and modifier `0x2a` is absent in `m_modifierList` (`0x678`), invokes virtual slot `0x80` (`AcquireEffectVisual`) with effect params `+0x10`/`+0x14` and `0`, then calls `RefreshVisual()`.
 * - Event dispatch: calls `ResolveStyleEvent(nActionParam, 0)`; when `> 0`, creates event type `0x35` via `g_pGameEngine->GetEventManager()->CreateEvent`, sets int params 1 (`nActionParam`) and 2 (virtual slot `0x11c`, `GetStyleContextId()`), and dispatches via `DispatchStyleEvent(pEvent, 0, 0)`.
 * - Finally reads `m_aStyles[nNewStyleIndex]->m_nTransformType` (`+0x8c`), stores it into `m_nTransformTimer` (`0x630`), and sets `m_bHasTransformStyle` (`0x62c`) to `(nTransformType != 0)`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) pads the vptr to 8 bytes due to `uint64_t m_nStyleStartTime`, allocates an 8-byte stack frame (`sub esp, 0x8`) for the unsigned 64-bit-to-float `fild`/`fchs`/`faddp` conversion, reuses the `nNewStyleIndex` argument stack slot to spill `fElapsed`, and evaluates `GetEventManager()` into `ecx` before pushing `nEventType` (`eax`).
 */

#include "je_common.h"

struct CExoAssertHandler {
    void ReportAssert(int32_t line, const char* file, const char* message);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

struct CGameTimer {
    uint64_t GetMicroseconds();
};

struct CGameEvent {
    void SetIntParam(int32_t nIndex, int32_t nValue);
};

struct CEventManager {
    CGameEvent* CreateEvent(int32_t nEventType, int32_t nSubType);
};

struct CGameEngine {
    uint8_t m_pad00[0xa0];
    CEventManager* m_pEventManager;   // 0xa0
    CEventManager* GetEventManager() { return m_pEventManager; }
    uint8_t m_padA4[0x2c];
    CGameTimer* m_pTimer;             // 0xd0
};

extern CGameEngine* g_pGameEngine;

struct CCombatStyleEntry {
    uint32_t m_nStyleId;              // 0x00
    uint8_t m_pad04[0x6c];
    float m_fActiveDuration;          // 0x70
    uint8_t m_pad74[0x18];
    int32_t m_nTransformType;         // 0x8c

    int32_t IsStandardStyle() const {
        return (~(m_nStyleId >> 31)) & 1;
    }
};

struct CStyleArray {
    int32_t m_nCount;
    int32_t m_nAllocated;
    CCombatStyleEntry** m_pElements;

    CCombatStyleEntry*& operator[](int32_t index) {
        if (index < 0 || index >= m_nCount) {
            g_pExoBase->m_pAssertHandler->ReportAssert(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElements[index];
    }

    CCombatStyleEntry*& GetStyleRef(int32_t index);
};

struct CModifierList {
    int32_t HasModifier(int32_t nModifierId);
};

struct CActiveEffectEntry {
    uint8_t m_pad00[0x10];
    int32_t m_nParamA;                // 0x10
    int32_t m_nParamB;                // 0x14
};

struct CActiveEffectSet {
    CActiveEffectEntry* GetPrimaryEffect();
};

struct CVisualEffectInstance {
    void RefreshVisual();
};

struct CCreatureNode {
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual CVisualEffectInstance* AcquireEffectVisual(int32_t nParamA, int32_t nParamB, int32_t bFlag); // 0x80
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual int32_t GetStyleContextId(); // 0x11c

    uint8_t m_pad008[0x45c];
    CStyleArray m_aStyles;             // 0x464
    uint8_t m_pad470[0x114];
    int32_t m_nCurrentStyleIndex;      // 0x584
    uint8_t m_pad588[0xa0];
    uint32_t m_nPreviousStyleId;       // 0x628
    int32_t m_bHasTransformStyle;      // 0x62c
    int32_t m_nTransformTimer;         // 0x630
    uint8_t m_pad634[0x4];
    uint64_t m_nStyleStartTime;        // 0x638
    uint8_t m_pad640[0x38];
    CModifierList m_modifierList;      // 0x678
    uint8_t m_pad679[0x1f];
    CActiveEffectSet m_activeEffects;  // 0x698

    void EndTransformStyle(int32_t nStyleIndex);
    int32_t ResolveStyleEvent(int32_t nActionParam, int32_t bFlag);
    void DispatchStyleEvent(CGameEvent* pEvent, int32_t nArgA, int32_t nArgB);

    void OnStyleChanged(int32_t nNewStyleIndex, int32_t nActionParam, int32_t nReserved);
};

void CCreatureNode::OnStyleChanged(int32_t nNewStyleIndex, int32_t nActionParam, int32_t nReserved) {
    if (nNewStyleIndex != m_nCurrentStyleIndex) {
        if (m_nTransformTimer == 0) {
            m_nPreviousStyleId = m_aStyles.GetStyleRef(m_nCurrentStyleIndex)->m_nStyleId;
        }
        if (m_nCurrentStyleIndex >= 0 && m_aStyles[m_nCurrentStyleIndex]->IsStandardStyle()) {
            uint64_t nNow = g_pGameEngine->m_pTimer->GetMicroseconds();
            float fElapsed = (float)(nNow - m_nStyleStartTime) * 1.0e-6f;
            m_aStyles.GetStyleRef(m_nCurrentStyleIndex)->m_fActiveDuration += fElapsed;
        }
    }

    if (m_nTransformTimer != 0) {
        EndTransformStyle(m_nCurrentStyleIndex);
    }

    m_nStyleStartTime = g_pGameEngine->m_pTimer->GetMicroseconds();

    CActiveEffectEntry* pEffect = m_activeEffects.GetPrimaryEffect();
    if (pEffect != NULL && !m_modifierList.HasModifier(0x2a)) {
        int32_t nParamA = pEffect->m_nParamA;
        int32_t nParamB = pEffect->m_nParamB;
        AcquireEffectVisual(nParamA, nParamB, 0)->RefreshVisual();
    }

    int32_t nEventType = ResolveStyleEvent(nActionParam, 0);
    if (nEventType > 0) {
        CGameEvent* pEvent = g_pGameEngine->GetEventManager()->CreateEvent(0x35, nEventType);
        pEvent->SetIntParam(1, nActionParam);
        pEvent->SetIntParam(2, GetStyleContextId());
        DispatchStyleEvent(pEvent, 0, 0);
    }

    int32_t nTransformType = m_aStyles[nNewStyleIndex]->m_nTransformType;
    m_nTransformTimer = nTransformType;
    m_bHasTransformStyle = (nTransformType != 0);
}
