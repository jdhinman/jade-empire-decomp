// Function: je_render_00613be0
// Address:  0x00613be0 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:04:09.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613be0
/*
 * Notes:
 * OpenResourceStreamInternal (internal resource stream opener in Aurora_Renderer_D3D9.cpp, called by OpenResourceStream).
 * 
 * Role & Calling Convention:
 * Internal static helper invoked by OpenResourceStream (0x00613cd0) in the same translation unit. Under MSVC 7.1 /O2, the compiler assigns a custom register ABI passing szMode in EDX and (szName, pOutSize, pOutType) on the stack (caller-cleaned).
 * 
 * Algorithm & Struct Layout:
 * 1. Invokes the global callback g_pfnOpenResource(szName, szMode, &nSize, &nType) (0x79e85c). If it returns NULL, returns NULL immediately.
 * 2. Allocates and default-constructs a 0x24-byte CResourceStream: m_nField00 (+0x00)=0, m_nField04 (+0x04)=-1, m_nField08 (+0x08)=0, m_pData (+0x0c)=0, m_nSize (+0x10)=0, m_nChunkSize (+0x14)=0x2000, m_nType (+0x18)=0, m_nField1C (+0x1c)=0, m_pBaseData (+0x20)=0.
 * 3. Stores pData into both m_pBaseData (+0x20) and m_pData (+0x0c). Sets m_nSize (+0x10) to nSize if non-negative, or (-1 - nSize) if negative (bit-inverted encoded size).
 * 4. Writes nSize to *pOutSize if non-NULL, stores nType into m_nType (+0x18), and writes nType to *pOutType if non-NULL.
 * 5. Appends pStream to the global dynamic array g_OpenResourceStreams (0x79e864: elements, count, capacity; doubling capacity from 8 via Grow at 0x59a2d0) and returns pStream.
 */

typedef void* (__cdecl *OpenResourceCallback)(const char* szName, const char* szMode, int* pOutSize, unsigned short* pOutType);

extern OpenResourceCallback g_pfnOpenResource;

struct CResourceStream {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    void* m_pData;
    int m_nSize;
    int m_nChunkSize;
    unsigned short m_nType;
    unsigned short m_pad1A;
    int m_nField1C;
    void* m_pBaseData;

    CResourceStream() {
        m_nField00 = 0;
        m_nField04 = -1;
        m_nChunkSize = 0x2000;
        m_nField08 = 0;
        m_pData = 0;
        m_nSize = 0;
        m_nType = 0;
        m_nField1C = 0;
        m_pBaseData = 0;
    }
};

struct CResourceStreamArray {
    CResourceStream** m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Grow(int nNewCapacity);

    void Add(CResourceStream* pStream) {
        if (m_nCount == m_nCapacity) {
            Grow(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pElements[m_nCount] = pStream;
        m_nCount++;
    }
};

extern CResourceStreamArray g_OpenResourceStreams;

static __declspec(noinline) CResourceStream* OpenResourceStreamInternal(const char* szName, const char* szMode, int* pOutSize, unsigned short* pOutType) {
    unsigned short nType;
    int nSize;
    void* pData = g_pfnOpenResource(szName, szMode, &nSize, &nType);
    if (pData == 0) {
        return 0;
    }

    CResourceStream* pStream = new CResourceStream();
    pStream->m_pBaseData = pData;
    pStream->m_pData = pData;
    if (nSize >= 0) {
        pStream->m_nSize = nSize;
    } else {
        pStream->m_nSize = -1 - nSize;
    }
    if (pOutSize != 0) {
        *pOutSize = nSize;
    }
    pStream->m_nType = nType;
    if (pOutType != 0) {
        *pOutType = nType;
    }
    g_OpenResourceStreams.Add(pStream);
    return pStream;
}

CResourceStream* OpenResourceStream(const char* szName, const char* szMode, int* pOutSize) {
    if (szMode == 0) {
        szMode = "";
    }
    if (g_pfnOpenResource != 0) {
        CResourceStream* pStream = OpenResourceStreamInternal(szName, szMode, pOutSize, 0);
        if (pStream != 0) {
            return pStream;
        }
    }
    return 0;
}
