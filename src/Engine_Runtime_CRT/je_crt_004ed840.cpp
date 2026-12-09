// Function: je_crt_004ed840
// Address:  0x004ed840 (632 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:40:17.060Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed840
/*
 * Notes:
 * Subsystem & Role: CGameArea::~CGameArea tears down an active BioWare Aurora game area instance, releasing owned camera, linked node data, path grid, trigger/sub-object entries, and all 14 member/base subobjects in reverse construction order.
 * 
 * Key Class Offsets & Subobjects:
 * - Base class: CGameObject (size 0x7f4, virtual destructor called at SEH state 0 -> -1).
 * - +0x7f4, +0x964, +0x9dc, +0x9e8, +0x9f4: five CExoString members (area name, music track, scripts).
 * - +0x998: CAreaLightingState subobject.
 * - +0xa10: CExoArrayList<CAreaTriggerObject*> m_aEntries; +0xa1c: CExoArrayList<int> m_aIndices.
 * - +0xa28: CAreaRegionData m_aRegions[13] (0x8c bytes each, torn down via __ehvec_dtor).
 * - +0x1148: CExoLinkedList<CAreaNodeData> m_listNodes (m_pHead at +0x1148).
 * - +0x117c: CCameraManager* m_pCameraManager (deleted and nulled).
 * - +0x1184: CAreaPathGrid m_PathGrid (Clear() called in body before member destruction).
 * - +0x11e8: CAreaVisibilitySet m_VisSet; +0x127c: CAreaAudioController m_AudioController.
 * 
 * Algorithm & Side Effects:
 * Deletes and zeroes m_pCameraManager if non-null, drains m_listNodes by deleting GetHead() and calling RemoveHead(), clears m_PathGrid, then drains m_aEntries by fetching m_aEntries[0], removing index 0 via DelIndex(0) (with exobase.h assertions at lines 0x72b, 0x7ee, 0x7f5), virtually deleting each entry, and freeing the backing buffer before unwinding all 14 SEH member/base states.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC 7.1 /O2 /G7 (Pentium 4 tuning: add [esi+0xa10], -1 and add edi, 1). Using nIndex directly as the shift-loop counter inside DelIndex keeps edi live across the 0x7ee assert, preventing &m_listNodes from being CSE-hoisted into ebp; caching nNum = m_aEntries.m_nNum in the while loop preserves the hoisted 0x72b bounds-check assert before the loop top.
 */

// CGameArea::~CGameArea - BioWare Aurora Engine Area Destructor

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x08];
    CExoAssertHandler* m_pAssertHandler;

    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    ~CExoString();
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void DelIndex(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->GetAssertHandler()->Assert(0x7ee, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        m_nNum--;
        for (; nIndex < m_nNum; nIndex++) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
        }
        if (m_nNum < 0) {
            g_pExoBase->GetAssertHandler()->Assert(0x7f5, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
    }

    void Free() {
        if (m_pElements) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nArraySize = 0;
        }
        m_nNum = 0;
    }
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;
};

template <class T>
class CExoLinkedList {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    int m_nCount;

    ~CExoLinkedList();
    void RemoveHead();

    T* GetHead() {
        if (!m_pHead)
            return 0;
        return (T*)m_pHead->m_pObject;
    }
};

struct CAreaNodeData {
    int m_nField00;
};

class CAreaTriggerObject {
public:
    virtual ~CAreaTriggerObject();
};

class CAreaLightingState {
public:
    unsigned char m_nData[0x44];
    ~CAreaLightingState();
};

class CAreaRegionData {
public:
    unsigned char m_nData[0x8c];
    ~CAreaRegionData();
};

class CCameraManager {
public:
    int m_nField00;
    ~CCameraManager();
};

class CAreaPathGrid {
public:
    unsigned char m_nData[0x64];
    ~CAreaPathGrid();
    void Clear();
};

class CAreaVisibilitySet {
public:
    unsigned char m_nData[0x94];
    ~CAreaVisibilitySet();
};

class CAreaAudioController {
public:
    unsigned char m_nData[0x10];
    ~CAreaAudioController();
};

class CGameObject {
public:
    unsigned char m_nBaseData[0x7f0];
    virtual ~CGameObject();
};

class CGameArea : public CGameObject {
public:
    CExoString m_sAreaName;                        // +0x7f4
    unsigned char m_nPad800[0x164];                // +0x800..+0x963
    CExoString m_sMusicTrack;                      // +0x964
    unsigned char m_nPad970[0x28];                 // +0x970..+0x997
    CAreaLightingState m_Lighting;                 // +0x998..+0x9db
    CExoString m_sScriptOnEnter;                   // +0x9dc
    CExoString m_sScriptOnExit;                    // +0x9e8
    CExoString m_sScriptOnHeartbeat;               // +0x9f4
    unsigned char m_nPadA00[0x10];                 // +0xa00..+0xa0f
    CExoArrayList<CAreaTriggerObject*> m_aEntries; // +0xa10
    CExoArrayList<int> m_aIndices;                 // +0xa1c
    CAreaRegionData m_aRegions[13];                // +0xa28..+0x1143
    unsigned char m_nPad1144[0x04];                // +0x1144..+0x1147
    CExoLinkedList<CAreaNodeData> m_listNodes;     // +0x1148..+0x1153
    unsigned char m_nPad1154[0x28];                // +0x1154..+0x117b
    CCameraManager* m_pCameraManager;              // +0x117c
    unsigned char m_nPad1180[0x04];                // +0x1180..+0x1183
    CAreaPathGrid m_PathGrid;                      // +0x1184..+0x11e7
    CAreaVisibilitySet m_VisSet;                   // +0x11e8..+0x127b
    CAreaAudioController m_AudioController;        // +0x127c

    virtual ~CGameArea();
};

CGameArea::~CGameArea() {
    if (m_pCameraManager) {
        delete m_pCameraManager;
        m_pCameraManager = 0;
    }

    while (m_listNodes.m_pHead != 0) {
        CAreaNodeData* pNode = m_listNodes.GetHead();
        delete pNode;
        m_listNodes.RemoveHead();
    }

    m_PathGrid.Clear();

    int nNum = m_aEntries.m_nNum;
    while (nNum > 0) {
        CAreaTriggerObject* pEntry = m_aEntries[0];
        m_aEntries.DelIndex(0);
        delete pEntry;
        nNum = m_aEntries.m_nNum;
    }
    m_aEntries.Free();
}
