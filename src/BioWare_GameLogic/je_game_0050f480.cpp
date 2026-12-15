// Function: je_game_0050f480
// Address:  0x0050f480 (426 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:28:49.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f480
/*
 * Notes:
 * CGameEffect::CGameEffect(int32_t bCreateNewId) constructs an Aurora engine gameplay effect instance (0x100 bytes), initializing its unique 64-bit effect ID, creator/target object IDs, string slots, and parameter arrays.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGameEffect* (0x100 bytes):
 *   - +0x00: uint64_t m_nID (assigned from post-incremented global g_nNextEffectId at 0x75b4e0 when bCreateNewId == 1, else 0)
 *   - +0x08 / +0x0a: uint16_t m_nType, m_nSubType (0)
 *   - +0x0c..+0x14: m_fDuration, m_nExpiryCalendarDay, m_nExpiryTimeOfDay (0)
 *   - +0x18: CObjectId m_oidCreator (default-constructed from g_oidInvalid 0x6e832c, then set to 0xFFFFFFFF)
 *   - +0x1c: int32_t m_nSpellId (-1); +0x20: m_bShowIcon (0); +0x24 / +0x28: set to bCreateNewId; +0x2c: m_bExpose (1)
 *   - +0x38..+0x57: int32_t m_nIntegers[8] (zeroed via 32-byte intrinsic memset)
 *   - +0x58..+0x67: int32_t m_fFloats[4] (zeroed via 16-byte intrinsic memset)
 *   - +0x68..+0xaf: CExoString m_sStrings[6] (constructed via __ehvec_ctor, then assigned "" in a 6-iteration loop)
 *   - +0xb0..+0xbf: CObjectId m_oidObjects[4] (default-constructed from g_oidInvalid, then set to 0xFFFFFFFF)
 *   - +0xc0..+0xd0 & +0xe0..+0xff: zeroed; +0xd4..+0xdc: set to -1.
 * - bCreateNewId ([esp+0x24]): 1 to allocate a fresh 64-bit effect ID, 0 to leave m_nID = 0.
 * 
 * Codegen Details:
 * - Member constructors for m_oidCreator, m_sStrings[6] (__ehvec_ctor under fs:0x0 EH), and unrolled m_oidObjects[4] run before the body; intrinsic memset on m_nIntegers and m_fFloats matches all 114/114 instructions exactly.
 */

#include <string.h>

extern uint32_t g_oidInvalid;

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {
        m_nId = g_oidInvalid;
    }

    CObjectId& operator=(uint32_t nId) {
        m_nId = nId;
        return *this;
    }
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* pszText);
};

extern uint64_t g_nNextEffectId;

class CGameEffect {
public:
    uint64_t m_nID;
    uint16_t m_nType;
    uint16_t m_nSubType;
    int32_t m_fDuration;
    uint32_t m_nExpiryCalendarDay;
    uint32_t m_nExpiryTimeOfDay;
    CObjectId m_oidCreator;
    int32_t m_nSpellId;
    int32_t m_bShowIcon;
    int32_t m_nParam24;
    int32_t m_nParam28;
    int32_t m_bExpose;
    int32_t m_nParam30;
    int32_t m_nParam34;
    int32_t m_nIntegers[8];
    int32_t m_fFloats[4];
    CExoString m_sStrings[6];
    CObjectId m_oidObjects[4];
    int32_t m_bSkipOnLoad;
    int32_t m_nParamC4;
    int32_t m_nParamC8;
    int32_t m_nParamCC;
    int32_t m_nParamD0;
    int32_t m_nParamD4;
    int32_t m_nParamD8;
    int32_t m_nParamDC;
    int32_t m_nExtraInts[8];

    CGameEffect(int32_t bCreateNewId);
};

CGameEffect::CGameEffect(int32_t bCreateNewId) {
    if (bCreateNewId == 1) {
        m_nID = g_nNextEffectId++;
    } else {
        m_nID = 0;
    }

    m_nParam24 = bCreateNewId;
    m_nParam28 = bCreateNewId;
    m_bSkipOnLoad = 0;
    m_nType = 0;
    m_nSubType = 0;
    m_fDuration = 0;
    m_nExpiryCalendarDay = 0;
    m_nExpiryTimeOfDay = 0;
    m_oidCreator = 0xFFFFFFFF;
    m_nSpellId = -1;
    m_bExpose = 1;
    m_nParam30 = 0;
    m_nParam34 = 0;
    m_nParamC4 = 0;
    m_bShowIcon = 0;

    memset(m_nIntegers, 0, sizeof(m_nIntegers));
    memset(m_fFloats, 0, sizeof(m_fFloats));
    for (int32_t i = 0; i < 6; ++i) {
        m_sStrings[i] = "";
    }
    for (int32_t i = 0; i < 4; ++i) {
        m_oidObjects[i] = 0xFFFFFFFF;
    }

    m_nParamC8 = 0;
    m_nParamCC = 0;
    m_nParamD0 = 0;

    for (int32_t i = 0; i < 8; ++i) {
        m_nExtraInts[i] = 0;
    }

    m_nParamD4 = -1;
    m_nParamD8 = -1;
    m_nParamDC = -1;
}
