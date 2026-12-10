// Function: je_anim_00405430
// Address:  0x00405430 (1735 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:42:50.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00405430
/*
 * Notes:
 * `CAnimationContainer::LoadAnimations()` loads the `animations.2da` resource table, initializes the container's `CAnimEntry` array, builds priority-ordered parent-child fallback chains, and partitions weighted animation variants into group descriptors stored in `m_lstGroups`.
 * 
 * Key Structures & Offsets:
 * - `CAnimationContainer`: `+0x00` `CAnimEntry* m_pAnimations` (80-byte elements, `0x50` B each), `+0x04` `int m_nCount`, `+0x08` `CAnimGroupList m_lstGroups` (`CExoArrayList<SAnimGroup>` with 12-byte `{ m_nGroupId, m_fTotalWeight, m_nFirstAnimIdx }` entries).
 * - `CAnimEntry` (`0x50` B): `+0x00` `CExoString m_sName` (col `1`), `+0x0c` `float m_fSpeed` (col `2`, default `1.0f`), `+0x10` `float m_fBlendTime` (col `9`, default `-1.0f`), `+0x14`/`+0x18`/`+0x1c` integer flags (cols `3`/`4`/`5`), `+0x20`/`+0x24`/`+0x28`/`+0x2c`/`+0x4c` boolean flags (cols `6`/`8`/`0xa`/`0xb`/`0x1a`), `+0x34` `int m_nPriority` (col `0x11`), `+0x38` `int m_nNextChild`, `+0x3c` `int m_nNextInGroup`, `+0x40` `float m_fWeight` (col `0x12`), `+0x44` `int m_nField44`, `+0x48` `float m_fScale` (col `0x14`, default `1.0f`).
 * - Temporary `SAnimLink[m_nCount]` (`0x10` B each): tracks `m_nPrevIdx` (`+0x00`), `m_bProcessed` (`+0x04`), `m_nGroupId` (`+0x08`, col `0xc`), and `m_nParentCount` (`+0x0c`).
 * 
 * Algorithm & Side Effects:
 * 1. Allocates `new C2DA("animations", 0)`, loads the table, reads row count via `m_Table.GetNumRows()`, and allocates `m_pAnimations = new CAnimEntry[m_nCount]` (via `__ehvec_ctor`) and `pLinks = new SAnimLink[m_nCount]`.
 * 2. For each row `i`, populates scalar/boolean fields from columns `1..0x1a`, then parses column `0x10` (parent list) with `sscanf(sTemp.CStr() + nParseOffset, "%d%n", &nParentIdx, &nCharsRead)`. Each non-negative parent index is asserted `< i` (`.\\canimationcontainer.cpp:0xe3`), walked up `m_nPrevIdx` while `m_nPriority` is strictly greater than row `i`'s priority, spliced into the doubly-linked `m_nNextChild`/`m_nPrevIdx` chain, and validated against multi-parent priority conflicts (`0xfe`).
 * 3. Deletes `p2DA`, then iterates unprocessed animation rows by `m_nGroupId`: sums positive `m_fWeight` values, chains positive-weight entries via `m_nNextInGroup` (pointing zero-weight entries at `nFirstInGroup`), and appends a `SAnimGroup` record to `m_lstGroups` whenever `fTotalWeight > 0.0f`. Frees `pLinks`.
 * 
 * Compiler & Codegen Details:
 * - Compiled under MSVC 7.1 `/O2 /EHsc /G7`. Hoisting `nCharsRead`, `nParseOffset`, and `nParentIdx` to function scope before the `for` loop reproduces the exact `/G7` scheduling order of `add DWORD PTR [eax+0x4], 1` before `mov ecx, DWORD PTR [esp+0x24]` and matches all 541 instructions verbatim (`stack_delta = 0`).
 */

extern "C" int __cdecl sscanf(const char* pBuffer, const char* pFormat, ...);

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

class CResRef {
public:
    char m_szName[16];

    CResRef(const char* pName);
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    const char* CStr() const;
};

class C2DATable {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual int GetNumRows(); // +0x08
    virtual int GetStringEntry(int nRow, int nCol, CExoString* pOut); // +0x0c
};

class C2DA {
public:
    int m_nPad04[6];
    C2DATable m_Table; // +0x1c
    int m_nPad20[25];  // total 0x84 bytes

    C2DA(CResRef resName, int bArg2);
    virtual ~C2DA();
    void Load2DArray();
    int GetFloatEntry(int nRow, int nCol, float* pOut);
    int GetIntEntry(int nRow, int nCol, int* pOut);
};

class CAnimEntry {
public:
    CExoString m_sName;    // +0x00
    float m_fSpeed;        // +0x0c
    float m_fBlendTime;    // +0x10
    int m_nCol3;           // +0x14
    int m_nCol4;           // +0x18
    int m_nCol5;           // +0x1c
    int m_bCol6;           // +0x20
    int m_bCol8;           // +0x24
    int m_bColA;           // +0x28
    int m_bColB;           // +0x2c
    int m_nPad30;          // +0x30
    int m_nPriority;       // +0x34
    int m_nNextChild;      // +0x38
    int m_nNextInGroup;    // +0x3c
    float m_fWeight;       // +0x40
    int m_nField44;        // +0x44
    float m_fScale;        // +0x48
    int m_bCol1A;          // +0x4c

    CAnimEntry();
    ~CAnimEntry();
};

struct SAnimLink {
    int m_nPrevIdx;        // +0x00
    int m_bProcessed;      // +0x04
    int m_nGroupId;        // +0x08
    int m_nParentCount;    // +0x0c
};

struct SAnimGroup {
    int m_nGroupId;        // +0x00
    float m_fTotalWeight;  // +0x04
    int m_nFirstAnimIdx;   // +0x08
};

class CAnimGroupList {
public:
    int m_nCount;          // +0x00
    int m_nAlloc;          // +0x04
    SAnimGroup* m_pData;   // +0x08

    void Allocate(int nSize);

    void Add(const SAnimGroup& item) {
        if (m_nCount > m_nAlloc) {
            g_pExoBase->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc != 0 ? m_nAlloc * 2 : 16);
        }
        m_pData[m_nCount] = item;
        m_nCount++;
    }
};

class CAnimationContainer {
public:
    CAnimEntry* m_pAnimations; // +0x00
    int m_nCount;              // +0x04
    CAnimGroupList m_lstGroups; // +0x08

    void LoadAnimations();
};

void CAnimationContainer::LoadAnimations() {
    CExoString sTemp;
    C2DA* p2DA = new C2DA("animations", 0);
    p2DA->Load2DArray();

    m_nCount = p2DA->m_Table.GetNumRows();
    m_pAnimations = new CAnimEntry[m_nCount];
    SAnimLink* pLinks = new SAnimLink[m_nCount];

    int nIntVal;
    float fFloatVal;
    int nCharsRead;
    int nParseOffset;
    int nParentIdx;

    for (int i = 0; i < m_nCount; ++i) {
        pLinks[i].m_nPrevIdx = -1;
        pLinks[i].m_bProcessed = 0;
        pLinks[i].m_nGroupId = 0;
        pLinks[i].m_nParentCount = 0;
        m_pAnimations[i].m_nNextChild = -1;
        m_pAnimations[i].m_nField44 = 0;

        p2DA->m_Table.GetStringEntry(i, 1, &sTemp);
        m_pAnimations[i].m_sName = sTemp;

        m_pAnimations[i].m_fSpeed = 1.0f;
        if (p2DA->GetFloatEntry(i, 2, &fFloatVal)) {
            m_pAnimations[i].m_fSpeed = fFloatVal;
        }

        m_pAnimations[i].m_nCol3 = -1;
        if (p2DA->GetIntEntry(i, 3, &nIntVal)) {
            m_pAnimations[i].m_nCol3 = nIntVal;
        }

        m_pAnimations[i].m_nCol4 = -1;
        if (p2DA->GetIntEntry(i, 4, &nIntVal)) {
            m_pAnimations[i].m_nCol4 = nIntVal;
        }

        m_pAnimations[i].m_nCol5 = 0;
        if (p2DA->GetIntEntry(i, 5, &nIntVal)) {
            m_pAnimations[i].m_nCol5 = nIntVal;
        }

        m_pAnimations[i].m_bCol6 = 0;
        if (p2DA->GetIntEntry(i, 6, &nIntVal) && nIntVal != 0) {
            m_pAnimations[i].m_bCol6 = 1;
        }

        m_pAnimations[i].m_bCol8 = 0;
        if (p2DA->GetIntEntry(i, 8, &nIntVal) && nIntVal != 0) {
            m_pAnimations[i].m_bCol8 = 1;
        }

        m_pAnimations[i].m_bCol1A = 0;
        if (p2DA->GetIntEntry(i, 0x1a, &nIntVal) && nIntVal != 0) {
            m_pAnimations[i].m_bCol1A = 1;
        }

        m_pAnimations[i].m_fBlendTime = -1.0f;
        if (p2DA->GetFloatEntry(i, 9, &fFloatVal)) {
            m_pAnimations[i].m_fBlendTime = fFloatVal;
        }

        m_pAnimations[i].m_bColA = 0;
        if (p2DA->GetIntEntry(i, 0xa, &nIntVal) && nIntVal != 0) {
            m_pAnimations[i].m_bColA = 1;
        }

        m_pAnimations[i].m_bColB = 0;
        if (p2DA->GetIntEntry(i, 0xb, &nIntVal) && nIntVal != 0) {
            m_pAnimations[i].m_bColB = 1;
        }

        if (p2DA->GetIntEntry(i, 0xc, &nIntVal)) {
            pLinks[i].m_nGroupId = nIntVal;
        }

        m_pAnimations[i].m_nPriority = 0;
        if (p2DA->GetIntEntry(i, 0x11, &nIntVal)) {
            m_pAnimations[i].m_nPriority = nIntVal;
        }

        p2DA->m_Table.GetStringEntry(i, 0x10, &sTemp);
        nCharsRead = 0;
        nParseOffset = 0;
        while (sscanf(sTemp.CStr() + nParseOffset, "%d%n", &nParentIdx, &nCharsRead) == 1) {
            if (nParentIdx < 0) {
                break;
            }
            nParseOffset += nCharsRead;
            if (sTemp.CStr()[nParseOffset] != '\0') {
                nParseOffset++;
            }
            pLinks[i].m_nParentCount++;
            if (nParentIdx >= i) {
                g_pExoBase->m_pDebug->Assert(0xe3, ".\\canimationcontainer.cpp", 0);
            }

            int nInsertAfter = nParentIdx;
            while (pLinks[nInsertAfter].m_nPrevIdx >= 0 && m_pAnimations[nInsertAfter].m_nPriority > m_pAnimations[i].m_nPriority) {
                nInsertAfter = pLinks[nInsertAfter].m_nPrevIdx;
            }

            int nOldNext = m_pAnimations[nInsertAfter].m_nNextChild;
            m_pAnimations[nInsertAfter].m_nNextChild = i;
            pLinks[i].m_nPrevIdx = nInsertAfter;
            m_pAnimations[i].m_nNextChild = nOldNext;
            if (nOldNext >= 0) {
                pLinks[nOldNext].m_nPrevIdx = i;
            }

            if (pLinks[nInsertAfter].m_nParentCount >= 2 && nParentIdx != nInsertAfter) {
                g_pExoBase->m_pDebug->Assert(0xfe, ".\\canimationcontainer.cpp", 0);
            }
        }

        m_pAnimations[i].m_fWeight = 0.0f;
        if (p2DA->GetFloatEntry(i, 0x12, &fFloatVal)) {
            m_pAnimations[i].m_fWeight = fFloatVal;
        }

        m_pAnimations[i].m_fScale = 1.0f;
        if (p2DA->GetFloatEntry(i, 0x14, &fFloatVal)) {
            m_pAnimations[i].m_fScale = fFloatVal;
        }
    }

    delete p2DA;

    for (int i = 0; i < m_nCount; ++i) {
        while (i < m_nCount && pLinks[i].m_bProcessed) {
            ++i;
        }
        if (i >= m_nCount) {
            break;
        }

        float fTotalWeight = 0.0f;
        int nGroupId = pLinks[i].m_nGroupId;
        int nFirstInGroup = -1;
        for (int j = i; j < m_nCount; ++j) {
            if (pLinks[j].m_nGroupId == nGroupId && m_pAnimations[j].m_fWeight > 0.0f) {
                fTotalWeight += m_pAnimations[j].m_fWeight;
                if (nFirstInGroup < 0) {
                    nFirstInGroup = j;
                }
            }
        }

        int nPrevInGroup = -1;
        for (int j = i; j < m_nCount; ++j) {
            if (pLinks[j].m_nGroupId == nGroupId) {
                pLinks[j].m_bProcessed = 1;
                if (m_pAnimations[j].m_fWeight > 0.0f) {
                    if (nPrevInGroup >= 0) {
                        m_pAnimations[nPrevInGroup].m_nNextInGroup = j;
                    }
                    nPrevInGroup = j;
                } else {
                    m_pAnimations[j].m_nNextInGroup = nFirstInGroup;
                }
            }
        }

        if (fTotalWeight > 0.0f) {
            SAnimGroup group;
            group.m_nGroupId = nGroupId;
            group.m_fTotalWeight = fTotalWeight;
            group.m_nFirstAnimIdx = nFirstInGroup;
            m_lstGroups.Add(group);
        }
    }

    delete[] pLinks;
}
