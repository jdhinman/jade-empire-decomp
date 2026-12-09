// Function: je_crt_004ba3d0
// Address:  0x004ba3d0 (666 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:11:52.842Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ba3d0
/*
 * Notes:
 * Subsystem & Role:
 * CSceneGroupManager::DeactivateCurrentGroup (VA 0x004ba3d0, 666 bytes, __thiscall, 0 stack args) deactivates all primary and secondary scene tracks belonging to the currently active scene group and optionally releases group track buffers and resets the sub-controller state.
 * 
 * Struct Layouts & Key Offsets:
 * - CSceneGroupManager (this in ECX):
 *   - +0x37c (CSceneSubController*): m_pSubController; receives ClearState(0, 0, 0, 0) at 0x00453aa0 when m_bKeepLoaded is zero.
 *   - +0x394 (int): m_bKeepLoaded; if non-zero, skips releasing tracks and clearing the sub-controller.
 *   - +0x464 (CExoArrayList<CSceneGroup*>, 12 bytes: count at +0x464, allocated at +0x468, data pointer at +0x46c): array of scene group pointers.
 *   - +0x584 (int): m_nActiveGroupIndex; -1 indicates no active group.
 * - CSceneGroup:
 *   - +0x00 (unsigned int): m_nFlags; bit 31 (0x80000000) indicates disabled/inactive state.
 *   - +0xcc (CSceneTrack*): m_pPrimaryTracks, contiguous array of 0x58-byte polymorphic track objects.
 *   - +0xd4 (CSceneTrack*): m_pSecondaryTracks, contiguous array of 0x58-byte polymorphic track objects.
 *   - +0xec (int): m_nPrimaryTrackCount.
 *   - +0x100 (int): m_nSecondaryTrackCount.
 * - CSceneTrack (size 0x58): vtable +0x08 SetActive(0), vtable +0x0c GetVisualNode(0xff) returning a CVisualNode* whose vtable +0x90 SetRenderState(0, 0, 0, 3) is invoked.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_nActiveGroupIndex == -1 or if the active group's IsEnabled() check (bit 31 clear) returns 0.
 * 2. Iterates 0..m_nPrimaryTrackCount-1; when m_pPrimaryTracks is non-null, calls SetActive(0) and GetVisualNode(0xff)->SetRenderState(0, 0, 0, 3) on each 0x58-byte track element.
 * 3. Repeats the identical deactivation loop across 0..m_nSecondaryTrackCount-1 for m_pSecondaryTracks.
 * 4. If m_bKeepLoaded == 0, invokes CSceneGroup::ReleaseTracks (0x0046ce60) on the active group and, if m_pSubController is non-null, calls ClearState(0, 0, 0, 0) (0x00453aa0).
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Every access to m_aGroups[m_nActiveGroupIndex] inlines CExoArrayList::operator[] with the exobase.h line 0x72b bounds assert (g_pExoBase->m_pDebug->Assert), producing 8 distinct bounds checks.
 * - Returning int from IsEnabled() causes MSVC .NET 2003 (/O2 /Ob2) to emit shr eax, 0x1f; not eax; test al, 1 instead of 8-bit not al.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pData;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CVisualNode {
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
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void SetRenderState(int a, int b, int c, int d); // +0x90
};

struct CSceneTrack {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetActive(int nActive);         // +0x08
    virtual CVisualNode* GetVisualNode(int nId); // +0x0c

    unsigned char m_pad04[0x54]; // total size 0x58

    void ResetTrack() {
        SetActive(0);
        GetVisualNode(0xff)->SetRenderState(0, 0, 0, 3);
    }
};

struct CSceneGroup {
    unsigned int m_nFlags;
    unsigned char m_pad04[0xc8];
    CSceneTrack* m_pPrimaryTracks;   // +0xcc
    unsigned char m_padD0[0x04];
    CSceneTrack* m_pSecondaryTracks; // +0xd4
    unsigned char m_padD8[0x14];
    int m_nPrimaryTrackCount;        // +0xec
    unsigned char m_padF0[0x10];
    int m_nSecondaryTrackCount;      // +0x100

    int IsEnabled() const {
        return (m_nFlags & 0x80000000u) == 0;
    }

    void ReleaseTracks();
};

struct CSceneSubController {
    void ClearState(int a, int b, int c, int d);
};

struct CSceneGroupManager {
    unsigned char m_pad00[0x37c];
    CSceneSubController* m_pSubController; // +0x37c
    unsigned char m_pad380[0x14];
    int m_bKeepLoaded;                     // +0x394
    unsigned char m_pad398[0xcc];
    CExoArrayList<CSceneGroup*> m_aGroups; // +0x464
    unsigned char m_pad470[0x114];
    int m_nActiveGroupIndex;               // +0x584

    void DeactivateCurrentGroup();
};

void CSceneGroupManager::DeactivateCurrentGroup() {
    if (m_nActiveGroupIndex == -1) {
        return;
    }
    if (!m_aGroups[m_nActiveGroupIndex]->IsEnabled()) {
        return;
    }

    for (int i = 0; i < m_aGroups[m_nActiveGroupIndex]->m_nPrimaryTrackCount; i++) {
        if (m_aGroups[m_nActiveGroupIndex]->m_pPrimaryTracks != 0) {
            m_aGroups[m_nActiveGroupIndex]->m_pPrimaryTracks[i].ResetTrack();
        }
    }

    for (int i = 0; i < m_aGroups[m_nActiveGroupIndex]->m_nSecondaryTrackCount; i++) {
        if (m_aGroups[m_nActiveGroupIndex]->m_pSecondaryTracks != 0) {
            m_aGroups[m_nActiveGroupIndex]->m_pSecondaryTracks[i].ResetTrack();
        }
    }

    if (m_bKeepLoaded == 0) {
        m_aGroups[m_nActiveGroupIndex]->ReleaseTracks();
        if (m_pSubController != 0) {
            m_pSubController->ClearState(0, 0, 0, 0);
        }
    }
}
