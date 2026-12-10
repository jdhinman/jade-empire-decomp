// Function: je_render_0059c870
// Address:  0x0059c870 (668 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:26:19.019Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059c870
/*
 * Notes:
 * CAurTexture::LoadTXI (0x0059c870, 668 bytes, Aurora_Renderer_D3D9.cpp) loads and parses the accompanying .txi texture-info metadata file for a CAurTexture, either from disk via the resource loader or from an already-cached TXI buffer.
 * 
 * Parameters & Layout:
 * - this (CAurTexture*): m_pTXIData at +0x30 (CAurTXIData*, size 0x30 with m_nEntryCount at +0x1c), m_bMipmap at +0xb1.
 * - Virtual methods on CAurTexture: HasTXIBuffer (+0x44), GetTXIBufferSize (+0xb4), GetTXIBuffer (+0xb8), SetTXIBuffer (+0xc4), SetLoadStatus (+0xc8).
 * - Direct method: CAurTexture::ParseTXILine(const char*) (0x0059c070).
 * - Global: g_bDisableMipmaps (0x0076ec6c).
 * - External helpers: OpenTXIFile (0x00613cd0), ReadTXIFile (0x00613900), FreeTXIFileData (0x00613960), CloseTXIFile (0x00613e20), CRT sprintf, Win32 OutputDebugStringA.
 * 
 * Algorithm & Side Effects:
 * 1. Checks HasTXIBuffer(). If no TXI buffer is cached yet:
 *    - Lazily allocates m_pTXIData = new CAurTXIData() if null (EH state 0).
 *    - Opens "<szName>.txi" via OpenTXIFile(szName, ".txi", &nFileSize, 1).
 *    - If the file is missing, deletes m_pTXIData, nulls m_pTXIData, calls SetLoadStatus(2), formats "**** TEXTURE MISSING TEXTURE: %s ****\n" into a 256-byte stack buffer, and emits it via OutputDebugStringA.
 *    - Otherwise computes nReadSize = (nFileSize < 0) ? (~nFileSize) : nFileSize; if positive, reads the file via ReadTXIFile, installs the buffer with SetTXIBuffer(pData, nReadSize), iterates GetTXIBuffer() line-by-line (copying up to 255 non-CR/LF characters into a 256-byte stack buffer, skipping CR/LF terminators, stripping leading spaces/tabs, and calling ParseTXILine), then frees the read buffer with FreeTXIFileData.
 *    - Calls CloseTXIFile(pFile, nFileSize), deletes and clears m_pTXIData if m_pTXIData->m_nEntryCount == 0, and calls SetLoadStatus(1).
 * 2. If HasTXIBuffer() is already true, fetches GetTXIBuffer() and, if GetTXIBufferSize() > 0, runs the same line-splitting, whitespace-trimming, and ParseTXILine loop over the cached buffer.
 * 3. Finally, if g_bDisableMipmaps is non-zero, forces m_bMipmap = 0.
 * 
 * Codegen Details:
 * - Uses /GS stack protection (two 256-byte stack buffers + 8 bytes locals + 4-byte cookie = sub esp, 0x20c) and 1 C++ EH state guarding new CAurTXIData().
 * - Initializing esi = -1 before the missing-file check allows (~nFileSize) to compile as sub esi, eax when nFileSize < 0.
 */

extern "C" {
    void* __cdecl OpenTXIFile(const char* szName, const char* szExt, int32_t* pOutSize, int32_t nFlag);
    void* __cdecl ReadTXIFile(int32_t nSize, void* pFile);
    void __cdecl FreeTXIFileData(void* pFile, void* pData);
    void __cdecl CloseTXIFile(void* pFile, int32_t nSize);
    int32_t __cdecl sprintf(char* szDst, const char* szFmt, ...);
    __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
}

extern int32_t g_bDisableMipmaps;

struct CAurTXIData {
    unsigned char m_pad00[0x1c];
    int32_t m_nEntryCount; // +0x1c
    unsigned char m_pad20[0x10];

    CAurTXIData();
    ~CAurTXIData();
};

class CAurTexture {
public:
    unsigned char m_pad04[0x2c];
    CAurTXIData* m_pTXIData; // +0x30
    unsigned char m_pad34[0x7d];
    uint8_t m_bMipmap;       // +0xb1

    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual int32_t HasTXIBuffer();                        // +0x44 (17)
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21();
    virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44();
    virtual int32_t GetTXIBufferSize();                    // +0xb4 (45)
    virtual const char* GetTXIBuffer();                    // +0xb8 (46)
    virtual void V47(); virtual void V48();
    virtual void SetTXIBuffer(void* pData, int32_t nSize); // +0xc4 (49)
    virtual void SetLoadStatus(int32_t nStatus);           // +0xc8 (50)

    void ParseTXILine(const char* szLine);
    void LoadTXI(const char* szName);
};

void CAurTexture::LoadTXI(const char* szName) {
    int32_t nFileSize = 0;

    char szBuf[256];
    if (!HasTXIBuffer()) {
        if (!m_pTXIData) {
            m_pTXIData = new CAurTXIData();
        }

        void* pFile = OpenTXIFile(szName, ".txi", &nFileSize, 1);
        if (!pFile) {
            if (m_pTXIData) {
                delete m_pTXIData;
            }
            m_pTXIData = 0;
            SetLoadStatus(2);
            sprintf(szBuf, "**** TEXTURE MISSING TEXTURE: %s ****\n", szName);
            OutputDebugStringA(szBuf);
        } else {
            int32_t nReadSize = (nFileSize < 0) ? (-1 - nFileSize) : nFileSize;
            if (nReadSize > 0) {
                void* pData = ReadTXIFile(nReadSize, pFile);
                if (pData) {
                    SetTXIBuffer(pData, nReadSize);
                    const char* pCursor = GetTXIBuffer();
                    char szLine[256];
                    while (*pCursor) {
                        uint32_t nLen = 0;
                        while (*pCursor != '\r' && *pCursor != '\n' && *pCursor != '\0' && nLen < 255) {
                            szLine[nLen++] = *pCursor++;
                        }
                        szLine[nLen] = '\0';
                        while (*pCursor == '\r' || *pCursor == '\n') {
                            pCursor++;
                        }
                        char* pTrimmed = szLine;
                        while (*pTrimmed == ' ' || *pTrimmed == '\t') {
                            pTrimmed++;
                        }
                        ParseTXILine(pTrimmed);
                    }
                    FreeTXIFileData(pFile, pData);
                }
            }
            CloseTXIFile(pFile, nFileSize);
            if (m_pTXIData && m_pTXIData->m_nEntryCount == 0) {
                delete m_pTXIData;
                m_pTXIData = 0;
            }
            SetLoadStatus(1);
        }
    } else {
        const char* pCursor = GetTXIBuffer();
        if (GetTXIBufferSize() > 0) {
            while (*pCursor) {
                uint32_t nLen = 0;
                while (*pCursor != '\r' && *pCursor != '\n' && *pCursor != '\0' && nLen < 255) {
                    szBuf[nLen++] = *pCursor++;
                }
                szBuf[nLen] = '\0';
                while (*pCursor == '\r' || *pCursor == '\n') {
                    pCursor++;
                }
                char* pTrimmed = szBuf;
                while (*pTrimmed == ' ' || *pTrimmed == '\t') {
                    pTrimmed++;
                }
                ParseTXILine(pTrimmed);
            }
        }
    }

    if (g_bDisableMipmaps) {
        m_bMipmap = 0;
    }
}
