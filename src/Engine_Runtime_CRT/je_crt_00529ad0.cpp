// Function: je_crt_00529ad0
// Address:  0x00529ad0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:47:25.029Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00529ad0
/*
 * Notes:
 * Subsystem: Engine Runtime / Resource-Backed Object Descriptor Copy Assignment (Engine_Runtime_CRT.cpp).
 * Role: CRuntimeDescriptor::operator=(const CRuntimeDescriptor& rhs) performs deep memberwise copy assignment from another descriptor, copying its base class state, resource reference, position vector, packed flag bitfields, and triggering a handle refresh.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): destination CRuntimeDescriptor*; returned as CRuntimeDescriptor& in EAX.
 * - +0x00..+0x0b: CBaseDescriptor base subobject (assigned via 0x653700).
 * - +0x0c: int m_nTypeId.
 * - +0x10..+0x1f: CExoResRef m_resRef (16-byte Aurora resource reference; assigned via 0x655020 returning CExoResRef by value into a 16-byte stack temporary).
 * - +0x20..+0x2b: CVector3 m_vPosition (three 32-bit floats).
 * - +0x2c: int m_nParam.
 * - +0x30: packed bitfield word; bits 0..5 (mask 0x3f) hold m_nFlagsLow, bit 6 (mask 0x40) holds m_bFlagBit6 (higher bits are preserved untouched).
 * - +0x34: int m_nHandle (passed to RefreshHandle at 0x529420).
 * 
 * Algorithm & Side Effects:
 * 1. Assigns base subobject, m_nTypeId, m_resRef, and m_vPosition from rhs.
 * 2. Copies bitfield m_nFlagsLow (bits 0..5), scalar m_nParam (+0x2c), and bitfield m_bFlagBit6 (bit 6) via read-modify-write XOR/AND masks on +0x30 without disturbing bits 7..31.
 * 3. Calls RefreshHandle(m_nHandle) to resynchronize runtime state with the updated fields, then returns *this.
 * 
 * Edge Cases & Modding Notes:
 * - Preserves m_nHandle (+0x34) and upper flag bits (7..31 of +0x30) on the destination object instead of overwriting them from rhs.
 * - Compiler codegen: declaring CExoResRef::operator= returning CExoResRef by value emits the 16-byte stack frame and hidden sret argument matching all 42 instructions with zero stack delta.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CExoResRef {
    char m_szName[16];

    CExoResRef operator=(const CExoResRef& rhs);
};

class CBaseDescriptor {
public:
    unsigned char m_baseData[0x0c];

    CBaseDescriptor& operator=(const CBaseDescriptor& rhs);
};

class CRuntimeDescriptor : public CBaseDescriptor {
public:
    int m_nTypeId;
    CExoResRef m_resRef;
    CVector3 m_vPosition;
    int m_nParam;
    unsigned int m_nFlagsLow : 6;
    unsigned int m_bFlagBit6 : 1;
    unsigned int m_nFlagsRest : 25;
    int m_nHandle;

    void RefreshHandle(int nHandle);
    CRuntimeDescriptor& operator=(const CRuntimeDescriptor& rhs);
};

CRuntimeDescriptor& CRuntimeDescriptor::operator=(const CRuntimeDescriptor& rhs) {
    CBaseDescriptor::operator=(rhs);
    m_nTypeId = rhs.m_nTypeId;
    m_resRef = rhs.m_resRef;
    m_vPosition = rhs.m_vPosition;
    m_nFlagsLow = rhs.m_nFlagsLow;
    m_nParam = rhs.m_nParam;
    m_bFlagBit6 = rhs.m_bFlagBit6;
    RefreshHandle(m_nHandle);
    return *this;
}
