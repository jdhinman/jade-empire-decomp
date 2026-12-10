// Function: je_game_00510c10
// Address:  0x00510c10 (695 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:41:19.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00510c10
/*
 * Notes:
 * Role & Subsystem: CRumbleEffect::LoadFrom2DA(int nRow, C2DA* p2DA) in BioWare Aurora Engine gameplay feedback/rumble subsystem. Populates a dual-channel controller rumble movie definition from a row of a 2DA table, including movie name, looping flag, and left/right motor magnitude-time sample curves.
 * 
 * Parameters & Key Offsets:
 * - this (CRumbleEffect*): +0x00 m_LeftChannel (CRumbleChannel, 0x10 B), +0x10 m_RightChannel (CRumbleChannel, 0x10 B), +0x20 m_bLooping (int), +0x24 m_sMovie (CExoString, 0x0c B).
 * - CRumbleChannel: +0x00 float* m_pMagnitudes, +0x04 float* m_pTimes, +0x08 int m_nSampleCount, +0x0c int m_nField0C.
 * - p2DA (C2DA*): +0x1c embedded C2DATable (virtual GetRowCount at vtable +0x08).
 * 
 * Algorithm & Side Effects:
 * Checks nRow < p2DA->m_Table.GetRowCount(). Reads "Movie" into m_sMovie and normalizes it to lowercase via AsLowerCase(). Reads "Looping" into m_bLooping. Reads "LSamples", allocates m_LeftChannel, and iterates i = 0 .. GetSampleCount() - 1 formatting "LMagnitude%d" and "LTime%d" (1-based) to fetch float samples and store them via bounds-checked SetSample. Repeats the exact process for "RSamples", "RMagnitude%d", and "RTime%d" on m_RightChannel.
 * 
 * Compiler Codegen (MSVC 7.1 /O2 /EHsc):
 * Uses a 0x24-byte SEH frame with 6 unwind states (sColName plus temporary CExoString column keys and AsLowerCase return). Declaring fTime, fMag, and shared loop index i outside the loops and querying GetSampleCount() aligns callee-saved register allocation (ebx=this, edi=p2DA, ebp=nRow, esi=i/&m_sMovie) and exact stack slot reuse of argument slots for nSamples and i+1.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
    CExoString AsLowerCase() const;
    void __cdecl Format(const char* szFormat, ...);
};

struct C2DATable {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual int GetRowCount(); // +0x08
};

struct C2DA {
    unsigned char m_pad00[0x1c];
    C2DATable m_Table; // +0x1c

    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* pOut);
    int GetFLOATEntry(int nRow, const CExoString& sColumn, float* pOut);
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pOut);
};

struct CRumbleChannel {
    float* m_pMagnitudes; // +0x00
    float* m_pTimes;      // +0x04
    int m_nSampleCount;   // +0x08
    int m_nField0C;       // +0x0c

    void Allocate(int nCount);

    int GetSampleCount() const {
        return m_nSampleCount;
    }

    void SetSample(int nIndex, float fMag, float fTime) {
        if (nIndex >= 0 && nIndex < m_nSampleCount && m_pTimes && m_pMagnitudes) {
            m_pMagnitudes[nIndex] = fMag;
            m_pTimes[nIndex] = fTime;
        }
    }
};

struct CRumbleEffect {
    CRumbleChannel m_LeftChannel;  // +0x00..+0x0f
    CRumbleChannel m_RightChannel; // +0x10..+0x1f
    int m_bLooping;                // +0x20
    CExoString m_sMovie;           // +0x24..+0x2f

    void LoadFrom2DA(int nRow, C2DA* p2DA);
};

void CRumbleEffect::LoadFrom2DA(int nRow, C2DA* p2DA) {
    if (nRow < p2DA->m_Table.GetRowCount()) {
        CExoString sColName;
        float fTime;
        float fMag;
        p2DA->GetCExoStringEntry(nRow, "Movie", &m_sMovie);
        m_sMovie = m_sMovie.AsLowerCase();

        p2DA->GetINTEntry(nRow, "Looping", &m_bLooping);

        int nSamples;
        p2DA->GetINTEntry(nRow, "LSamples", &nSamples);
        m_LeftChannel.Allocate(nSamples);

        int i;
        for (i = 0; i < m_LeftChannel.GetSampleCount(); i++) {
            sColName.Format("LMagnitude%d", i + 1);
            p2DA->GetFLOATEntry(nRow, sColName, &fMag);
            sColName.Format("LTime%d", i + 1);
            p2DA->GetFLOATEntry(nRow, sColName, &fTime);
            m_LeftChannel.SetSample(i, fMag, fTime);
        }

        p2DA->GetINTEntry(nRow, "RSamples", &nSamples);
        m_RightChannel.Allocate(nSamples);

        for (i = 0; i < m_RightChannel.GetSampleCount(); i++) {
            sColName.Format("RMagnitude%d", i + 1);
            p2DA->GetFLOATEntry(nRow, sColName, &fMag);
            sColName.Format("RTime%d", i + 1);
            p2DA->GetFLOATEntry(nRow, sColName, &fTime);
            m_RightChannel.SetSample(i, fMag, fTime);
        }
    }
}
