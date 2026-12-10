// Function: je_crt_0050d7a0
// Address:  0x0050d7a0 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:49:37.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050d7a0
/*
 * Notes:
 * CNWSEffectListHandler::OnRemoveStyleModifier handles removal of a combat-style modifier effect from an Aurora server game object, reverting the float delta on all matching style modifier entries attached to a creature.
 * 
 * Parameters and struct layout:
 * - `pObject` (`CNWSObject*`, stack arg 1): target object converted to `CNWSCreature*` via virtual `AsNWSCreature()` at vtable offset `+0x18`.
 * - `pEffect` (`CGameEffect*`, stack arg 2): effect instance with `uint16_t m_nSubType` at `+0x0A` (low 3 bits store duration type) and `uint32_t m_oidCreator` at `+0xD8`.
 * - `CNWSCreature`: holds `CExoArrayList<CNWSCombatStyleModifier*> m_aStyleModifiers` at `+0x464` (`+0x464` count, `+0x468` capacity, `+0x46C` element array). Each `CNWSCombatStyleModifier` stores `int32_t m_nStyleId` at `+0x00`.
 * 
 * Algorithm and side effects:
 * 1. Checks `pEffect->GetDurationType()` (`m_nSubType & 7`) against two global duration-type constants (`0x6f560c` = 2, `0x6f5610` = 4); skips removal work if the effect matches either excluded duration type.
 * 2. Casts `pObject` via `AsNWSCreature()`. If non-null, reads `nStyleId = pEffect->GetInteger(0)`, `oidCreator = pEffect->m_oidCreator`, and `fAmount = pEffect->GetFloat(0)`.
 * 3. Iterates over `pCreature->m_aStyleModifiers` with Aurora bounds-checked `operator[]` (`exobase.h` line `0x72b`). Whenever an entry matches `nStyleId`, invokes `ApplyModifierDelta(oidCreator, fAmount * -1.0f, 0)`.
 * 4. Returns global status `g_nEffectHandlerOk` (`0x6f4e74`).
 * 
 * Compiler codegen notes:
 * - Calling inline `GetDurationType()` (`return m_nSubType & 7;`) keeps the 16-bit `mov ax, WORD PTR [esi+0xa]; and ax, 0x7` instead of narrowing to `mov al`.
 * - Nesting both guards (`if (dur != A && dur != B) { if (pCreature != 0) { ... } }`) before a single `return g_nEffectHandlerOk;` triggers MSVC 7.1's shrink-wrapped 3-tier epilogue layout (`pop ebp/ebx/edi/esi`, `pop edi/esi`, `pop esi`) and overlays `fAmount` onto the dead `pEffect` argument slot (`[esp+0x18]`).
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;
extern uint16_t g_nEffectDurationTypeInstant;
extern uint16_t g_nEffectDurationTypeInnate;
extern int32_t g_nEffectHandlerOk;

template <class T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CNWSCombatStyleModifier {
public:
    int32_t m_nStyleId;

    void ApplyModifierDelta(uint32_t nSourceId, float fDelta, int32_t bNotify);
};

class CNWSCreature {
public:
    unsigned char m_pad00[0x464];
    CExoArrayList<CNWSCombatStyleModifier*> m_aStyleModifiers;
};

class CNWSObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CNWSCreature* AsNWSCreature();
};

class CGameEffect {
public:
    unsigned char m_pad00[0x0A];
    uint16_t m_nSubType;
    uint16_t GetDurationType() const { return m_nSubType & 7; }
    unsigned char m_pad0C[0xCC];
    uint32_t m_oidCreator;

    int32_t GetInteger(int32_t nIndex);
    float GetFloat(int32_t nIndex);
};

class CNWSEffectListHandler {
public:
    int32_t OnRemoveStyleModifier(CNWSObject* pObject, CGameEffect* pEffect);
};

int32_t CNWSEffectListHandler::OnRemoveStyleModifier(CNWSObject* pObject, CGameEffect* pEffect) {
    if (pEffect->GetDurationType() != g_nEffectDurationTypeInstant && pEffect->GetDurationType() != g_nEffectDurationTypeInnate) {
        CNWSCreature* pCreature = pObject->AsNWSCreature();
        if (pCreature != 0) {
            int32_t nStyleId = pEffect->GetInteger(0);
            uint32_t oidCreator = pEffect->m_oidCreator;
            float fAmount = pEffect->GetFloat(0);

            for (int32_t i = 0; i < pCreature->m_aStyleModifiers.m_nCount; ++i) {
                if (pCreature->m_aStyleModifiers[i]->m_nStyleId == nStyleId) {
                    pCreature->m_aStyleModifiers[i]->ApplyModifierDelta(oidCreator, fAmount * -1.0f, 0);
                }
            }
        }
    }

    return g_nEffectHandlerOk;
}
