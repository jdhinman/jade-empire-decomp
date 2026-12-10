// Function: je_render_0061e400
// Address:  0x0061e400 (417 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:31:09.286Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061e400
/*
 * Notes:
 * Validates an Aurora weapon-blur mesh node (`CAurWeaponBlurNode::ValidateWeaponBlur`, `0x0061e400`) after running base mesh validation, ensuring the node has at least 4 vertices, matching vertex and color counts, and red-channel indices `0..3` mapping ASCII vertices to render vertices.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CAurWeaponBlurNode*`): Weapon-blur node holding `short m_nNodeIndex` (`+0x06`), `CAurModel* m_pModel` (`+0x08`, model name string at `+0x08`), and `CBlurMeshData* m_pMeshData` (`+0xA8`).
 * - `CBlurMeshData`: Mesh payload with `int m_nNumVerts` (`+0x04`), `CBlurColor* m_pColors` (`+0x3C`, 12-byte RGB float array), and `int m_nNumColors` (`+0x40`).
 * - Local `char szMessage[256]` triggers `/GS` stack cookie protection (`sub esp, 0x10C`).
 * 
 * Algorithm & Codegen Notes:
 * 1. Calls `ValidateBase()`; returns `false` on failure.
 * 2. Checks `m_nNumVerts < 4` and `m_nNumVerts != m_nNumColors`, formatting diagnostic messages into `szMessage` via `sprintf` and returning `false`.
 * 3. Loops `i = 0..3`, scanning `m_pColors[j].r` (`(int)(r * 255.0f + 0.5f) == i`). If any index `0..3` is missing, resolves the node name via `GetSuperModelData()` or `GetHeader()->m_pNameContainer` name table (`+0xC0`), formats the error message into `szMessage`, and returns `false`. Otherwise returns `true`.
 */

#include "je_common.h"
#include <stdio.h>

struct CBlurColor {
    float r, g, b;
};

struct CBlurMeshData {
    unsigned char m_pad00[0x4];
    int m_nNumVerts;
    unsigned char m_pad08[0x34];
    CBlurColor* m_pColors;
    int m_nNumColors;
};

struct CNameArray {
    const char** m_ppElements;
    int m_nCount;
    int m_nAlloc;
    inline const char* GetAt(int nIndex) {
        return m_ppElements[nIndex];
    }
};

struct CModelNameContainer {
    unsigned char m_pad00[0xc0];
    CNameArray m_aNodeNames;
};

struct CModelHeader {
    unsigned char m_pad00[0x88];
    CModelNameContainer* m_pNameContainer;
};

class CAurModel {
public:
    unsigned char m_pad00[0x8];
    char m_szName[64];

    CModelNameContainer* GetSuperModelData();
    CModelHeader* GetHeader();
};

class CAurWeaponBlurNode {
public:
    unsigned char m_pad00[0x6];
    short m_nNodeIndex;
    CAurModel* m_pModel;
    unsigned char m_pad0c[0x9c];
    CBlurMeshData* m_pMeshData;

    bool ValidateBase();
    const char* GetNodeName();
    inline const char* LookupNodeNameInline() {
        if (m_pModel->GetSuperModelData() != 0) {
            return m_pModel->GetSuperModelData()->m_aNodeNames.GetAt(m_nNodeIndex);
        }
        return m_pModel->GetHeader()->m_pNameContainer->m_aNodeNames.GetAt(m_nNodeIndex);
    }
    bool ValidateWeaponBlur();
};

bool CAurWeaponBlurNode::ValidateWeaponBlur() {
    char szMessage[256];
    if (!ValidateBase()) {
        return false;
    }

    CBlurMeshData* pMesh = m_pMeshData;
    if (pMesh->m_nNumVerts < 4) {
        sprintf(szMessage, "Weaponblur %s on model %s does not have enough verts (need %d)",
            GetNodeName(), m_pModel->m_szName, 4);
        return false;
    }

    if (m_pMeshData->m_nNumVerts != m_pMeshData->m_nNumColors) {
        sprintf(szMessage, "Weaponblur %s on model %s has number of colors != number of verts.",
            GetNodeName(), m_pModel->m_szName);
        return false;
    }

    int nNumColors = pMesh->m_nNumColors;
    for (int i = 0; i < 4; ++i) {
        int j;
        for (j = 0; j < nNumColors; ++j) {
            if ((int)(pMesh->m_pColors[j].r * 255.0f + 0.5f) == i) {
                break;
            }
        }
        if (j == nNumColors) {
            const char* szNodeName = LookupNodeNameInline();
            sprintf(szMessage,
                "Weaponblur %s on model %s does not have an ascii vertex for render vertex %d (%d should be in the red channel of one of the vertex colors, as a float).",
                szNodeName, m_pModel->m_szName, i, i);
            return false;
        }
    }
    return true;
}
