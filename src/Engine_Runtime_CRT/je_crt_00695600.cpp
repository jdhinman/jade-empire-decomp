// Function: je_crt_00695600
// Address:  0x00695600 (537 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:12:54.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00695600
/*
 * Notes:
 * CVirtualMachine::LoadScript (0x00695600) loads a compiled Aurora NWScript (.ncs) resource into the active VM recursion slot, validates the 13-byte "NCS V1.0B" header, and initializes the slot's bytecode buffer.
 * 
 * Parameters & Layout:
 * - this (CVirtualMachine*, ecx): m_nRecursionLevel (+0x00C, max depth 8), m_aSlots[8] (+0x010, stride 0x28, CExoString m_sName at +0x18), m_file (+0x3C4, CVirtualMachineFile holding CResNCS* m_pRes at +0x08).
 * - pScriptName (const CExoString*): Name of the NCS resource to load (copied into a local CExoString when non-null).
 * 
 * Algorithm & Error Codes:
 * 1. Increments m_nRecursionLevel; if >= 8, decrements it back and returns -94 (recursion limit exceeded).
 * 2. Sets the ResRef on m_file and calls Demand() (vtable +0x04). On failure, decrements m_nRecursionLevel and returns -95 (resource not found/load failed).
 * 3. Copies sScriptName into m_aSlots[m_nRecursionLevel].m_sName and validates header bytes 0..4 and 6 against "NCS V?.?". On mismatch, releases m_pRes (vtable +0x18), resets m_file ResRef to "", and returns -96 (invalid script header).
 * 4. Parses decimal version digits at pData[5] and pData[7] into nVersion (0..99).
 * 5. Nested switch(nVersion) -> case 10 -> switch(pData[8]) -> case 'B': subtracts 13 from nSize, calls InitScriptBuffer(&m_aSlots[m_nRecursionLevel], pData + 13, nSize), unloads m_file, and returns 0.
 * 6. Any other version or bytecode tag decrements m_nRecursionLevel, unloads m_file, and returns -96.
 * 
 * Codegen Details:
 * Uses a 0x1C-byte SEH stack frame sharing the 16-byte CResRef temporary across SetResRef calls. Nested switch(nVersion) / switch(pData[8]) matches MSVC 7.1's exact je-to-success / fall-through-to-failure basic block layout across all 164 instructions.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CResRef {
public:
    uint32_t m_data[4];

    CResRef(const CExoString& sName);
    CResRef(const char* szName);
};

class CResNCS {
public:
    virtual void V0();
    virtual int32_t Demand();          // +0x04
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Release();            // +0x18

    void* GetData();
    int32_t GetSize();
};

class CVirtualMachineFile {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    CResNCS* m_pRes; // +0x08

    void SetResRef(const CResRef& resRef, int32_t bFlag);
    void Unload();
    int32_t Demand() { return m_pRes->Demand(); }
    void* GetData() { return m_pRes->GetData(); }
    int32_t GetSize() { return m_pRes->GetSize(); }
    void Release() { m_pRes->Release(); }
};

struct CVMScriptSlot {
    uint8_t m_state[0x18];    // 0x00..0x17
    CExoString m_sName;       // 0x18..0x23
    uint32_t m_pad24;         // 0x24..0x27 (total 0x28)
};

class CVirtualMachine {
public:
    uint8_t m_pad00[0x0c];
    int32_t m_nRecursionLevel;       // 0x00c
    CVMScriptSlot m_aSlots[8];       // 0x010..0x14f
    uint8_t m_pad150[0x274];
    CVirtualMachineFile m_file;      // 0x3c4

    void InitScriptBuffer(CVMScriptSlot* pSlot, char* pCode, int32_t nCodeSize);
    int32_t LoadScript(const CExoString* pScriptName);
};

int32_t CVirtualMachine::LoadScript(const CExoString* pScriptName) {
    CExoString sScriptName;
    m_nRecursionLevel++;
    if (m_nRecursionLevel >= 8) {
        m_nRecursionLevel--;
        return -94;
    }

    if (pScriptName != 0) {
        sScriptName = *pScriptName;
    }

    CVirtualMachineFile* pFile = &m_file;
    pFile->SetResRef(sScriptName, 0);
    if (!pFile->Demand()) {
        m_nRecursionLevel--;
        return -95;
    }

    char* pData = (char*)pFile->GetData();
    int32_t nSize = pFile->GetSize();
    m_aSlots[m_nRecursionLevel].m_sName = sScriptName;

    if (pData[0] != 'N' || pData[1] != 'C' || pData[2] != 'S' || pData[3] != ' ' || pData[4] != 'V' || pData[6] != '.') {
        pFile->Release();
        pFile->SetResRef("", 0);
        return -96;
    }

    int32_t nVersion = 0;
    if (pData[5] >= '1' && pData[5] <= '9') {
        nVersion = (pData[5] - '0') * 10;
    }
    if (pData[7] >= '1' && pData[7] <= '9') {
        nVersion += pData[7] - '0';
    }

    switch (nVersion) {
        case 10:
            switch (pData[8]) {
                case 'B':
                    nSize -= 13;
                    InitScriptBuffer(&m_aSlots[m_nRecursionLevel], pData + 13, nSize);
                    pFile->Unload();
                    return 0;
            }
            break;
    }
    m_nRecursionLevel--;
    pFile->Unload();
    return -96;
}
