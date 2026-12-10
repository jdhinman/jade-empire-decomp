// Function: je_render_0061e200
// Address:  0x0061e200 (383 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:53:38.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061e200
/*
 * Notes:
 * CAurTrimeshNode::ValidateGeometry validates texture-coordinate and vertex-color stream counts on an Aurora trimesh node before rendering or compilation. Parameters: implicit this pointer in ecx (CAurTrimeshNode*). Protected by a /GS stack security cookie for its 256-byte local diagnostic buffer szErrorBuf, the method first verifies that m_pGeometry (+0xa8) and m_pGeometry->m_nTexCoord0Count (+0x58) are non-zero; otherwise it resolves the node name via m_pModelOwner->GetOwnNameTable() or GetSuperModelRef()->m_pNameTable using m_nNodeIndex (+0x6), formats the missing-faces message with sprintf, and returns false. Next it checks optional secondary UV channel counts (+0x64, +0x70, +0x7c) against +0x58, formatting an error naming "texture1", "texture2", or "texture3" on mismatch and returning false. Finally, for non-skinned meshes (!HasSkinDeformer()), if m_nColorCount (+0x40) is non-zero and differs from m_nVertexCount (+0x4), it formats an error and returns false. Returns true if all checks pass.
 */

extern "C" int sprintf(char* pBuf, const char* pFmt, ...);

struct CNameArray {
    const char** m_pElement;

    const char* operator[](int nIndex) {
        return m_pElement[nIndex];
    }
};

struct CAurModelNameTable {
    unsigned int m_pad00[48];
    CNameArray m_aNodeNames;
};

struct CAurSuperModelRef {
    unsigned int m_pad00[34];
    CAurModelNameTable* m_pNameTable;
};

struct CAurModelOwner {
    unsigned int m_pad00[2];
    char m_szModelName[64];

    CAurModelNameTable* GetOwnNameTable();
    CAurSuperModelRef* GetSuperModelRef();
};

struct CAurTrimeshGeometry {
    unsigned int m_pad00;
    int m_nVertexCount;
    unsigned int m_pad08[14];
    int m_nColorCount;
    unsigned int m_pad44[5];
    int m_nTexCoord0Count;
    unsigned int m_pad5C[2];
    int m_nTexCoord1Count;
    unsigned int m_pad68[2];
    int m_nTexCoord2Count;
    unsigned int m_pad74[2];
    int m_nTexCoord3Count;
};

struct CAurTrimeshNode {
    unsigned int m_pad00;
    unsigned short m_pad04;
    short m_nNodeIndex;
    CAurModelOwner* m_pModelOwner;
    unsigned int m_pad0C[39];
    CAurTrimeshGeometry* m_pGeometry;

    const char* GetNodeName();
    bool HasSkinDeformer();
    bool ValidateGeometry();
};

bool CAurTrimeshNode::ValidateGeometry() {
    char szErrorBuf[256];
    if (m_pGeometry != 0 && m_pGeometry->m_nTexCoord0Count != 0) {
        const char* pMismatchTex = 0;
        int nBaseCount = m_pGeometry->m_nTexCoord0Count;
        if (m_pGeometry->m_nTexCoord1Count != 0 && m_pGeometry->m_nTexCoord1Count != nBaseCount) {
            pMismatchTex = "texture1";
        } else if (m_pGeometry->m_nTexCoord2Count != 0 && m_pGeometry->m_nTexCoord2Count != nBaseCount) {
            pMismatchTex = "texture2";
        } else if (m_pGeometry->m_nTexCoord3Count != 0 && m_pGeometry->m_nTexCoord3Count != nBaseCount) {
            pMismatchTex = "texture3";
        }
        if (pMismatchTex != 0) {
            sprintf(szErrorBuf, "Trimesh %s on model %s does not have the same number of tverts for %s.", GetNodeName(), m_pModelOwner->m_szModelName, pMismatchTex);
            return false;
        }
        if (!HasSkinDeformer() && m_pGeometry->m_nColorCount != 0 && m_pGeometry->m_nColorCount != m_pGeometry->m_nVertexCount) {
            sprintf(szErrorBuf, "Trimesh %s on model %s does not have the same number of colors as verts.", GetNodeName(), m_pModelOwner->m_szModelName);
            return false;
        }
        return true;
    } else {
        const char* pName;
        if (m_pModelOwner->GetOwnNameTable() != 0) {
            pName = m_pModelOwner->GetOwnNameTable()->m_aNodeNames[m_nNodeIndex];
        } else {
            pName = m_pModelOwner->GetSuperModelRef()->m_pNameTable->m_aNodeNames[m_nNodeIndex];
        }
        sprintf(szErrorBuf, "Trimesh %s on model %s has no faces.", pName, m_pModelOwner->m_szModelName);
        return false;
    }
}
