// Function: je_ui_00438a00
// Address:  0x00438a00 (1192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:13:30.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00438a00
/*
 * Notes:
 * Exact clean-room match for je_ui_00438a00.
 */

#include "je_common.h"
#include <stdlib.h>

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t m_pad00;
    uint32_t m_pad04;
    AssertLogger *m_pLogger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct MoveRecord {
    uint8_t m_pad00[0x18];
    int32_t m_nPower;
    uint8_t m_pad1c[0x24];
    int32_t m_nMoveType;
    uint8_t m_pad44[0x2c];
    int32_t m_nSpecialFlag;
};

struct MoveDatabase {
    MoveRecord *GetRecord(int32_t itemId);
};

struct MoveSubInfo {
    uint8_t m_pad00[0x10];
    int32_t m_nSubType;
};

struct StyleMove {
    uint8_t m_pad00[0x0c];
    uint32_t m_nReqFlags;
    uint8_t m_pad10[0x0c];
    int32_t m_nCost;
    uint8_t m_pad20[0x0c];
    int32_t m_nState;
};

struct StyleList {
    StyleMove *m_pMoves;
    int32_t m_nMoveCount;
    uint32_t m_pad08;
    MoveDatabase *m_pDatabase;
    uint8_t m_pad10[0x0c];
    int32_t m_bUseOffset;

    int32_t IsMoveValid(int32_t index);
    MoveSubInfo *GetMoveSubInfo(int32_t index);

    StyleMove &operator[](int32_t index) {
        if (index < 0 || index >= m_nMoveCount) {
            g_pAssertSystem->m_pLogger->Report(0x251, g_szAssertFile, 0);
        }
        return m_pMoves[index];
    }
};

struct StyleSlot {
    StyleList *m_pStyleList;
    uint8_t m_pad04[0xb8];
};

struct OffsetInfo {
    uint32_t m_pad00;
    int32_t m_nBaseOffset;
};

struct StyleTable {
    StyleSlot *m_pSlots;
    uint32_t m_nCount;
    OffsetInfo *m_pOffsetInfo;

    StyleList *GetStyleList(uint32_t idx) {
        if (idx < m_nCount) {
            return m_pSlots[idx].m_pStyleList;
        }
        return 0;
    }
};

struct StyleManager {
    uint8_t m_pad00[0x4c];
    StyleTable m_table;

    int32_t GetItemId(int32_t index, int32_t styleIdx);
};

static inline int32_t GetMovePower(StyleManager *mgr, int32_t styleIdx, int32_t itemId) {
    return mgr->m_table.GetStyleList((uint32_t)styleIdx) ? mgr->m_table.GetStyleList((uint32_t)styleIdx)->m_pDatabase->GetRecord(itemId)->m_nPower : 0;
}
static inline int32_t GetMoveSpecialFlag(StyleManager *mgr, int32_t styleIdx, int32_t itemId) {
    return mgr->m_table.GetStyleList((uint32_t)styleIdx) ? mgr->m_table.GetStyleList((uint32_t)styleIdx)->m_pDatabase->GetRecord(itemId)->m_nSpecialFlag : 0;
}
static inline int32_t GetMoveType(StyleManager *mgr, int32_t styleIdx, int32_t itemId) {
    return mgr->m_table.GetStyleList((uint32_t)styleIdx) ? mgr->m_table.GetStyleList((uint32_t)styleIdx)->m_pDatabase->GetRecord(itemId)->m_nMoveType : 0;
}

struct GameSubsystem {
    uint8_t m_pad00[0x0c];
    StyleManager *m_pStyleMgr;
};

struct GameApp {
    uint8_t m_pad00[0xac];
    GameSubsystem *m_pSub;
};

extern GameApp *g_pApp;

struct BitFlags {
    uint32_t m_bits;
    BitFlags(const BitFlags &o) : m_bits(o.m_bits) {}
};

struct OwnerStats {
    uint32_t m_pad00;
    uint32_t m_pad04;
    BitFlags m_knownFlags;
};

struct MenuOwner {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70();
    virtual int32_t GetSelectedStyle();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78();
    virtual OwnerStats *GetOwnerStats();
};

struct CombatStyleMenu {
    uint32_t m_pad00;
    MenuOwner *m_pOwner;
    uint8_t m_pad08[0x88];
    int32_t m_nRangeLow;
    int32_t m_nRangeHigh;
    float m_fAvgVal;
    float m_fAvgValPlusOne;
    int32_t m_bHasSpecial;
    int32_t m_nMinCost;
    uint8_t m_padA8[0xc0];
    int32_t m_nMode;

    float ComputeItemMetric(int32_t itemId, int32_t styleIdx);
    void sub_00438a00();
};

void CombatStyleMenu::sub_00438a00() {
    int32_t minPower = 100000;
    int32_t maxPower = -100000;
    float metricSum = 0.0f;
    int32_t metricCount = 0;

    int32_t styleIdx = m_pOwner->GetSelectedStyle();
    if (styleIdx < 0) {
        m_nMinCost = 0;
        m_nRangeLow = 0;
        m_nRangeHigh = 0;
        m_fAvgVal = 0.0f;
        m_fAvgValPlusOne = 0.0f;
        return;
    }

    StyleTable *table = &g_pApp->m_pSub->m_pStyleMgr->m_table;
    int32_t moveCount = table->GetStyleList((uint32_t)styleIdx)->m_nMoveCount;
    BitFlags knownFlags = m_pOwner->GetOwnerStats()->m_knownFlags;

    m_bHasSpecial = 0;
    m_nMinCost = 0x7fffffff;

    for (int32_t i = 0; i < moveCount; ++i) {
        if (table->GetStyleList((uint32_t)styleIdx)->IsMoveValid(i)) {
            GameSubsystem *pSub = g_pApp->m_pSub;
            int32_t itemId = pSub->m_pStyleMgr->GetItemId(i, styleIdx);
            if (table->GetStyleList((uint32_t)styleIdx)->m_bUseOffset != 0) {
                itemId += table->m_pOffsetInfo->m_nBaseOffset;
            }

            int32_t power = GetMovePower(g_pApp->m_pSub->m_pStyleMgr, styleIdx, itemId);
            int32_t specialFlag = GetMoveSpecialFlag(g_pApp->m_pSub->m_pStyleMgr, styleIdx, itemId);
            int32_t moveType = GetMoveType(g_pApp->m_pSub->m_pStyleMgr, styleIdx, itemId);

            int32_t state = (*table->GetStyleList((uint32_t)styleIdx))[i].m_nState;
            uint32_t reqFlags = (*table->GetStyleList((uint32_t)styleIdx))[i].m_nReqFlags;

            if (moveType == 0xb || moveType == 0xc || moveType == 0xd || moveType == 0x11) {
                if ((reqFlags & knownFlags.m_bits) == reqFlags) {
                    if (state > 0 || specialFlag == -1) {
                        if (power < minPower) {
                            minPower = power;
                        }
                        if (power > maxPower) {
                            maxPower = power;
                        }
                        if (moveType == 0x11) {
                            m_bHasSpecial = 1;
                        }
                        int32_t cost = (*table->GetStyleList((uint32_t)styleIdx))[i].m_nCost;
                        if (cost > 0 && cost < m_nMinCost) {
                            m_nMinCost = cost;
                        }
                        if (moveType != 0x11) {
                            int32_t mode = m_nMode;
                            if (table->GetStyleList((uint32_t)styleIdx)->GetMoveSubInfo(i)->m_nSubType == 0x101 && mode != 1) goto skip_m;
                            float v = ComputeItemMetric(itemId, styleIdx);
                            metricSum += v;
                            metricCount++;
                            skip_m:;
                        }
                    }
                }
            }
        }
    }

    if (m_nMinCost == 0x7fffffff) {
        m_nMinCost = 0;
    }

    if (minPower == 100000 && maxPower == -100000) {
        minPower = 0;
        maxPower = 0;
    }

    float stepF = (abs(maxPower) - abs(minPower)) * 0.3333333f;
    m_nRangeLow = minPower + (int32_t)stepF;
    m_nRangeHigh = m_nRangeLow + (int32_t)stepF + 1;

    if (metricCount <= 1) {
        metricCount = 1;
    }
    m_fAvgVal = metricSum / (float)metricCount;
    m_fAvgValPlusOne = m_fAvgVal + 1.0f;
}
