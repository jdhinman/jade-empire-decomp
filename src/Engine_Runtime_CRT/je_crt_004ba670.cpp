// Function: je_crt_004ba670
// Address:  0x004ba670 (743 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:13:11.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ba670
/*
 * Notes:
 * Subsystem & Role:
 * CSceneGroupManager::SetGroupOpenState (VA 0x004ba670, 743 bytes, __thiscall, 1 stack arg `int bOpen`, ret 0x4) is the sister method of DeactivateCurrentGroup (0x004ba3d0). It transitions all primary and secondary tracks in the active scene group between open and closed visual states.
 * 
 * Struct Layouts & Key Offsets:
 * - CSceneGroupManager (this in ECX, polymorphic):
 *   - vtable +0xcc: GetOwnerTrack() returning CSceneTrack*, checked together with its GetVisualNode(0xff) before mutating each track.
 *   - +0x464 (CExoArrayList<CSceneGroup*>, 12 bytes: count at +0x464, allocated at +0x468, data at +0x46c): list of scene groups.
 *   - +0x584 (int): m_nActiveGroupIndex (-1 when inactive).
 * - CSceneGroup:
 *   - +0x00 (unsigned int): m_nFlags; bit 31 clear indicates an enabled group.
 *   - +0xcc (CSceneTrack*): m_pPrimaryTracks (stride 0x58), count at +0xec.
 *   - +0xd4 (CSceneTrack*): m_pSecondaryTracks (stride 0x58), count at +0x100.
 * - CSceneTrack (size 0x58): vtable +0x0c GetVisualNode(0xff) returning CVisualNode*.
 * - CVisualNode: vtable +0x18 PlayAnimation(const char*, float, int, int, float, int).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_nActiveGroupIndex == -1 or the active group's IsEnabled() check fails.
 * 2. Iterates 0..m_nPrimaryTrackCount-1: when m_pPrimaryTracks is non-null and the track's visual node, GetOwnerTrack(), and the owner track's visual node are all non-null, calls PlayAnimation("open"/"closed", 1.0f, 3, 0, -1.0f, 0) via an if/else branch and calls SetVisualNodeVisible (0x005ab080, __cdecl) with (pNode, bOpen != 0).
 * 3. Iterates 0..m_nSecondaryTrackCount-1 over m_pSecondaryTracks with the same triple null guard, invoking SetVisualNodeVisible(pNode, bOpen != 0) without playing an animation.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2). Writing an explicit if/else for the "open"/"closed" PlayAnimation call causes MSVC to hoist the shared GetVisualNode(0xff) call and common arguments before the branch and tail-merge the virtual call, keeping the stack frame at 4 bytes (push ecx).
 * - Every m_aGroups[m_nActiveGroupIndex] access inlines the exobase.h line 0x72b bounds assert (7 checks total).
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
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int nFlags, int nUnk1, float fBlend, int nUnk2); // +0x18
};

extern void SetVisualNodeVisible(CVisualNode* pNode, bool bVisible);

struct CSceneTrack {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void SetActive(int nActive);         // +0x08
    virtual CVisualNode* GetVisualNode(int nId); // +0x0c

    unsigned char m_pad04[0x54]; // total size 0x58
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
};

struct CSceneGroupManager {
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8();
    virtual CSceneTrack* GetOwnerTrack(); // +0xcc

    unsigned char m_pad04[0x460];
    CExoArrayList<CSceneGroup*> m_aGroups; // +0x464
    unsigned char m_pad470[0x114];
    int m_nActiveGroupIndex;               // +0x584

    void SetGroupOpenState(int bOpen);
};

void CSceneGroupManager::SetGroupOpenState(int bOpen) {
    if (m_nActiveGroupIndex == -1) {
        return;
    }
    if (!m_aGroups[m_nActiveGroupIndex]->IsEnabled()) {
        return;
    }

    for (int i = 0; i < m_aGroups[m_nActiveGroupIndex]->m_nPrimaryTrackCount; i++) {
        if (m_aGroups[m_nActiveGroupIndex]->m_pPrimaryTracks != 0) {
            CSceneTrack* pTrack = &m_aGroups[m_nActiveGroupIndex]->m_pPrimaryTracks[i];
            if (pTrack->GetVisualNode(0xff) != 0 && GetOwnerTrack() != 0 && GetOwnerTrack()->GetVisualNode(0xff) != 0) {
                if (bOpen) {
                    pTrack->GetVisualNode(0xff)->PlayAnimation("open", 1.0f, 3, 0, -1.0f, 0);
                } else {
                    pTrack->GetVisualNode(0xff)->PlayAnimation("closed", 1.0f, 3, 0, -1.0f, 0);
                }
                SetVisualNodeVisible(pTrack->GetVisualNode(0xff), bOpen != 0);
            }
        }
    }

    for (int i = 0; i < m_aGroups[m_nActiveGroupIndex]->m_nSecondaryTrackCount; i++) {
        if (m_aGroups[m_nActiveGroupIndex]->m_pSecondaryTracks != 0) {
            CSceneTrack* pTrack = &m_aGroups[m_nActiveGroupIndex]->m_pSecondaryTracks[i];
            if (pTrack->GetVisualNode(0xff) != 0 && GetOwnerTrack() != 0 && GetOwnerTrack()->GetVisualNode(0xff) != 0) {
                SetVisualNodeVisible(pTrack->GetVisualNode(0xff), bOpen != 0);
            }
        }
    }
}
