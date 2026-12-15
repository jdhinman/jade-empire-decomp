// Function: je_game_0050f630
// Address:  0x0050f630 (410 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:16:35.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050f630
/*
 * Notes:
 * CGameEffect::CGameEffect(CGameEffect* pCopy, int bCopyCasterLevel) constructs a BioWare Aurora game effect object in Jade Empire's gameplay logic, zero-initializing all effect parameters and optionally copying header/source metadata from an existing effect.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CGameEffect instance (`+0x00/+0x04` 64-bit ID, `+0x08` type, `+0x0A` subtype, `+0x0C` duration, `+0x10/+0x14` expiry calendar day/time, `+0x18` `m_oidCreator`, `+0x1C` `m_nSpellId`, `+0x20` `m_bExpose`, `+0x24` `m_bShowIcon`, `+0x28` `m_nCasterLevel`, `+0x2C` `m_nLinkId`, `+0x30/+0x34` integer array count/ptr, `+0x38` `m_nParams[8]`, `+0x58` `m_fParams[4]`, `+0x68` `m_sParams[6]` (12-byte strings), `+0xB0` `m_oidParams[4]`, `+0xC0` `m_bSkipOnLoad`, `+0xEC/+0xF4/+0xFC` source ability/style/flags).
 * - `pCopy`: optional template `CGameEffect*` (may be NULL).
 * - `bCopyCasterLevel`: non-zero to also copy `m_nCasterLevel` (`+0x28`) from `pCopy`.
 * 
 * Algorithm & Compiler Codegen:
 * Member construction initializes `m_oidCreator` and `m_oidParams[4]` from `g_oidInvalid` (`0xFFFFFFFF`) and runs `__ehvec_ctor` on `m_sParams[6]`. The body clears scalar fields, sets `m_nLinkId = 1`, zeroes `m_nParams` and `m_fParams` via intrinsic `memset`, assigns `""` to all 6 `m_sParams`, resets `m_oidParams` to `0xFFFFFFFF`, and copies metadata fields plus clears `m_bSkipOnLoad` when `pCopy != NULL`.
 */

#include <string.h>

extern uint32_t g_oidInvalid;

struct CObjectId {
    uint32_t m_id;
    CObjectId() : m_id(g_oidInvalid) {}
    CObjectId& operator=(uint32_t id) {
        m_id = id;
        return *this;
    }
};

class CExoEffectString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nRefCount;

    CExoEffectString();
    ~CExoEffectString();
    CExoEffectString& operator=(const char* sText);
};

class CGameEffect {
public:
    uint32_t m_nIdLow;
    uint32_t m_nIdHigh;
    uint16_t m_nType;
    uint16_t m_nSubType;
    float m_fDuration;
    uint32_t m_nExpiryCalendarDay;
    uint32_t m_nExpiryTimeOfDay;
    CObjectId m_oidCreator;
    uint32_t m_nSpellId;
    int m_bExpose;
    int m_bShowIcon;
    int m_nCasterLevel;
    int m_nLinkId;
    int m_nNumIntegers;
    int* m_pParamIntegers;
    int m_nParams[8];
    float m_fParams[4];
    CExoEffectString m_sParams[6];
    CObjectId m_oidParams[4];
    int m_bSkipOnLoad;
    uint8_t m_padc4[0x28];
    uint32_t m_nSourceAbility;
    uint8_t m_padf0[0x4];
    uint32_t m_nSourceStyle;
    uint8_t m_padf8[0x4];
    uint32_t m_nSourceFlags;

    CGameEffect(CGameEffect* pCopy, int bCopyCasterLevel);
};

CGameEffect::CGameEffect(CGameEffect* pCopy, int bCopyCasterLevel) {
    m_nIdLow = 0;
    m_nIdHigh = 0;
    m_bShowIcon = 0;
    m_nCasterLevel = 0;
    m_nType = 0;
    m_nSubType = 0;
    m_fDuration = 0.0f;
    m_nExpiryCalendarDay = 0;
    m_nExpiryTimeOfDay = 0;
    m_oidCreator = 0xffffffff;
    m_nSpellId = 0xffffffff;
    m_nNumIntegers = 0;
    m_pParamIntegers = 0;
    m_bExpose = 0;
    m_nLinkId = 1;

    memset(m_nParams, 0, sizeof(m_nParams));
    memset(m_fParams, 0, sizeof(m_fParams));

    for (int i = 0; i < 6; ++i) {
        m_sParams[i] = "";
    }
    for (int j = 0; j < 4; ++j) {
        m_oidParams[j] = 0xffffffff;
    }

    if (pCopy != 0) {
        if (bCopyCasterLevel != 0) {
            m_nCasterLevel = pCopy->m_nCasterLevel;
        }
        m_nIdLow = pCopy->m_nIdLow;
        m_nIdHigh = pCopy->m_nIdHigh;
        m_nSubType = pCopy->m_nSubType;
        m_fDuration = pCopy->m_fDuration;
        m_nExpiryCalendarDay = pCopy->m_nExpiryCalendarDay;
        m_nExpiryTimeOfDay = pCopy->m_nExpiryTimeOfDay;
        m_oidCreator = pCopy->m_oidCreator;
        m_nSpellId = pCopy->m_nSpellId;
        m_bExpose = pCopy->m_bExpose;
        m_nSourceAbility = pCopy->m_nSourceAbility;
        m_nSourceStyle = pCopy->m_nSourceStyle;
        m_nSourceFlags = pCopy->m_nSourceFlags;
        m_bSkipOnLoad = 0;
    }
}
