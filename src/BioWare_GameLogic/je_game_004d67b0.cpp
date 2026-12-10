// Function: je_game_004d67b0
// Address:  0x004d67b0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:06:36.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d67b0
/*
 * Notes:
 * Subsystem: Area scene management and teardown (BioWare_GameLogic / CAreaSceneManager).
 * Role: CAreaSceneManager::ClearAllSceneEntries() resets the scene manager's active state and iterates through all registered scene entries, notifying and destroying each entry's scene node and auxiliary data object before nulling both pointers.
 * Parameters and struct layout:
 * - this (ecx): CAreaSceneManager instance. Field m_aEntries (+0x458) is an inline array of 0x74-byte CSceneEntry records; m_nEntryCount (+0x1F24) is the active entry count.
 * - CSceneEntry: m_pNode (+0x00) points to a polymorphic CSceneNode (vtable +0x04 scalar deleting destructor, vtable +0x4C NotifyEvent(int)); m_pData (+0x0C) points to a non-virtual CSceneEntryData object.
 * Algorithm and side effects:
 * Calls this->ResetSceneState() first. If m_nEntryCount > 0, iterates i from 0 to m_nEntryCount - 1 with a 0x74-byte pointer stride in esi. For each entry: if m_pNode is non-null, calls m_pNode->NotifyEvent(0xFE); re-checks m_pNode and invokes virtual delete (flag 1), then clears m_pNode to null; if m_pData is non-null, calls its non-virtual destructor and CRT operator delete, then clears m_pData to null.
 * Modding hooks and codegen details:
 * Event ID 0xFE signals final teardown to scene nodes prior to deletion. MSVC 7.1 holds `this` in ebp, index in ebx, entry pointer in esi, and m_pData in edi, reloading m_pNode after NotifyEvent because the virtual call could alias entry memory.
 */

#include "je_common.h"

class CSceneNode {
public:
    virtual void vfn00();
    virtual ~CSceneNode();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual void vfn34();
    virtual void vfn38();
    virtual void vfn3c();
    virtual void vfn40();
    virtual void vfn44();
    virtual void vfn48();
    virtual void NotifyEvent(int nEventId);
};

class CSceneEntryData {
public:
    ~CSceneEntryData();
};

struct CSceneEntry {
    CSceneNode* m_pNode;
    unsigned char m_pad04[0x8];
    CSceneEntryData* m_pData;
    unsigned char m_pad10[0x64];
};

class CAreaSceneManager {
public:
    unsigned char m_pad00[0x458];
    CSceneEntry m_aEntries[58];
    unsigned char m_pad1eb0[0x84];
    int m_nEntryCount;

    void ResetSceneState();
    void ClearAllSceneEntries();
};

void CAreaSceneManager::ClearAllSceneEntries() {
    ResetSceneState();
    for (int i = 0; i < m_nEntryCount; ++i) {
        if (m_aEntries[i].m_pNode != 0) {
            m_aEntries[i].m_pNode->NotifyEvent(0xfe);
        }
        if (m_aEntries[i].m_pNode != 0) {
            delete m_aEntries[i].m_pNode;
        }
        m_aEntries[i].m_pNode = 0;
        if (m_aEntries[i].m_pData != 0) {
            delete m_aEntries[i].m_pData;
        }
        m_aEntries[i].m_pData = 0;
    }
}
