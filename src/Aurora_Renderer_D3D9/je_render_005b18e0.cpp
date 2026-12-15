// Function: je_render_005b18e0
// Address:  0x005b18e0 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:37:39.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b18e0
/*
 * Notes:
 * CAuroraModelInstance::SetAnimOverride replaces the animation override / attached pose model on an Aurora model instance and rebinds every node instance in the model hierarchy to its matching override node.
 * 
 * Parameters & Layout:
 * - `__thiscall` method taking `(const char* szOverrideName)` (`ret 0x4`).
 * - `CAuroraModelInstance` stores `CAuroraNodeInstance* m_pRootNode` at offset +0x6C and `CAuroraAnimOverride* m_pAnimOverride` at offset +0x280.
 * - `CAuroraNodeInstance` stores `CAuroraNodeDef* m_pNodeDef` at offset +0x04 and `CAuroraNodeInstance* m_pOverrideNode` at offset +0x40.
 * - `CAuroraNodeDef` stores `short m_nNodeId` at offset +0x04 and provides `GetName()`.
 * - Global `CAuroraAnimOverrideManager* g_pAnimOverrideManager` manages override lifetime (`ReleaseOverride`, `AcquireOverride`).
 * 
 * Algorithm & Edge Cases:
 * - Flattens the model's node hierarchy into a local `CExoArrayList<CAuroraNodeInstance*> aNodes` via `CollectNodeInstances(m_pRootNode, &aNodes)` (with EH-protected destructor).
 * - Releases any existing `m_pAnimOverride` via `g_pAnimOverrideManager->ReleaseOverride`.
 * - If `szOverrideName` is non-null, not case-insensitively equal to `"NULL"`, and non-empty (`strlen(szOverrideName) != 0`), acquires the new override via `AcquireOverride(this, szOverrideName)`. If acquired, iterates all nodes, looks up each node by `m_pNodeDef->m_nNodeId`, assigns `m_pOverrideNode`, and clears `m_pOverrideNode` back to NULL if the override node's name does not match `_stricmp`.
 * - Otherwise, clears `m_pAnimOverride = NULL` and clears `m_pOverrideNode = NULL` on every node in `aNodes`.
 * 
 * Compiler Codegen Notes:
 * - `<string.h>` intrinsic `strlen` under `/Oi` reproduces the exact inline byte-scan loop (`lea edx,[eax+1]; ...; sub eax,edx`).
 * - `CExoArrayList` constructor initializing `m_nNum`, `m_nAllocated`, `m_pElements` in that order matches the exact prologue store order.
 */

#include <string.h>

extern "C" int _stricmp(const char* s1, const char* s2);

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nAllocated;

    CExoArrayList() {
        m_nNum = 0;
        m_nAllocated = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }
};

class CAuroraNodeDef {
public:
    unsigned char m_pad00[0x4];
    short m_nNodeId;

    const char* GetName();
};

class CAuroraNodeInstance {
public:
    unsigned char m_pad00[0x4];
    CAuroraNodeDef* m_pNodeDef;
    unsigned char m_pad08[0x40 - 0x8];
    CAuroraNodeInstance* m_pOverrideNode;
};

class CAuroraModelInstance;

class CAuroraAnimOverride {
public:
    CAuroraNodeInstance* FindNodeById(int nNodeId);
};

class CAuroraAnimOverrideManager {
public:
    void ReleaseOverride(CAuroraAnimOverride* pOverride);
    CAuroraAnimOverride* AcquireOverride(CAuroraModelInstance* pModel, const char* szName);
};

extern CAuroraAnimOverrideManager* g_pAnimOverrideManager;

extern void CollectNodeInstances(CAuroraNodeInstance* pRootNode, CExoArrayList<CAuroraNodeInstance*>* pOutNodes);

class CAuroraModelInstance {
public:
    unsigned char m_pad00[0x6c];
    CAuroraNodeInstance* m_pRootNode;
    unsigned char m_pad70[0x280 - 0x70];
    CAuroraAnimOverride* m_pAnimOverride;

    void SetAnimOverride(const char* szOverrideName);
};

void CAuroraModelInstance::SetAnimOverride(const char* szOverrideName) {
    CExoArrayList<CAuroraNodeInstance*> aNodes;
    CollectNodeInstances(m_pRootNode, &aNodes);

    if (m_pAnimOverride) {
        g_pAnimOverrideManager->ReleaseOverride(m_pAnimOverride);
    }

    if (szOverrideName && _stricmp(szOverrideName, "NULL") != 0 && strlen(szOverrideName) != 0) {
        m_pAnimOverride = g_pAnimOverrideManager->AcquireOverride(this, szOverrideName);
        if (m_pAnimOverride) {
            for (int i = 0; i < aNodes.m_nNum; ++i) {
                CAuroraNodeInstance* pNode = aNodes.m_pElements[i];
                pNode->m_pOverrideNode = m_pAnimOverride->FindNodeById(pNode->m_pNodeDef->m_nNodeId);
                if (pNode->m_pOverrideNode) {
                    if (_stricmp(pNode->m_pNodeDef->GetName(), pNode->m_pOverrideNode->m_pNodeDef->GetName()) != 0) {
                        pNode->m_pOverrideNode = 0;
                    }
                }
            }
        }
    } else {
        m_pAnimOverride = 0;
        for (int i = 0; i < aNodes.m_nNum; ++i) {
            aNodes.m_pElements[i]->m_pOverrideNode = 0;
        }
    }
}
