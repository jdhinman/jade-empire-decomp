// Function: je_crt_00556b90
// Address:  0x00556b90 (441 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:46:15.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556b90
/*
 * Notes:
 * SaveGameThumbnailImage captures a savegame preview TGA image via CClientExoApp and optionally writes it to the scratch directory (SCRATCH:SaveImage.tga), refreshing the resource manager if needed.
 * 
 * Parameters & Globals:
 * - nParam (int): screenshot/capture parameter passed to CClientExoApp::CaptureSaveImage.
 * - bWriteScratch (int): non-zero to write the captured TGA buffer to SCRATCH:SaveImage.tga.
 * - g_pClientExoApp (0x0076C924): client app providing CaptureSaveImage (0x0040A680).
 * - g_pExoResMan (0x0076AD7C): resource manager for Exists (0x00655910) and UpdateResourceDirectory (0x00657A80).
 * - g_nExoFileWriteAccess (0x007105D0): write access flag (0x40000000) passed to CExoFile.
 * 
 * Algorithm & Return Codes:
 * 1. Calls g_pClientExoApp->CaptureSaveImage(nParam, &pImageData, &nImageSize, 0). Returns the non-zero error code immediately on failure.
 * 2. When bWriteScratch != 0, opens CExoFile("SCRATCH:SaveImage.tga", 0xFFFF, g_nExoFileWriteAccess, 0, 0). If m_nFileHandle == -1, frees pImageData and returns 1.
 * 3. Calls cFile.Write(pImageData, nImageSize, 1); if the written byte count != nImageSize, frees pImageData and returns 4.
 * 4. Closes cFile, checks g_pExoResMan->Exists("SaveImage", 3 [TGA], &nKeyIdx, &nTableIdx), and calls UpdateResourceDirectory("SCRATCH:") if absent.
 * 5. Frees pImageData if non-null and returns 0.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) tracks three SEH unwind states (sFileName, cFile, sScratch) and overlaps the non-overlapping 16-byte CResRef("SaveImage") and 12-byte CExoString("SCRATCH:") stack slots inside the 0x48-byte local frame.
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* szString);
    ~CExoString();
};

class CResRef
{
public:
    int m_nData0;
    int m_nData1;
    int m_nData2;
    int m_nData3;

    CResRef(const char* szName);
};

class CExoFile
{
public:
    int m_nUnk00;
    int m_nFileHandle;
    int m_nUnk08;
    int m_nUnk0C;
    int m_nUnk10;
    int m_nUnk14;
    int m_nUnk18;

    CExoFile(const CExoString& sFileName, unsigned short nResType, unsigned int nAccess, int bUnk1, int bUnk2);
    ~CExoFile();
    unsigned int Write(const void* pBuffer, unsigned int nSize, unsigned int nCount);

    int FileOpened() const { return m_nFileHandle != -1; }
};

class CClientExoApp
{
public:
    int CaptureSaveImage(int nParam, unsigned char** ppData, unsigned int* pSize, int nFlags);
};

class CExoResMan
{
public:
    int Exists(const CResRef& cResRef, unsigned short nType, unsigned int* pTableIdx, unsigned int* pKeyIdx);
    void UpdateResourceDirectory(const CExoString& sAlias);
};

extern CClientExoApp* g_pClientExoApp;
extern CExoResMan* g_pExoResMan;
extern unsigned int g_nExoFileWriteAccess;

int SaveGameThumbnailImage(int nParam, int bWriteScratch)
{
    unsigned char* pImageData = 0;
    unsigned int nImageSize;

    int nResult = g_pClientExoApp->CaptureSaveImage(nParam, &pImageData, &nImageSize, 0);
    if (nResult != 0)
    {
        return nResult;
    }

    if (bWriteScratch != 0)
    {
        unsigned int nTableIdx;
        unsigned int nKeyIdx;
        CExoString sFileName("SCRATCH:SaveImage.tga");
        {
            CExoFile cFile(sFileName, 0xffff, g_nExoFileWriteAccess, 0, 0);
            if (cFile.m_nFileHandle == -1)
            {
                delete[] pImageData;
                return 1;
            }
            if (cFile.Write(pImageData, nImageSize, 1) != nImageSize)
            {
                delete[] pImageData;
                return 4;
            }
        }

        {
            CResRef cResRef("SaveImage");
            if (g_pExoResMan->Exists(cResRef, 3, &nKeyIdx, &nTableIdx))
            {
                goto done_scratch;
            }
        }
        {
            CExoString sScratch("SCRATCH:");
            g_pExoResMan->UpdateResourceDirectory(sScratch);
        }
    done_scratch:;
    }

    if (pImageData != 0)
    {
        delete[] pImageData;
    }

    return 0;
}
