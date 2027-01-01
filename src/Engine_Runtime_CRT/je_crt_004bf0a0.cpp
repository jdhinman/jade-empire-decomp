// Function: je_crt_004bf0a0
// Address:  0x004bf0a0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:03.067Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bf0a0
/*
 * Notes:
 * CCreature::ApplyIlluminationToNodes walks a model-node hierarchy and, for every node whose virtual IsTransformTarget check at vtable +0x54 returns non-zero, saves the node's current Vector3 at +0x5c into pArray[*pIndex], increments the running index, then writes *pColor into the node. Children live at +0x2c (pointer array) and +0x30 (count). Callers in CCreature::IlluminationSet allocate one Vector3 per transform-target node, seed *pIndex to 0, and later restore from that backup. A null pNode is a no-op. Modders changing illumination must keep the 12-byte Vector3 layout and the +0x5c field offset; the backup array length must be at least the number of nodes that pass IsTransformTarget. The recursive thiscall keeps the CCreature this pointer in the spilled ECX slot and reuses pColor, pArray, and pIndex across child visits.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;
};

struct SModelNode {
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13(); virtual void Pad14(); virtual void Pad15();
    virtual void Pad16(); virtual void Pad17(); virtual void Pad18(); virtual void Pad19();
    virtual void Pad20();
    virtual int IsTransformTarget();

    unsigned char m_pad04[0x28];
    SModelNode** m_ppChildren;
    int m_nNumChildren;
    unsigned char m_pad34[0x28];
    CVector3 m_vPosition;
};

class CCreature {
public:
    void ApplyIlluminationToNodes(SModelNode* pNode, CVector3* pColor, CVector3* pArray, unsigned int* pIndex);
};

void CCreature::ApplyIlluminationToNodes(SModelNode* pNode, CVector3* pColor, CVector3* pArray, unsigned int* pIndex) {
    if (pNode == 0) {
        return;
    }

    if (pNode->IsTransformTarget() != 0) {
        pArray[*pIndex] = pNode->m_vPosition;
        (*pIndex)++;
        pNode->m_vPosition = *pColor;
    }

    for (int i = 0; i < pNode->m_nNumChildren; ++i) {
        ApplyIlluminationToNodes(pNode->m_ppChildren[i], pColor, pArray, pIndex);
    }
}
