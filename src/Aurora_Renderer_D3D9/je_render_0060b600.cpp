// Function: je_render_0060b600
// Address:  0x0060b600 (668 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:13:12.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060b600
/*
 * Notes:
 * CAurLookAtController::CreateLookAtAnimation() constructs a procedural look-at CAurAnimation ("LookAtAnimation") and node hierarchy mirroring the parent chain of CAurLookAtController::m_pTargetNode (offset +0x1C), storing the animation pointer at +0x08.
 * 
 * It allocates a 0x8C-byte CAurAnimation using CAurAnimation::operator new (0x59cfd0) and a 0x60-byte leaf CAurAnimNode ("looking"), copying the 16-bit node number from m_pTargetNode->m_pData->m_nNodeNumber (+0x04 -> +0x04). It then walks upward through m_pTargetNode->m_pParent (+0x34), creating a "lookingParent" CAurAnimNode for each ancestor, resizing its m_aChildren array (+0x2C/+0x30) via inlined SetSize(m_nNum + 1) to append the current animation node, copying the ancestor's node number, and linking m_pParent (+0x0C) and m_pAnimation (+0x08). The top-most node is assigned to CAurAnimation::m_pRootNode (+0x28) with a null parent.
 * 
 * On the leaf "looking" node, it allocates 1 controller key (m_aControllerKeys at +0x40), appends 2 uint16_t keyframe times (0 and 0x40) to m_aControllerTimes (+0x4C), and appends 8 floats forming two identity quaternions (0, 0, 0, 1) to m_aControllerData (+0x54). The key header is configured as an orientation controller (m_nType = 0x14, m_nUnknown04 = 0xFFFF, m_nNumRows = 2, m_nNumColumns = 3). Direct pointers to the start and end quaternions are cached in m_pStartOrientation (+0x34) and m_pEndOrientation (+0x30), and m_fDuration (+0x28) is written to both CAurAnimation::m_fLength (+0x50) and m_fTransitionTime (+0x54).
 * 
 * Codegen note: Compiled with /G7 and /EHsc (sub esp, 0x0C, 3 EH states for new CAurAnimation / new CAurAnimNode). Calling m_aChildren.SetSize(m_nNum + 1) directly (without an Add wrapper) reproduces the exact dual [esi+0x30] load and lea edx,[eax*4+0x0] allocation scaling.
 */

#include "je_common.h"

struct CAurNodeData {
    uint8_t m_pad00[0x04];
    uint16_t m_nNodeNumber; // +0x04
};

struct CAurSceneNode {
    uint8_t m_pad00[0x04];
    CAurNodeData* m_pData;   // +0x04
    uint8_t m_pad08[0x2C];
    CAurSceneNode* m_pParent; // +0x34
};

struct CAurControllerKey {
    uint32_t m_nType;       // +0x00
    uint16_t m_nUnknown04;  // +0x04
    uint16_t m_nNumRows;    // +0x06
    uint16_t m_nTimeOffset; // +0x08
    uint16_t m_nDataOffset; // +0x0A
    uint8_t m_nNumColumns;  // +0x0C
    uint8_t m_pad0D[0x03];
};

struct CAurKeyArray {
    CAurControllerKey* m_pData; // +0x00
    int m_nNum;                 // +0x04
    int m_nAllocated;           // +0x08

    void Allocate(int nCount);
    __forceinline void SetSize(int nCount) { Allocate(nCount); m_nNum = nCount; }
};

struct CAurTimeArray {
    uint16_t* m_pData; // +0x00
    int m_nNum;        // +0x04

    void SetSize(int nNewSize);
};

struct CAurFloatArray {
    float* m_pData; // +0x00
    int m_nNum;     // +0x04

    void SetSize(int nNewSize);
};

struct CAurAnimation;

struct CAurAnimNode {
    uint8_t m_pad00[0x04];
    uint16_t m_nNodeNumber;        // +0x04
    uint16_t m_pad06;
    CAurAnimation* m_pAnimation;   // +0x08
    CAurAnimNode* m_pParent;       // +0x0C
    uint8_t m_pad10[0x1C];
    struct CChildArray {
        CAurAnimNode** m_pData;
        int m_nNum;
        __forceinline void SetSize(int nNewSize) {
            CAurAnimNode** pOld = m_pData;
            int nCopy = (nNewSize < m_nNum) ? nNewSize : m_nNum;
            m_nNum = nNewSize;
            if (nNewSize != 0) {
                m_pData = new CAurAnimNode*[nNewSize];
            } else {
                m_pData = 0;
            }
            for (int i = 0; i < nCopy; ++i) {
                m_pData[i] = pOld[i];
            }
            if (pOld != 0) {
                delete[] pOld;
            }
        }
        __forceinline void Add(CAurAnimNode* pChild) {
            SetSize(m_nNum + 1);
            m_pData[m_nNum - 1] = pChild;
        }
    } m_aChildren;
    uint8_t m_pad34[0x0C];
    CAurKeyArray m_aControllerKeys;   // +0x40
    CAurTimeArray m_aControllerTimes; // +0x4C
    CAurFloatArray m_aControllerData; // +0x54
    uint8_t m_pad5C[0x04];

    CAurAnimNode(const char* szName);

    __forceinline void AddChild(CAurAnimNode* pChild) { m_aChildren.Add(pChild); }
};

struct CAurAnimation {
    uint8_t m_pad00[0x28];
    CAurAnimNode* m_pRootNode; // +0x28
    uint8_t m_pad2C[0x24];
    float m_fLength;           // +0x50
    float m_fTransitionTime;   // +0x54
    uint8_t m_pad58[0x34];

    static void* operator new(size_t nSize);
    CAurAnimation(const char* szName);
};

struct CAurLookAtController {
    uint8_t m_pad00[0x08];
    CAurAnimation* m_pAnimation; // +0x08
    uint8_t m_pad0C[0x10];
    CAurSceneNode* m_pTargetNode; // +0x1C
    uint8_t m_pad20[0x08];
    float m_fDuration;           // +0x28
    uint8_t m_pad2C[0x04];
    float* m_pEndOrientation;    // +0x30
    float* m_pStartOrientation;  // +0x34

    void CreateLookAtAnimation();
};

void CAurLookAtController::CreateLookAtAnimation() {
    m_pAnimation = new CAurAnimation("LookAtAnimation");
    CAurAnimNode* pLookNode = new CAurAnimNode("looking");
    pLookNode->m_nNodeNumber = m_pTargetNode->m_pData->m_nNodeNumber;

    CAurAnimNode* pCurAnimNode = pLookNode;
    CAurSceneNode* pCurSceneNode = m_pTargetNode;
    while (pCurSceneNode->m_pParent != 0) {
        CAurAnimNode* pParentAnim = new CAurAnimNode("lookingParent");
        pParentAnim->m_aChildren.SetSize(pParentAnim->m_aChildren.m_nNum + 1);
        pParentAnim->m_aChildren.m_pData[pParentAnim->m_aChildren.m_nNum - 1] = pCurAnimNode;
        pParentAnim->m_nNodeNumber = pCurSceneNode->m_pParent->m_pData->m_nNodeNumber;
        pCurAnimNode->m_pParent = pParentAnim;
        pCurAnimNode->m_pAnimation = m_pAnimation;
        pCurAnimNode = pParentAnim;
        pCurSceneNode = pCurSceneNode->m_pParent;
    }

    pCurAnimNode->m_pParent = 0;
    pCurAnimNode->m_pAnimation = m_pAnimation;
    m_pAnimation->m_pRootNode = pCurAnimNode;

    pLookNode->m_aControllerKeys.SetSize(1);
    CAurControllerKey* pKey = &pLookNode->m_aControllerKeys.m_pData[0];

    pKey->m_nTimeOffset = (uint16_t)pLookNode->m_aControllerTimes.m_nNum;
    pLookNode->m_aControllerTimes.SetSize(pLookNode->m_aControllerTimes.m_nNum + 2);
    pLookNode->m_aControllerTimes.m_pData[pKey->m_nTimeOffset] = 0;
    pLookNode->m_aControllerTimes.m_pData[pKey->m_nTimeOffset + 1] = 0x40;

    pKey->m_nDataOffset = (uint16_t)pLookNode->m_aControllerData.m_nNum;
    pLookNode->m_aControllerData.SetSize(pLookNode->m_aControllerData.m_nNum + 8);
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset] = 0.0f;
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 1] = 0.0f;
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 2] = 0.0f;
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 3] = 1.0f;
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 4] = 0.0f;
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 5] = 0.0f;
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 6] = 0.0f;
    pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 7] = 1.0f;

    pKey->m_nNumColumns = 3;
    pKey->m_nNumRows = 2;
    pKey->m_nType = 0x14;
    pKey->m_nUnknown04 = 0xFFFF;

    m_pStartOrientation = &pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset];
    m_pEndOrientation = &pLookNode->m_aControllerData.m_pData[pKey->m_nDataOffset + 4];

    m_pAnimation->m_fLength = m_fDuration;
    m_pAnimation->m_fTransitionTime = m_fDuration;
}
