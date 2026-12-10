// Function: je_render_005e80a0
// Address:  0x005e80a0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:19:37.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e80a0
/*
 * Notes:
 * Performs a case-insensitive linear lookup for a registered renderer shader object across two shader bucket arrays (CAurShaderRegistry::FindShaderByName, __thiscall, takes const char* pName, returns CAurShader* or NULL). The registry stores two 12-byte CAurShaderList descriptors starting at offset +0x408 (m_aBuckets[0] at +0x408 and m_aBuckets[1] at +0x414), each holding { CAurShader** m_pElement, int m_nNum, int m_nArraySize }. The outer loop iterates nBucket from 0 to 1, and the inner loop scans nIndex from 0 to m_aBuckets[nBucket].m_nNum - 1, comparing pName against each shader's embedded name string m_szName at offset +0x24 via CRT _stricmp. On the first match (_stricmp == 0), it returns m_aBuckets[nBucket].m_pElement[nIndex]; if neither bucket contains a matching entry, it returns NULL. Compiler notes: MSVC 7.1 strength-reduces the bucket pointer edi to &m_aBuckets[nBucket].m_nNum (stride 0xc), accesses m_pElement via [edi-4], spills this to [esp+0x10], and recomputes the return pointer with lea edx, [ebx+ebx*2+0x102].
 */

extern "C" int __cdecl _stricmp(const char* pStrA, const char* pStrB);

struct CAurShader {
    int m_nPad00[9];
    char m_szName[64];
};

struct CAurShaderList {
    CAurShader** m_pElement;
    int m_nNum;
    int m_nArraySize;
};

class CAurShaderRegistry {
public:
    int m_nPad00[258];
    CAurShaderList m_aBuckets[2];

    CAurShader* FindShaderByName(const char* pName);
};

CAurShader* CAurShaderRegistry::FindShaderByName(const char* pName) {
    for (int nBucket = 0; nBucket < 2; ++nBucket) {
        for (int nIndex = 0; nIndex < m_aBuckets[nBucket].m_nNum; ++nIndex) {
            if (_stricmp(pName, m_aBuckets[nBucket].m_pElement[nIndex]->m_szName) == 0) {
                return m_aBuckets[nBucket].m_pElement[nIndex];
            }
        }
    }
    return 0;
}
