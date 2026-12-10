// Function: je_crt_0065ebf0
// Address:  0x0065ebf0 (1799 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:15:08.070Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065ebf0
/*
 * Notes:
 * Function: CLayoutFile::Load(const CExoString& sName) (source file: .\lyt.cpp, Aurora resource layout parser).
 * 
 * Role & Subsystem:
 * Loads and parses an ASCII Aurora area layout (.lyt) resource into the owning CLayoutFile instance. Used by area/level initialization and GUI/module loaders to populate room models, audio/camera tracks, obstacles, and art placeables with their world-space positions and default orientations.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CLayoutFile*):
 *   +0x08 CRes* m_pRes (layout resource handle demanded/released via vtable +0x04 Demand() and +0x18 Release())
 *   +0x20 int m_bLoaded (set to 1 on full parse success, 0 on parse failure)
 *   +0x24 int m_nRoomCount; +0x38 CResRef* m_pRoomNames; +0x44 Vector* m_pRoomPositions
 *   +0x28 int m_nTrackCount; +0x3c CResRef* m_pTrackNames; +0x48 Vector* m_pTrackPositions
 *   +0x2c int m_nObstacleCount; +0x40 CResRef* m_pObstacleNames; +0x4c Vector* m_pObstaclePositions
 *   +0x34 int m_nArtCount; +0x64 CExoString* m_pArtNames; +0x68 CArtVector* m_pArtPositions; +0x6c CQuaternion* m_pArtOrientations
 * - sName (const CExoString&): resource name used to construct a temporary CResRef passed to SetResRef(resRef, 0) and formatted into error diagnostics via CStr().
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a scoped CResRef from sName and binds it via SetResRef(resRef, 0). Returns 0 early if m_pRes is null or m_pRes->Demand() fails.
 * 2. Calls Clear() to release prior arrays, fetches the raw ASCII buffer via m_pRes->GetData(), and scans lines with the internal 512-byte line reader ReadLayoutLine until matching "beginlayout".
 * 3. Sequentially parses four sections: " roomcount %d", " trackcount %d", " obstaclecount %d", and " artplaceablecount %d". Negative counts are clamped to 0 via branchless conditional masking. For positive counts, allocates parallel name/position (and identity quaternion orientation for art placeables) arrays, then reads each entry line with sscanf("%s%f%f%f", szItemName, &x, &y, &z) and assigns the parsed name.
 * 4. On success, sets m_bLoaded = 1 and returns 1. On any EOF or malformed header/entry, jumps to the error handler: calls Clear(), m_pRes->Release(), formats "Error reading layout file %s." into a 256-byte buffer (null-terminated at index 255), logs it to g_pExoBase->m_pDebug->WriteToErrorFile(0x213, ".\lyt.cpp", szError), sets m_bLoaded = 0, and returns 0.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - Stack frame is 0x51c bytes with /GS security cookie (szLine[512], szItemName[512], szError[256], read pointer, temp, and a single shared 16-byte CResRef slot).
 * - Marking ReadLayoutLine static __declspec(noinline) reproduces MSVC 7.1's custom internal register convention (passing buffer length 0x200 in ECX with ppBuf/szOut on stack).
 * - Non-throwing declarations (throw()) on CResRef/CLayoutFile/ReadLayoutLine allow MSVC 7.1 to coalesce all four CResRef stack lifetimes into one 16-byte slot.
 * - Rooms, tracks, obstacles, and art names allocate with C++ array new[] (7 EH unwind states 0..6); art positions and orientations inline their zero-vector and identity-quaternion initialization loops without EH states.
 */

#include <stdio.h>
#include <string.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    ~CExoString();

    CExoString& operator=(const char* szText);
    const char* CStr() const;
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    CResRef(const CExoString& sName) throw();
    CResRef operator=(const char* szName) throw();
};

struct Vector {
    float x;
    float y;
    float z;

    Vector();
};

struct CArtVector {
    float x;
    float y;
    float z;

    void Init() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    void Init() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

template <typename T>
static __forceinline T* AllocInitArray(int nCount) {
    T* p = new T[nCount];
    if (p) {
        int n = nCount;
        T* cur = p;
        while (--n >= 0) {
            cur->Init();
            cur++;
        }
        return p;
    }
    return 0;
}

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

struct CRes {
    virtual void VFunc00();
    virtual int Demand();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void Release();

    void* GetData() throw();
};

static __declspec(noinline) int ReadLayoutLine(char** ppBuf, char* szOut, int nMaxLen) throw() {
    char* p = *ppBuf;
    int nLen = 0;
    int nLimit = nMaxLen - 1;
    while (nLen < nLimit && p[nLen] != '\0' && p[nLen] != '\r' && p[nLen] != '\n') {
        szOut[nLen] = p[nLen];
        nLen++;
    }
    szOut[nLen] = '\0';
    if (nLen == 0) {
        return 0;
    }
    p += nLen;
    while (*p == '\r' || *p == '\n') {
        p++;
    }
    *ppBuf = p;
    return 1;
}

struct CLayoutFile {
    unsigned char m_pad00[0x08];
    CRes* m_pRes;
    unsigned char m_pad0C[0x14];
    int m_bLoaded;
    int m_nRoomCount;
    int m_nTrackCount;
    int m_nObstacleCount;
    int m_nDoorHookCount;
    int m_nArtCount;
    CResRef* m_pRoomNames;
    CResRef* m_pTrackNames;
    CResRef* m_pObstacleNames;
    Vector* m_pRoomPositions;
    Vector* m_pTrackPositions;
    Vector* m_pObstaclePositions;
    unsigned char m_pad50[0x14];
    CExoString* m_pArtNames;
    CArtVector* m_pArtPositions;
    CQuaternion* m_pArtOrientations;

    void SetResRef(const CResRef& resRef, int nFlag) throw();
    void Clear() throw();
    int Load(const CExoString& sName);
};

int CLayoutFile::Load(const CExoString& sName) {
    {
        CResRef resRef(sName);
        SetResRef(resRef, 0);
    }
    if (!m_pRes || !m_pRes->Demand()) {
        return 0;
    }

    Clear();
    char* pCursor = (char*)m_pRes->GetData();
    char szLine[512];
    char szItemName[512];

    do {
        if (!ReadLayoutLine(&pCursor, szLine, 512)) {
            goto fail;
        }
    } while (strcmp("beginlayout", szLine) != 0);

    if (!ReadLayoutLine(&pCursor, szLine, 512) || sscanf(szLine, " roomcount %d", &m_nRoomCount) != 1) {
        goto fail;
    }
    m_nRoomCount = (m_nRoomCount > 0) ? m_nRoomCount : 0;
    if (m_nRoomCount > 0) {
        m_pRoomNames = new CResRef[m_nRoomCount];
        m_pRoomPositions = new Vector[m_nRoomCount];
        for (int i = 0; i < m_nRoomCount; ++i) {
            if (!ReadLayoutLine(&pCursor, szLine, 512)) {
                goto fail;
            }
            int nRead = sscanf(szLine, "%s%f%f%f", szItemName, &m_pRoomPositions[i].x, &m_pRoomPositions[i].y, &m_pRoomPositions[i].z);
            if (nRead != 4) {
                goto fail;
            }
            m_pRoomNames[i] = szItemName;
        }
    }

    if (!ReadLayoutLine(&pCursor, szLine, 512) || sscanf(szLine, " trackcount %d", &m_nTrackCount) != 1) {
        goto fail;
    }
    m_nTrackCount = (m_nTrackCount > 0) ? m_nTrackCount : 0;
    if (m_nTrackCount > 0) {
        m_pTrackNames = new CResRef[m_nTrackCount];
        m_pTrackPositions = new Vector[m_nTrackCount];
        for (int i = 0; i < m_nTrackCount; ++i) {
            if (!ReadLayoutLine(&pCursor, szLine, 512)) {
                goto fail;
            }
            int nRead = sscanf(szLine, "%s%f%f%f", szItemName, &m_pTrackPositions[i].x, &m_pTrackPositions[i].y, &m_pTrackPositions[i].z);
            if (nRead != 4) {
                goto fail;
            }
            m_pTrackNames[i] = szItemName;
        }
    }

    if (!ReadLayoutLine(&pCursor, szLine, 512) || sscanf(szLine, " obstaclecount %d", &m_nObstacleCount) != 1) {
        goto fail;
    }
    m_nObstacleCount = (m_nObstacleCount > 0) ? m_nObstacleCount : 0;
    if (m_nObstacleCount > 0) {
        m_pObstacleNames = new CResRef[m_nObstacleCount];
        m_pObstaclePositions = new Vector[m_nObstacleCount];
        for (int i = 0; i < m_nObstacleCount; ++i) {
            if (!ReadLayoutLine(&pCursor, szLine, 512)) {
                goto fail;
            }
            int nRead = sscanf(szLine, "%s%f%f%f", szItemName, &m_pObstaclePositions[i].x, &m_pObstaclePositions[i].y, &m_pObstaclePositions[i].z);
            if (nRead != 4) {
                goto fail;
            }
            m_pObstacleNames[i] = szItemName;
        }
    }

    if (!ReadLayoutLine(&pCursor, szLine, 512)) {
        goto fail;
    }
    int nArtHdr = sscanf(szLine, " artplaceablecount %d", &m_nArtCount);
    if (nArtHdr != 1) {
        goto fail;
    }
    m_nArtCount = (m_nArtCount > 0) ? m_nArtCount : 0;
    if (m_nArtCount > 0) {
        m_pArtNames = new CExoString[m_nArtCount];
        m_pArtPositions = AllocInitArray<CArtVector>(m_nArtCount);
        m_pArtOrientations = AllocInitArray<CQuaternion>(m_nArtCount);
        for (int i = 0; i < m_nArtCount; ++i) {
            if (!ReadLayoutLine(&pCursor, szLine, 512)) {
                goto fail;
            }
            int nRead = sscanf(szLine, "%s%f%f%f", szItemName, &m_pArtPositions[i].x, &m_pArtPositions[i].y, &m_pArtPositions[i].z);
            if (nRead != 4) {
                goto fail;
            }
            m_pArtNames[i] = szItemName;
        }
    }

    m_bLoaded = 1;
    return 1;

fail:
    Clear();
    m_pRes->Release();
    char szError[256];
    _snprintf(szError, 256, "Error reading layout file %s.", sName.CStr());
    szError[255] = '\0';
    g_pExoBase->m_pDebug->WriteToErrorFile(0x213, ".\\lyt.cpp", szError);
    m_bLoaded = 0;
    return 0;
}
