// Function: je_game_004d94b0
// Address:  0x004d94b0 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:10:00.804Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d94b0
/*
 * Notes:
 * CNWSObject::SetActionParameter (BioWare_GameLogic.cpp, VA 0x004d94b0, 227 bytes, __thiscall, ret 0x10) populates a typed parameter slot on a queued CNWSObjectActionNode (used by AI/action queue builders at 0x004da480 and 0x004da670).
 * 
 * Parameters & Key Offsets:
 * - this (ecx): Unused inside this method.
 * - pNode (arg0, edi): CNWSObjectActionNode* with m_nParamType[12] at +0x04..+0x33, m_pParam[12] at +0x34..+0x63, and uint16_t m_nNumParams at +0x66.
 * - nIndex (arg1, esi): Zero-based parameter slot index (0..11).
 * - nType (arg2, eax): Action parameter type tag (1 = int, 2 = float, 3 = object ID, 4 = CExoString, 5 = raw pointer/engine struct).
 * - pValue (arg3): Pointer to the parameter value (or the raw pointer itself for type 5).
 * 
 * Algorithm & Side Effects:
 * 1. Unconditionally writes pNode->m_nNumParams = (uint16_t)(nIndex + 1) at +0x66.
 * 2. Bounds-checks nIndex < 12 (unsigned cmp esi, 0xc; jae). If out of bounds, returns immediately.
 * 3. Stores pNode->m_nParamType[nIndex] = nType at +0x04 + nIndex*4.
 * 4. Dispatches on nType:
 *    - Types 1, 2, and 3 dereference *(uint32_t*)pValue and store the 32-bit value at +0x34 + nIndex*4.
 *    - Type 4 heap-allocates a 12-byte CExoString (ctor 0x00653480) under an SEH frame, stores the pointer at +0x34 + nIndex*4, and copies *(CExoString*)pValue via operator= (0x00653700).
 *    - Type 5 stores pValue directly as a 32-bit value at +0x34 + nIndex*4.
 * 
 * Compiler Codegen Notes:
 * Using an if/else-if chain in order (1, 2, 4, 3, 5) with explicit early return statements in the type 2, 4, and 3 branches causes MSVC 7.1 to place the shared 32-bit dereference body at the type 3 branch (jumped to from type 2 via je) while tail-merging type 1's store into type 5's mov [edi+esi*4+0x34], edx, matching all 68 instructions exactly.
 */

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CNWSObjectActionNode {
    uint32_t m_nActionId;
    int32_t m_nParamType[12];
    uint32_t m_pParam[12];
    uint16_t m_pad64;
    uint16_t m_nNumParams;
};

class CNWSObject {
public:
    void SetActionParameter(CNWSObjectActionNode* pNode, uint32_t nIndex, int32_t nType, void* pValue);
};

void CNWSObject::SetActionParameter(CNWSObjectActionNode* pNode, uint32_t nIndex, int32_t nType, void* pValue) {
    pNode->m_nNumParams = (uint16_t)(nIndex + 1);
    if (nIndex < 12) {
        pNode->m_nParamType[nIndex] = nType;
        if (nType == 1) {
            pNode->m_pParam[nIndex] = *(uint32_t*)pValue;
        } else if (nType == 2) {
            pNode->m_pParam[nIndex] = *(uint32_t*)pValue;
            return;
        } else if (nType == 4) {
            CExoString* pStr = new CExoString();
            pNode->m_pParam[nIndex] = (uint32_t)pStr;
            *pStr = *(CExoString*)pValue;
            return;
        } else if (nType == 3) {
            pNode->m_pParam[nIndex] = *(uint32_t*)pValue;
            return;
        } else if (nType == 5) {
            pNode->m_pParam[nIndex] = (uint32_t)pValue;
        }
    }
}
