// Function: je_ai_00424c30
// Address:  0x00424c30 (469 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:07:08.980Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00424c30
/*
 * Notes:
 * CServerEffectFactory::CreateEffectFrom2DA(int nEffectRow, int nParam) constructs and initializes a 0x100-byte CGameEffect instance from 2DA table index 6 (effect definitions).
 * 
 * Parameters & Key Offsets:
 * - Stack arguments (`ret 0x8`): `nEffectRow` (`+0x04`, 1-based row index in 2DA table 6; returns null if `<= 0`) and `nParam` (`+0x08`, secondary row or integer parameter).
 * - `CGameEffect` (`sizeof == 0x100`) fields populated: `m_nType` (`uint16_t` at `+0x08`), `m_nSubType` (`uint16_t` at `+0x0a`, low 3 bits hold duration type masked with `0xfff8`), `m_n2DA` (`int` at `+0xd4`), `m_nRow` (`int` at `+0xd8`), and `m_bExpose` (`int` at `+0xec`).
 * 
 * Algorithm & Edge Cases:
 * - If `nEffectRow > 0`, allocates `new CGameEffect(1)` and fetches 2DA table 6 via `g_pRules->m_p2DArrays->Get2DA(6)`.
 * - Queries `"2DA"` into `m_n2DA`, then queries `"Row"`: if `nRow > 0`, stores `m_nRow = nRow` and calls `pEffect->SetInteger(0, nParam)`; otherwise stores `m_nRow = nParam`.
 * - Queries `"EffectID"` into `m_nType`; if `nEffectId == 0x10` or `nEffectRow == 0x6c`, sets `m_bExpose = 1`.
 * - Queries `"DurationType"` and writes it into the low 3 bits of `m_nSubType` (`(m_nSubType & 0xfff8) | nDurationType`), then returns `pEffect`.
 * 
 * Codegen Notes:
 * - `new CGameEffect(1)` plus four implicit 12-byte `CExoString` temporaries create a 5-state SEH unwind frame (`sub esp, 0x28`), shrink-wrapping `ebp`/`edi` pushes past the `nEffectRow <= 0` guard and reusing the dead `nEffectRow` stack slot for `nEffectId`.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CExoStringObj(const char* szSource);
    ~CExoStringObj();
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoStringObj& sColumn, int* pnValue);
};

class C2DAManager {
public:
    C2DA* Get2DA(int nIndex);
};

class CRules {
public:
    C2DAManager* m_p2DArrays;
};

extern CRules* g_pRules;

class CGameEffect {
public:
    unsigned char m_pad00[0x8];
    uint16_t m_nType;
    uint16_t m_nSubType;
    unsigned char m_pad0c[0xc8];
    int m_n2DA;
    int m_nRow;
    unsigned char m_pad0dc[0x10];
    int m_bExpose;
    unsigned char m_pad0f0[0x10];

    CGameEffect(int bCreateDefault);
    void SetInteger(int nIndex, int nValue);
};

class CServerEffectFactory {
public:
    CGameEffect* CreateEffectFrom2DA(int nEffectRow, int nParam);
};

CGameEffect* CServerEffectFactory::CreateEffectFrom2DA(int nEffectRow, int nParam) {
    CGameEffect* pEffect = 0;
    if (nEffectRow > 0) {
        pEffect = new CGameEffect(1);
        C2DA* p2DA = g_pRules->m_p2DArrays->Get2DA(6);

        int n2DA = 0;
        p2DA->GetINTEntry(nEffectRow, "2DA", &n2DA);
        pEffect->m_n2DA = n2DA;

        int nRow = 0;
        p2DA->GetINTEntry(nEffectRow, "Row", &nRow);
        if (nRow > 0) {
            pEffect->m_nRow = nRow;
            pEffect->SetInteger(0, nParam);
        } else {
            pEffect->m_nRow = nParam;
        }

        int nEffectId = 0;
        p2DA->GetINTEntry(nEffectRow, "EffectID", &nEffectId);
        pEffect->m_nType = (uint16_t)nEffectId;
        if (nEffectId == 0x10 || nEffectRow == 0x6c) {
            pEffect->m_bExpose = 1;
        }

        int nDurationType = 0;
        p2DA->GetINTEntry(nEffectRow, "DurationType", &nDurationType);
        pEffect->m_nSubType = (uint16_t)((pEffect->m_nSubType & 0xfff8) | nDurationType);
    }
    return pEffect;
}
