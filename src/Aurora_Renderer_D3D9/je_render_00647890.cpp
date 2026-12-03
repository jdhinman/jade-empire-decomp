// Function: je_render_00647890
// Address:  0x00647890 (582 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:19:15.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00647890
/*
 * Notes:
 * CAuroraBankCache::LoadBank (VA 0x00647890, Aurora_Renderer_D3D9.cpp) loads or retrieves a named streaming bank in an 8-slot cache (handles at +0x00, async stream pointers at +0x20, 16-byte names at +0x40, active slot count at +0xc0).
 * 
 * Lookup and capacity guard: returns -1 if szName is null. Otherwise searches existing slots via FindBank(szName); on a hit, updates slot recency via TouchBank(nIdx) and returns the slot index. If all 8 slots are full (m_nCount >= 8), returns -1.
 * 
 * Path resolution and fallback: touches the next slot, formats the primary bank filename into a local CExoString, and resolves its full path via g_pResSystem->GetPathResolver()->ResolvePath(sPath, 7, 1). If OpenBankFile(sPath.CStr(), m_nCount) returns a negative error code, reformats with the fallback extension, re-resolves via GetPathResolver(), and retries OpenBankFile.
 * 
 * Handle creation and async wait: flushes pending bank operations, allocates the bank handle for (uint8_t)m_nCount, copies up to 15 characters of szName into m_szNames[m_nCount] with explicit null termination, and—if both the handle and stream are non-null—spins on IsPending() calling PumpAsyncBanks() and Win32 SleepEx(1, 1) when g_nSleepEnabled > 0. Returns m_nCount++.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" char* __cdecl strncpy(char* pDst, const char* pSrc, uint32_t nCount);
extern "C" __declspec(dllimport) uint32_t __stdcall SleepEx(uint32_t dwMilliseconds, int32_t bAlertable);

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    const char* CStr() const;
};

void __cdecl FormatExoString(CExoString* pOut, const char* szFormat, ...);
int32_t __cdecl OpenBankFile(const char* szPath, int32_t nSlot);
void __cdecl FlushBankQueue();
void* __cdecl CreateBankHandle(uint8_t nSlot);
void __cdecl PumpAsyncBanks();

class CPathResolver {
public:
    CExoString ResolvePath(const CExoString& sInput, int32_t nType, int32_t bFlag);
};

class CResSystem {
public:
    uint8_t m_pad00[0x0c];
    CPathResolver* m_pPathResolver;

    CPathResolver* GetPathResolver() { return m_pPathResolver; }
};

class CAsyncStream {
public:
    int32_t IsPending(const char* szTag, void* pHandle);
};

extern CResSystem* g_pResSystem;
extern int32_t g_nSleepEnabled;

class CAuroraBankCache {
public:
    void* m_pHandles[8];          // 0x00..0x1f
    CAsyncStream* m_pStreams[8];  // 0x20..0x3f
    char m_szNames[8][16];        // 0x40..0xbf
    int32_t m_nCount;             // 0xc0

    int32_t FindBank(const char* szName);
    void TouchBank(int32_t nSlot);
    int32_t LoadBank(const char* szName);
};

int32_t CAuroraBankCache::LoadBank(const char* szName) {
    if (szName == 0) {
        return -1;
    }

    int32_t nIdx = FindBank(szName);
    if (nIdx != -1) {
        TouchBank(nIdx);
        return nIdx;
    }

    if (m_nCount >= 8) {
        return -1;
    }

    TouchBank(m_nCount);

    CExoString sPath;
    FormatExoString(&sPath, "%s.wav", szName);
    sPath = g_pResSystem->GetPathResolver()->ResolvePath(sPath, 7, 1);

    if (OpenBankFile(sPath.CStr(), m_nCount) < 0) {
        FormatExoString(&sPath, "%s.ogg", szName);
        sPath = g_pResSystem->GetPathResolver()->ResolvePath(sPath, 7, 1);
        OpenBankFile(sPath.CStr(), m_nCount);
    }

    FlushBankQueue();
    m_pHandles[m_nCount] = CreateBankHandle((uint8_t)m_nCount);
    strncpy(m_szNames[m_nCount], szName, 15);
    m_szNames[m_nCount][15] = 0;

    if (m_pHandles[m_nCount] != 0 && m_pStreams[m_nCount] != 0) {
        while (m_pStreams[m_nCount]->IsPending("wait", m_pHandles[m_nCount])) {
            PumpAsyncBanks();
            if (g_nSleepEnabled > 0) {
                SleepEx(1, 1);
            }
        }
    }

    return m_nCount++;
}
