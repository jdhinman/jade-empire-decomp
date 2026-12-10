// Function: je_crt_00643970
// Address:  0x00643970 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:00:27.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643970
/*
 * Notes:
 * CRbTreeAllocator::AllocateNode (Engine_Runtime_CRT.cpp, 0x00643970, 98 bytes) allocates and initializes a 32-byte STL red-black tree node storing a 16-byte packed payload record.
 * 
 * Parameters (thiscall, ret 0x14):
 * - pLeft (SMapTreeNode*), pParent (SMapTreeNode*), pRight (SMapTreeNode*): Tree linkage pointers stored at +0x00, +0x04, +0x08.
 * - rValue (const STreePayload&): Source 16-byte payload copied member-by-member into node +0x0C..+0x1B.
 * - nColor (uint8_t): Red-black node color stored at +0x1C; m_bIsNil (+0x1D) is initialized to 0.
 * 
 * Key struct layout (SMapTreeNode, 0x20 bytes):
 * - +0x00 m_pLeft, +0x04 m_pParent, +0x08 m_pRight.
 * - +0x0C m_cValue (m_nTag +0x00, m_nColorR..A +0x04..+0x07, m_nParamA +0x08, m_nParamB +0x0C).
 * - +0x1C m_nColor, +0x1D m_bIsNil.
 * 
 * Algorithm and side effects:
 * Calls operator new(0x20) (0x6b45b7). If allocation succeeds, initializes the three tree links, copies the payload bytes in the exact field order +0x00, +0x07, +0x06, +0x05, +0x04 followed by the two 32-bit fields +0x08 and +0x0C, writes m_nColor, and zeroes m_bIsNil. Returns the allocated node pointer or null on OOM.
 * 
 * Compiler codegen notes:
 * Byte-wise assignment of the uint8_t fields in reverse RGBA order causes MSVC 7.1 /O2 to emit movzx edx, BYTE PTR [ecx+N]; mov BYTE PTR [eax+M], dl with zero stack frame and no callee-saved pushes.
 */

struct STreePayload {
    uint8_t m_nTag;       // +0x00
    uint8_t m_pad01[3];
    uint8_t m_nColorR;    // +0x04
    uint8_t m_nColorG;    // +0x05
    uint8_t m_nColorB;    // +0x06
    uint8_t m_nColorA;    // +0x07
    uint32_t m_nParamA;   // +0x08
    uint32_t m_nParamB;   // +0x0C
};

struct SMapTreeNode {
    SMapTreeNode* m_pLeft;   // +0x00
    SMapTreeNode* m_pParent; // +0x04
    SMapTreeNode* m_pRight;  // +0x08
    STreePayload m_cValue;   // +0x0C .. +0x1C
    uint8_t m_nColor;        // +0x1C
    uint8_t m_bIsNil;        // +0x1D
    uint16_t m_pad1E;
};

class CRbTreeAllocator {
public:
    SMapTreeNode* AllocateNode(SMapTreeNode* pLeft, SMapTreeNode* pParent, SMapTreeNode* pRight, const STreePayload& rValue, uint8_t nColor);
};

SMapTreeNode* CRbTreeAllocator::AllocateNode(SMapTreeNode* pLeft, SMapTreeNode* pParent, SMapTreeNode* pRight, const STreePayload& rValue, uint8_t nColor)
{
    SMapTreeNode* pNode = (SMapTreeNode*)operator new(sizeof(SMapTreeNode));
    if (pNode != 0) {
        pNode->m_pLeft = pLeft;
        pNode->m_pParent = pParent;
        pNode->m_pRight = pRight;
        pNode->m_cValue.m_nTag = rValue.m_nTag;
        pNode->m_cValue.m_nColorA = rValue.m_nColorA;
        pNode->m_cValue.m_nColorB = rValue.m_nColorB;
        pNode->m_cValue.m_nColorG = rValue.m_nColorG;
        pNode->m_cValue.m_nColorR = rValue.m_nColorR;
        pNode->m_cValue.m_nParamA = rValue.m_nParamA;
        pNode->m_cValue.m_nParamB = rValue.m_nParamB;
        pNode->m_nColor = nColor;
        pNode->m_bIsNil = 0;
    }
    return pNode;
}
