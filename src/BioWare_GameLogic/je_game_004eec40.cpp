// Function: je_game_004eec40
// Address:  0x004eec40 (514 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:43:52.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004eec40
/*
 * Notes:
 * Function Purpose: CCreature::sub_004eec40 (0x004eec40, 514 B) performs a single character/creature level-up. It first queries g_pRules->GetXPRequired(m_nLevel + 1) (je_crt_00469f40) and compares the unsigned XP requirement against m_nXP (+0x808), returning 0 immediately if XP is insufficient. On level-up it increments m_nLevel (+0x846) and three 32-bit stat/attribute counters at +0x93c, +0x940, and +0x944 by 1. It then increases base max Health (vtable +0xe0 / +0xf0) and current Health (+0x470 via je_crt_004c8da0) by 10, base max Chi (vtable +0xe4 / +0xf4) and current Chi (+0x478 via je_crt_004bb980) by 10, and the Focus pool subobject (+0x484, float max at +0x488 via je_crt_00456730) by 10.0f, while adding 3 to the points counter at +0x958. Next, it looks up 2DA table index 28 (0x1c, offset 0x70 in C2DA* array at m_pList+0x4 with bounds-check assert line 0x72b via je_res_006531f0), clamps row = m_nLevel to GetCount() - 1 (vtable +0x8 on C2DA+0x1c), reads column 0 via GetIntEntry (je_res_00658500), and adds the result to +0x83c. Finally it loops i = 0..12 calling je_anim_004ec500(i, m_nLevel, 1) and returns 1.
 * 
 * ABI & Codegen: Uses __thiscall (this in ECX, 0 stack args, 12-byte local frame for 2-byte FPU CW save, 4-byte FPU int conversion temp, and 4-byte out-param bonus). Passing m_nLevel + 1 inline to a uint8_t parameter avoids a stack spill and matches MSVC .NET 2003 /O2 /G7 register allocation, inline fnstcw/fldcw/fistp truncation for (float)((int)val + 10), and the mov edi,edi loop alignment NOP.
 * 
 * Edge Cases: m_nLevel + 1 wraps modulo 256 if level reaches 255; current Health and Chi are truncated to int before adding 10; 2DA row lookup is safely clamped to GetCount() - 1 when m_nLevel exceeds the table height, while an out-of-bounds table array index (< 29 tables) triggers the error reporter before dereferencing m_pData[28].
 */

#include "je_common.h"

struct CLogger {
    void ReportError(int32_t line, const char* file, int32_t flag);
};

struct CAppError {
    uint8_t pad0[8];
    CLogger* m_pLogger;
};

extern CAppError* g_pAppError;

struct C2DARows {
    virtual void vfn0();
    virtual void vfn1();
    virtual int32_t GetCount();
};

struct C2DA {
    uint8_t pad0[0x1c];
    C2DARows m_Rows;
    void GetIntEntry(int32_t row, int32_t col, int32_t* outVal);
};

struct C2DAArray {
    int32_t m_nCount;
    int32_t m_nAlloc;
    C2DA** m_pData;

    C2DA*& operator[](int32_t idx) {
        if (m_nCount <= idx) {
            g_pAppError->m_pLogger->ReportError(0x72b, "array", 0);
        }
        return m_pData[idx];
    }
};

struct C2DAList {
    uint32_t m_pad0;
    C2DAArray m_aTables;
};

struct C2DAManager {
    C2DAList* m_pList;
};

extern C2DAManager* g_p2DAManager;

struct CRules {
    uint32_t GetXPRequired(uint8_t level);
};

extern CRules* g_pRules;

struct CFocusPool {
    float m_fCurrent;
    float m_fMax;
    void SetFocus(float val, int32_t flag);
};

class CCreature {
public:
    virtual void vfn00(); virtual void vfn01(); virtual void vfn02(); virtual void vfn03();
    virtual void vfn04(); virtual void vfn05(); virtual void vfn06(); virtual void vfn07();
    virtual void vfn08(); virtual void vfn09(); virtual void vfn0a(); virtual void vfn0b();
    virtual void vfn0c(); virtual void vfn0d(); virtual void vfn0e(); virtual void vfn0f();
    virtual void vfn10(); virtual void vfn11(); virtual void vfn12(); virtual void vfn13();
    virtual void vfn14(); virtual void vfn15(); virtual void vfn16(); virtual void vfn17();
    virtual void vfn18(); virtual void vfn19(); virtual void vfn1a(); virtual void vfn1b();
    virtual void vfn1c(); virtual void vfn1d(); virtual void vfn1e(); virtual void vfn1f();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn2a(); virtual void vfn2b();
    virtual void vfn2c(); virtual void vfn2d(); virtual void vfn2e(); virtual void vfn2f();
    virtual void vfn30(); virtual void vfn31(); virtual void vfn32(); virtual void vfn33();
    virtual void vfn34(); virtual void vfn35(); virtual void vfn36(); virtual void vfn37();
    virtual int32_t GetBaseMaxHealth();
    virtual int32_t GetBaseMaxChi();
    virtual void vfn3a();
    virtual void vfn3b();
    virtual void SetBaseMaxHealth(int32_t val);
    virtual void SetBaseMaxChi(int32_t val);

    uint8_t pad_004[0x46c];
    float m_fHealth;       // 0x470
    uint8_t pad_474[0x4];
    float m_fChi;          // 0x478
    uint8_t pad_47c[0x8];
    CFocusPool m_Focus;    // 0x484
    uint8_t pad_48c[0x37c];
    uint32_t m_nXP;        // 0x808
    uint8_t pad_80c[0x30];
    int32_t m_nBonus;      // 0x83c
    uint8_t pad_840[0x6];
    uint8_t m_nLevel;      // 0x846
    uint8_t pad_847[0xf5];
    int32_t m_nBody;       // 0x93c
    int32_t m_nSpirit;     // 0x940
    int32_t m_nMind;       // 0x944
    uint8_t pad_948[0x10];
    int32_t m_nStylePts;   // 0x958

    void SetHealth(float val, int32_t flag);
    void SetChi(float val, int32_t flag);
    void UpdateLevelStat(int32_t idx, int32_t level, int32_t flag);
    int32_t sub_004eec40();
};

int32_t CCreature::sub_004eec40() {
    if (g_pRules->GetXPRequired(m_nLevel + 1) > m_nXP) {
        return 0;
    }

    ++m_nLevel;
    ++m_nBody;
    ++m_nSpirit;
    ++m_nMind;

    SetBaseMaxHealth(GetBaseMaxHealth() + 10);
    SetHealth((float)((int32_t)m_fHealth + 10), 0);

    SetBaseMaxChi(GetBaseMaxChi() + 10);
    SetChi((float)((int32_t)m_fChi + 10), 0);

    m_Focus.SetFocus(m_Focus.m_fMax + 10.0f, 1);
    m_nStylePts += 3;

    int32_t row = m_nLevel;
    if (row >= g_p2DAManager->m_pList->m_aTables[28]->m_Rows.GetCount() - 1) {
        row = g_p2DAManager->m_pList->m_aTables[28]->m_Rows.GetCount() - 1;
    }
    int32_t bonus;
    g_p2DAManager->m_pList->m_aTables[28]->GetIntEntry(row, 0, &bonus);
    m_nBonus += bonus;

    for (int32_t i = 0; i < 13; ++i) {
        UpdateLevelStat(i, m_nLevel, 1);
    }

    return 1;
}
