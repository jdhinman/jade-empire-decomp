// Function: je_crt_004c8750
// Address:  0x004c8750 (551 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:11:28.911Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c8750
/*
 * Notes:
 * CCreatureNode::SaveStyles serializes a creature's combat styles and active/previous style state into a GFF resource structure (551 bytes, __thiscall with `this` in ECX, `pResGFF` at `[esp+0x20]`, `pStruct` at `[esp+0x24]`, returning `int32_t` success flag via `ret 0x8`).
 * 
 * Key Subsystem & Parameters:
 * - Initializes stack-local `CResList` (8 bytes, both words set to `0xffffffff` at `esp+0x14..0x18`) and `CResStruct` (4 bytes, initialized to `0xffffffff` at `esp+0x10`).
 * - Pre-save transformation cleanup: when `m_nTransformTimer` (`0x630`) > 0, checks `m_bInTransformedMode` (`0x588`). If transformed, dispatches event `0x57` (`TriggerTransformEvent(0x57, 1, -1, 0x40000000)`) and calls `RestoreTransformedStyle`. Otherwise calls `EndTransformStyle(m_nCurrentStyleIndex)` (`0x584`), scans `m_aStyles` (`CExoArrayList` at `0x464`) for the entry whose `m_nStyleId` matches `m_nPreviousStyleId` (`0x628`), and sets `m_nCurrentStyleIndex` to that index if found and non-temporary (sign bit 31 clear), falling back to index `0`.
 * - GFF field writes: unconditionally writes `"PreviousStyleId"` (`m_nPreviousStyleId`) via `CResGFF::WriteFieldDWORD`. Then writes `"CurrentStyleId"` using either `m_aStyles[m_nCurrentStyleIndex]->m_nStyleId` (when `m_nCurrentStyleIndex != -1`) or sentinel `0x80000000`.
 * - Style list serialization: if `"CurrentStyleId"` and `CResGFF::AddList(&listStyles, pStruct, "Styles")` both succeed, iterates all entries in `m_aStyles`. Any entry with bit 31 clear (`(~(m_nStyleId >> 31)) & 1`) allocates a child struct via `CResGFF::AddStruct(&structStyle, &listStyles, 0)` and invokes `SaveStyle(pResGFF, &structStyle)`; failed struct creation clears `bResult` to `0` while continuing iteration.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Ob2 /Oy) shares the `or eax, 0xffffffff` sentinel across both `CResList` and `CResStruct` initializers, merges the tail of both `"CurrentStyleId"` `WriteFieldDWORD` calls, emits `shr reg, 0x1f; not reg; test reg8, 1` for the 32-bit `IsStandardStyle` return value, and consolidates early failure exits into a single `xor eax, eax; ret 0x8` epilogue when the serialization loop sits inside `if (bResult && AddList(...))`.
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

struct CResStruct {
    uint32_t m_nId;
    CResStruct() : m_nId(0xffffffff) {}
};

struct CResList {
    uint32_t m_nField0;
    uint32_t m_nField4;
    CResList() : m_nField0(0xffffffff), m_nField4(0xffffffff) {}
};

struct CResGFF {
    int32_t WriteFieldDWORD(CResStruct* pStruct, uint32_t nValue, const char* szLabel);
    int32_t AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    int32_t AddStruct(CResStruct* pStruct, CResList* pList, uint32_t nStructId);
};

struct CCombatStyleEntry {
    uint32_t m_nStyleId;

    int32_t IsStandardStyle() const {
        return (~(m_nStyleId >> 31)) & 1;
    }

    void SaveStyle(CResGFF* pResGFF, CResStruct* pStruct);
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

struct CCreatureNode {
    uint8_t m_pad000[0x464];
    CStyleArray m_aStyles;             // 0x464
    uint8_t m_pad470[0x114];
    int32_t m_nCurrentStyleIndex;      // 0x584
    int32_t m_bInTransformedMode;      // 0x588
    uint8_t m_pad58c[0x9c];
    uint32_t m_nPreviousStyleId;       // 0x628
    uint8_t m_pad62c[0x4];
    int32_t m_nTransformTimer;         // 0x630

    void TriggerTransformEvent(int32_t nEvent, int32_t nFlag, int32_t nParam, uint32_t nMask);
    void RestoreTransformedStyle();
    void EndTransformStyle(int32_t nStyleIndex);

    int32_t SaveStyles(CResGFF* pResGFF, CResStruct* pStruct);
};

int32_t CCreatureNode::SaveStyles(CResGFF* pResGFF, CResStruct* pStruct) {
    CResList listStyles;
    CResStruct structStyle;

    if (m_nTransformTimer > 0) {
        if (m_bInTransformedMode != 0) {
            TriggerTransformEvent(0x57, 1, -1, 0x40000000);
            RestoreTransformedStyle();
        } else {
            EndTransformStyle(m_nCurrentStyleIndex);
            int32_t i;
            for (i = 0; i < m_aStyles.m_nCount; i++) {
                if (m_aStyles[i]->m_nStyleId == m_nPreviousStyleId) {
                    break;
                }
            }
            if (i != m_aStyles.m_nCount && m_aStyles.GetStyleRef(i)->IsStandardStyle()) {
                m_nCurrentStyleIndex = i;
            } else {
                m_nCurrentStyleIndex = 0;
            }
        }
    }

    pResGFF->WriteFieldDWORD(pStruct, m_nPreviousStyleId, "PreviousStyleId");

    int32_t bResult;
    if (m_nCurrentStyleIndex != -1) {
        bResult = pResGFF->WriteFieldDWORD(pStruct, m_aStyles[m_nCurrentStyleIndex]->m_nStyleId, "CurrentStyleId");
    } else {
        bResult = pResGFF->WriteFieldDWORD(pStruct, 0x80000000, "CurrentStyleId");
    }

    if (bResult && pResGFF->AddList(&listStyles, pStruct, "Styles")) {
        for (int32_t i = 0; i < m_aStyles.m_nCount; i++) {
            if (m_aStyles[i]->IsStandardStyle()) {
                if (pResGFF->AddStruct(&structStyle, &listStyles, 0)) {
                    m_aStyles[i]->SaveStyle(pResGFF, &structStyle);
                } else {
                    bResult = 0;
                }
            }
        }
        return bResult;
    }
    return 0;
}
