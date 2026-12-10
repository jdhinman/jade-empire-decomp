// Function: je_crt_0046a5f0
// Address:  0x0046a5f0 (824 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:14:11.724Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046a5f0
/*
 * Notes:
 * Subsystem & Role: Game Rules / Binary Cache Deserialization (`Engine_Runtime_CRT.cpp`) — `CCombatStyleTable::LoadFromBuffer(unsigned char* pBuffer)` deserializes an array of `0xcc`-byte `CCombatStyleEntry` records and their three trailing length-prefixed strings from a pre-compiled binary data buffer.
 * 
 * Parameters & Key Struct Fields:
 * - `this` (`CCombatStyleTable*` in ECX): `+0x00 m_pEntries` (`CCombatStyleEntry*`), `+0x04 m_nCount` (`int`).
 * - `pBuffer` (`unsigned char*` at `[ebp+0x8]`): packed stream starting with a 32-bit record count followed by `m_nCount` records.
 * - `CCombatStyleEntry` (`0xcc` = 204 bytes): `+0x00 m_sName` (`CExoString`), `+0x2c m_sDesc` (`CExoString`), `+0x54 m_resRef` (`CResRef`, 16 bytes), `+0x64 m_sResRefStr` (`CExoString`).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `m_nCount` from `pBuffer` and advances by 4 bytes. If `m_nCount > 0`, allocates `new CCombatStyleEntry[m_nCount]` via vector-new (`0xcc * n + 4` with `__ehvec_ctor`).
 * 2. For each record `i`, raw-copies `0xcc` bytes (`rep movsd` x `0x33`) into `m_pEntries[i]` and advances `pBuffer`.
 * 3. Reads three length-prefixed strings sequentially using a 2,048-byte stack scratch buffer `szBuf[2048]` and `CExoString sTemp`:
 *    - First string: zeroes raw-copied `m_sName` (`+0x00`) with `memset`, then assigns `sTemp` via `SetName`.
 *    - Second string: zeroes raw-copied `m_sDesc` (`+0x2c`), then assigns `sTemp` via `SetDesc`.
 *    - Third string: zeroes `m_resRef` (`+0x54`, 16 bytes) and `m_sResRefStr` (`+0x64`, 12 bytes), then populates both via `SetResRef` (`CResRef::operator=(const CExoString&)`) and `SetResRefStr`.
 * 4. Always returns `1`.
 * 
 * Edge Cases & Codegen Notes:
 * - Zeroing each `CExoString` before assignment prevents `operator=` from freeing stale pointer bytes copied from the serialized image.
 * - Compiles under MSVC 7.1 `/O2 /G7 /GS /EHsc` with 8-byte stack alignment (`and esp, 0xfffffff8`), `sub esp, 0x848`, `/GS` cookie protecting `szBuf[2048]`, 2 EH states (`sTemp` and `new[]`), and inline setters producing separate `add reg, esi; lea ecx, [reg+offset]` address computation.
 */

extern "C" void* memcpy(void* dst, const void* src, unsigned int n);
extern "C" void* memset(void* dst, int val, unsigned int n);

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* szStr);
};

struct CResRef {
    char m_resRef[16];

    CResRef operator=(const CExoString& sStr);
};

struct CCombatStyleEntry {
    CExoString m_sName;       // +0x00
    unsigned char m_pad0C[0x20];
    CExoString m_sDesc;       // +0x2c
    unsigned char m_pad38[0x1c];
    CResRef m_resRef;         // +0x54
    CExoString m_sResRefStr;  // +0x64
    unsigned char m_pad70[0x5c];

    CCombatStyleEntry();
    ~CCombatStyleEntry();

    void SetName(const CExoString& s) { m_sName = s; }
    void SetDesc(const CExoString& s) { m_sDesc = s; }
    void SetResRef(const CExoString& s) { m_resRef = s; }
    void SetResRefStr(const CExoString& s) { m_sResRefStr = s; }
};

struct CCombatStyleTable {
    CCombatStyleEntry* m_pEntries; // +0x00
    int m_nCount;                  // +0x04

    int LoadFromBuffer(unsigned char* pBuffer);
};

int CCombatStyleTable::LoadFromBuffer(unsigned char* pBuffer) {
    CExoString sTemp;
    char szBuf[2048];
    int nLen;

    m_nCount = *(int*)pBuffer;
    pBuffer += 4;

    if (m_nCount > 0) {
        m_pEntries = new CCombatStyleEntry[m_nCount];

        for (int i = 0; i < m_nCount; i++) {
            memcpy(&m_pEntries[i], pBuffer, sizeof(CCombatStyleEntry));
            pBuffer += sizeof(CCombatStyleEntry);

            nLen = *(int*)pBuffer;
            pBuffer += 4;
            if (nLen > 0) {
                memcpy(szBuf, pBuffer, nLen);
                pBuffer += nLen;
                szBuf[nLen] = '\0';
                sTemp = szBuf;
                memset(&m_pEntries[i].m_sName, 0, sizeof(CExoString));
                m_pEntries[i].SetName(sTemp);
            } else {
                sTemp = "";
                memset(&m_pEntries[i].m_sName, 0, sizeof(CExoString));
                m_pEntries[i].SetName(sTemp);
            }

            nLen = *(int*)pBuffer;
            pBuffer += 4;
            if (nLen > 0) {
                memcpy(szBuf, pBuffer, nLen);
                pBuffer += nLen;
                szBuf[nLen] = '\0';
                sTemp = szBuf;
                memset(&m_pEntries[i].m_sDesc, 0, sizeof(CExoString));
                m_pEntries[i].SetDesc(sTemp);
            } else {
                sTemp = "";
                memset(&m_pEntries[i].m_sDesc, 0, sizeof(CExoString));
                m_pEntries[i].SetDesc(sTemp);
            }

            nLen = *(int*)pBuffer;
            pBuffer += 4;
            if (nLen > 0) {
                memcpy(szBuf, pBuffer, nLen);
                pBuffer += nLen;
                szBuf[nLen] = '\0';
                sTemp = szBuf;
                memset(&m_pEntries[i].m_resRef, 0, sizeof(CResRef));
                memset(&m_pEntries[i].m_sResRefStr, 0, sizeof(CExoString));
                m_pEntries[i].SetResRef(sTemp);
                m_pEntries[i].SetResRefStr(sTemp);
            } else {
                sTemp = "";
                memset(&m_pEntries[i].m_resRef, 0, sizeof(CResRef));
                memset(&m_pEntries[i].m_sResRefStr, 0, sizeof(CExoString));
                m_pEntries[i].SetResRef(sTemp);
                m_pEntries[i].SetResRefStr(sTemp);
            }
        }
    }

    return 1;
}
