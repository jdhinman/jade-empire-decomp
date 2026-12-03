// Function: je_game_0050fc60
// Address:  0x0050fc60 (535 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:47:47.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fc60
/*
 * Notes:
 * CGameEffect::CopyEffect (VA 0x0050fc60, BioWare_GameLogic.cpp) performs a deep copy of a 0x100-byte CGameEffect instance from pSrc into this, with an optional bIgnoreParams flag to skip parameter payload copying.
 * 
 * Header and metadata: returns early if pSrc is null. Preserves an existing non-zero 64-bit effect ID at +0x00, copying pSrc->m_nId only when m_nId == 0. Copies the 16-bit type (+0x08) and subtype (+0x0a), duration/expiry/creator fields (+0x0c..+0x28), and extended metadata (+0xc8..+0xd8, +0xec, +0xf4, +0xfc).
 * 
 * Recursive linked effects: if pSrc->m_pLink30 (+0x30) or pSrc->m_pLink34 (+0x34) are non-null, allocates fresh 0x100-byte CGameEffect(0) instances under SEH unwinding (states 0 and 1) and recursively calls CopyEffect(..., 0) on each linked effect.
 * 
 * Parameter payload: when bIgnoreParams == 0, copies the 8 integer parameters (+0x38..+0x54), 4 float parameters (+0x58..+0x64), 4 object ID parameters (+0xb0..+0xbc), and 6 CExoString parameters (+0x68..+0xaf) via CExoString::operator=. Documents the exact 0x100-byte CGameEffect struct layout for combat and spell-effect modding.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;
typedef unsigned __int64 uint64_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString& operator=(const CExoString& rhs);
};

class CGameEffect {
public:
    uint64_t m_nId;           // 0x00..0x07
    uint16_t m_nType;         // 0x08
    uint16_t m_nSubType;      // 0x0a
    uint32_t m_nField0C;      // 0x0c
    uint32_t m_nField10;      // 0x10
    uint32_t m_nField14;      // 0x14
    uint32_t m_nField18;      // 0x18
    uint32_t m_nField1C;      // 0x1c
    uint32_t m_nField20;      // 0x20
    uint32_t m_nField24;      // 0x24
    uint32_t m_nField28;      // 0x28
    uint32_t m_pad2C;         // 0x2c
    CGameEffect* m_pLink30;   // 0x30
    CGameEffect* m_pLink34;   // 0x34
    uint32_t m_nInts[8];      // 0x38..0x57
    uint32_t m_fFloats[4];    // 0x58..0x67
    CExoString m_sStrings[6]; // 0x68..0xaf
    uint32_t m_nObjIds[4];    // 0xb0..0xbf
    uint32_t m_padC0;         // 0xc0
    uint32_t m_padC4;         // 0xc4
    uint32_t m_nFieldC8;      // 0xc8
    uint32_t m_nFieldCC;      // 0xcc
    uint32_t m_nFieldD0;      // 0xd0
    uint32_t m_nFieldD4;      // 0xd4
    uint32_t m_nFieldD8;      // 0xd8
    uint8_t m_padDC[0x10];    // 0xdc..0xeb
    uint32_t m_nFieldEC;      // 0xec
    uint32_t m_padF0;         // 0xf0
    uint32_t m_nFieldF4;      // 0xf4
    uint32_t m_padF8;         // 0xf8
    uint32_t m_nFieldFC;      // 0xfc (total 0x100)

    CGameEffect(int32_t bGenId);
    void CopyEffect(CGameEffect* pSrc, int32_t bIgnoreParams);
};

void CGameEffect::CopyEffect(CGameEffect* pSrc, int32_t bIgnoreParams) {
    if (pSrc == 0) {
        return;
    }

    if (m_nId == 0) {
        m_nId = pSrc->m_nId;
    }

    m_nType = pSrc->m_nType;
    m_nSubType = pSrc->m_nSubType;
    m_nField24 = pSrc->m_nField24;
    m_nField28 = pSrc->m_nField28;
    m_nField0C = pSrc->m_nField0C;
    m_nField10 = pSrc->m_nField10;
    m_nField14 = pSrc->m_nField14;
    m_nField18 = pSrc->m_nField18;
    m_nField1C = pSrc->m_nField1C;
    m_nField20 = pSrc->m_nField20;
    m_nFieldEC = pSrc->m_nFieldEC;
    m_nFieldF4 = pSrc->m_nFieldF4;
    m_nFieldFC = pSrc->m_nFieldFC;
    m_nFieldC8 = pSrc->m_nFieldC8;
    m_nFieldCC = pSrc->m_nFieldCC;
    m_nFieldD0 = pSrc->m_nFieldD0;
    m_nFieldD4 = pSrc->m_nFieldD4;
    m_nFieldD8 = pSrc->m_nFieldD8;

    if (pSrc->m_pLink30 != 0) {
        m_pLink30 = new CGameEffect(0);
        m_pLink30->CopyEffect(pSrc->m_pLink30, 0);
    }

    if (pSrc->m_pLink34 != 0) {
        m_pLink34 = new CGameEffect(0);
        m_pLink34->CopyEffect(pSrc->m_pLink34, 0);
    }

    if (bIgnoreParams == 0) {
        m_nInts[0] = pSrc->m_nInts[0];
        m_nInts[1] = pSrc->m_nInts[1];
        m_nInts[2] = pSrc->m_nInts[2];
        m_nInts[3] = pSrc->m_nInts[3];
        m_nInts[4] = pSrc->m_nInts[4];
        m_nInts[5] = pSrc->m_nInts[5];
        m_nInts[6] = pSrc->m_nInts[6];
        m_nInts[7] = pSrc->m_nInts[7];
        for (int32_t i = 0; i < 4; ++i) {
            m_fFloats[i] = pSrc->m_fFloats[i];
        }
        for (int32_t j = 0; j < 4; ++j) {
            m_nObjIds[j] = pSrc->m_nObjIds[j];
        }
        for (int32_t k = 0; k < 6; ++k) {
            m_sStrings[k] = pSrc->m_sStrings[k];
        }
    }
}
