// Function: je_crt_0065e630
// Address:  0x0065e630 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:30:49.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e630
/*
 * Notes:
 * CRes2DA::OnResourceServiced validates and parses the 8-byte file header of a newly loaded BioWare 2DA table resource, distinguishing binary (V2.b) from ASCII (V2.0) tables.
 * 
 * Key fields on CRes2DA: m_pData (+0x10), m_nDataSize (+0x18), m_bLoaded (+0x28), m_nPayloadSize (+0x2C), m_pPayload (+0x30), m_pHeader (+0x34), and m_bBinaryFormat (+0x38).
 * 
 * Algorithm: returns 0 if m_pData is null, or 1 immediately if m_bLoaded is already set. Computes m_nPayloadSize = m_nDataSize - 8 and stores m_pHeader = m_pData. Verifies magic signature m_pData[0] == 0x20414432 ('2DA '); on mismatch, calls virtual OnResourceFreed() (vtable +0x10) and returns 0. Inspects version word m_pData[1]: if 0x622E3256 ('V2.b'), sets m_bBinaryFormat = 1; else if not 0x302E3256 ('V2.0'), calls OnResourceFreed() and returns 0. Finally sets m_pPayload = m_pData + 2 (byte offset +8), sets m_bLoaded = 1, and returns 1.
 * 
 * Under MSVC 7.1 /O2, holding m_pData in edx and version in esi while reusing eax = 1 across m_bBinaryFormat, m_bLoaded, and the return value matches all 35 instructions with zero stack delta.
 */

class CRes2DA {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void OnResourceFreed();

    int m_nPad4[3];
    unsigned int* m_pData;
    int m_nPad14;
    int m_nDataSize;
    int m_nPad1C[3];
    int m_bLoaded;
    int m_nPayloadSize;
    unsigned int* m_pPayload;
    unsigned int* m_pHeader;
    int m_bBinaryFormat;

    int OnResourceServiced();
};

int CRes2DA::OnResourceServiced() {
    if (m_pData == 0) {
        return 0;
    }
    if (m_bLoaded != 0) {
        return 1;
    }
    m_nPayloadSize = m_nDataSize - 8;
    m_pHeader = m_pData;
    if (m_pData[0] != 0x20414432) {
        OnResourceFreed();
        return 0;
    }
    unsigned int nVersion = m_pData[1];
    if (nVersion == 0x622e3256) {
        m_bBinaryFormat = 1;
    } else if (nVersion != 0x302e3256) {
        OnResourceFreed();
        return 0;
    }
    m_pPayload = m_pData + 2;
    m_bLoaded = 1;
    return 1;
}
