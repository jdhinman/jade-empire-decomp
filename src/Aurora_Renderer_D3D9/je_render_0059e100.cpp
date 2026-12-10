// Function: je_render_0059e100
// Address:  0x0059e100 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:57:45.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059e100
/*
 * Notes:
 * CAurNodeInstance::CopyTransformFromSource copies core transform, pivot, alpha, scale, and flag properties from an Aurora scene node's shared template source (m_pSource at +0x4) into the live node instance. Parameters: implicit this pointer in ecx (CAurNodeInstance*). In order, it copies scalar m_fScale (+0x10c -> +0x6c), 12-byte vector m_vScalePivot (+0x100 -> +0x5c), scalar m_nFlags (+0x110 -> +0x74), 12-byte vector m_vPosition (+0x10 -> +0x8), 16-byte quaternion m_qOrientation (+0x1c -> +0x14), and scalar m_fAlpha (+0x34 -> +0x24). There are no branches or external calls; MSVC 7.1 /O2 lowers the three aggregate struct copies into inline dword load/store sequences using esi/edi destination/source pointers, preserving the exact field copy order used when instantiating or resetting Aurora model nodes.
 */

struct SVector3 {
    float x;
    float y;
    float z;
};

struct SQuaternion {
    float x;
    float y;
    float z;
    float w;
};

struct CAurNodeSource {
    unsigned int m_pad00[4];
    SVector3 m_vPosition;
    SQuaternion m_qOrientation;
    unsigned int m_pad2C[2];
    float m_fAlpha;
    unsigned int m_pad38[50];
    SVector3 m_vScalePivot;
    float m_fScale;
    int m_nFlags;
};

struct CAurNodeInstance {
    unsigned int m_pad00;
    CAurNodeSource* m_pSource;
    SVector3 m_vPosition;
    SQuaternion m_qOrientation;
    float m_fAlpha;
    unsigned int m_pad28[13];
    SVector3 m_vScalePivot;
    unsigned int m_pad68;
    float m_fScale;
    unsigned int m_pad70;
    int m_nFlags;

    void CopyTransformFromSource();
};

void CAurNodeInstance::CopyTransformFromSource() {
    CAurNodeSource* pSrc = m_pSource;
    m_fScale = pSrc->m_fScale;
    m_vScalePivot = pSrc->m_vScalePivot;
    m_nFlags = pSrc->m_nFlags;
    m_vPosition = pSrc->m_vPosition;
    m_qOrientation = pSrc->m_qOrientation;
    m_fAlpha = pSrc->m_fAlpha;
}
