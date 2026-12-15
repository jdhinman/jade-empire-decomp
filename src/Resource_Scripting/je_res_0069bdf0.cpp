// Function: je_res_0069bdf0
// Address:  0x0069bdf0 (286 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:49:03.943Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069bdf0
/*
 * Notes:
 * Opens and parses the currently active script/resource archive in Resource_Scripting.cpp after allocating two 4 KiB I/O scratch buffers.
 * 
 * Parameters & Struct Layout:
 * - this (ECX, __thiscall, 0 stack args): CScriptArchiveReader* containing:
 *   - +0x00: m_pArchiveTable (CResourceArchiveTable*)
 *   - +0x08 / +0x10: m_pReadBufferA / m_pReadBufferB (each allocated as new char[0x1000])
 *   - +0xa0: m_FileStream (CResourceFileStream)
 *   - +0xbc: m_bFileOpen (int; 1 if m_FileStream must be closed before reopening)
 *   - +0xc0: m_sLastError (12-byte CExoString0C)
 * - CResourceArchiveTable: m_nActiveIndex at +0x0c, array of 0x28-byte CResourceArchiveEntry starting at +0x28, CResourceDevice* at +0x3b8 (virtual IsReady at vtable +0x3c).
 * 
 * Algorithm & Return Value:
 * - Clears m_sLastError, allocates both 0x1000-byte buffers, and checks m_pDevice->IsReady() == 1.
 * - Copies the active entry's path string (SEH state 0), closes any open stream, opens the archive, and calls ParseArchiveHeader. On success closes the stream, calls FinalizeLoad(0, 0), destroys sArchivePath, and returns 1; on failure cleans up via ReleaseBuffers() and returns 0.
 * 
 * Compiler Codegen:
 * - Caching CResourceArchiveTable* pTable before IsReady() and int nIndex before indexing m_aEntries[nIndex] reproduces MSVC 7.1's exact EAX vtable load and `lea ecx, [ecx+ecx*4+5]; lea edx, [eax+ecx*8]` addressing across all 78/78 instructions.
 */

struct CExoString0C
{
    char* m_sString;
    unsigned int m_nLength;
    unsigned int m_nCapacity;

    CExoString0C(const CExoString0C& rhs);
    ~CExoString0C();
    CExoString0C& operator=(const char* pszText);
};

struct CResourceDevice
{
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual int IsReady();
};

struct CResourceArchiveEntry
{
    CExoString0C m_sArchivePath;
    unsigned char m_pad0C[0x1c];
};

struct CResourceArchiveTable
{
    unsigned char m_pad00[0x0c];
    int m_nActiveIndex;
    unsigned char m_pad10[0x18];
    CResourceArchiveEntry m_aEntries[1];
    unsigned char m_pad50[0x368];
    CResourceDevice* m_pDevice;
};

struct CResourceFileStream
{
    unsigned char m_pad00[0x1c];

    void Close();
    int Open(const CExoString0C& sPath);
};

struct CScriptArchiveReader
{
    CResourceArchiveTable* m_pArchiveTable;
    int m_nReserved04;
    char* m_pReadBufferA;
    int m_nReserved0C;
    char* m_pReadBufferB;
    unsigned char m_pad14[0x8c];
    CResourceFileStream m_FileStream;
    int m_bFileOpen;
    CExoString0C m_sLastError;

    int ParseArchiveHeader(CResourceFileStream* pStream);
    void FinalizeLoad(int nArg0, int nArg1);
    void ReleaseBuffers();
    int OpenActiveArchive();
};

int CScriptArchiveReader::OpenActiveArchive()
{
    m_sLastError = "";
    m_pReadBufferA = new char[0x1000];
    m_pReadBufferB = new char[0x1000];

    CResourceArchiveTable* pTable = m_pArchiveTable;
    if (pTable->m_pDevice->IsReady() == 1)
    {
        int nIndex = m_pArchiveTable->m_nActiveIndex;
        CExoString0C sArchivePath(m_pArchiveTable->m_aEntries[nIndex].m_sArchivePath);

        if (m_bFileOpen == 1)
            m_FileStream.Close();

        if (m_FileStream.Open(sArchivePath) == 1)
        {
            if (ParseArchiveHeader(&m_FileStream) == 1)
            {
                m_FileStream.Close();
                FinalizeLoad(0, 0);
                return 1;
            }
            m_FileStream.Close();
        }
        ReleaseBuffers();
    }
    return 0;
}
