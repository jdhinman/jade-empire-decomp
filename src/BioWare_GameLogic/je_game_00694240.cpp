// Function: je_game_00694240
// Address:  0x00694240 (532 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:40:23.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00694240
/*
 * Notes:
 * CVirtualMachineStack::SaveStack (0x00694240, 532 B) serializes the NWScript virtual machine operand stack into a BioWare GFF resource structure for savegame persistence (__thiscall, 2 pointer args CResGFF* pRes and CResStruct* pStruct, ret 0x8).
 * 
 * Parameters & Key Offsets:
 * - `this` (CVirtualMachineStack): m_nStackPointer (+0x00), m_nBasePointer (+0x04), m_nTotalSize (+0x08), m_pchStackTypes (+0x0c, signed char array of NWScript type tags), m_pStackNodes (+0x10, 32-bit element storage), m_pVM (+0x14, pointing to CVirtualMachine whose m_pCmdImplementer is at +0x3b8 with SaveGameDefinedStructure at vtable +0x24).
 * - Local stack frame (0x18 bytes + SEH): 4-byte CResStruct elemStruct (-1 init), 8-byte CResList stackList (-1/-1 init), and a 12-byte CExoString sEmpty("") scoped inside case 5.
 * 
 * Algorithm & Side Effects:
 * - Conditionally writes non-zero header fields "BasePointer", "StackPointer", and "TotalSize" to pStruct via CResGFF::WriteFieldINT.
 * - When m_nTotalSize > 0, adds a GFF list named "Stack" and iterates i = 0 .. m_nStackPointer - 1:
 *   - Calls AddListElement(&elemStruct, &stackList, i) and writes non-zero m_pchStackTypes[i] under label "Type" via WriteFieldCHAR.
 *   - Dispatches on signed m_pchStackTypes[i] via a 4-entry direct jump table (cases 3..6) plus default:
 *     - case 3 (INT): writes non-zero int "Value" via WriteFieldINT.
 *     - case 4 (FLOAT): writes non-zero float "Value" via WriteFieldFLOAT.
 *     - case 5 (STRING): constructs CExoString sEmpty("") and writes *pStr under "Value" via WriteFieldCExoString if !(*pStr == sEmpty).
 *     - case 6 (OBJECT_ID): writes non-zero DWORD "Value" via WriteFieldDWORD.
 *     - default (engine-defined structures >= 0x10): delegates to m_pVM->m_pCmdImplementer->SaveGameDefinedStructure(type - 0x10, ptr, pRes, &elemStruct).
 * - Always returns 1.
 * 
 * Compiler Codegen Notes:
 * - Scoping `CExoString sEmpty("")` as a named local inside `case 5` causes its destructor to run after `WriteFieldCExoString` under SEH state 0 -> -1, matching the exact EH layout and 0x18-byte frame.
 * - Both `pRes` and `pStruct` argument slots are dead after `AddList`, allowing MSVC 7.1 to reuse `[esp+0x38]` and `[esp+0x3c]` for `chType` and `fVal` spills.
 */

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(const char* szStr);
    ~CExoString();

    int operator==(const CExoString& rOther) const;
};

struct CResStruct {
    int m_nID;
    CResStruct() : m_nID(-1) {}
};

struct CResList {
    int m_nID;
    int m_nPad;
    CResList() : m_nID(-1), m_nPad(-1) {}
};

struct CResGFF {
    void WriteFieldINT(CResStruct* pStruct, int nValue, const char* szLabel);
    void AddList(CResList* pList, CResStruct* pStruct, const char* szLabel);
    void AddListElement(CResStruct* pElem, CResList* pList, int nIndex);
    void WriteFieldCHAR(CResStruct* pStruct, char chValue, const char* szLabel);
    void WriteFieldFLOAT(CResStruct* pStruct, float fValue, const char* szLabel);
    void WriteFieldCExoString(CResStruct* pStruct, const CExoString& sValue, const char* szLabel);
    void WriteFieldDWORD(CResStruct* pStruct, unsigned long dwValue, const char* szLabel);
};

struct CVirtualMachineImplementer {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual int SaveGameDefinedStructure(int nEngineType, void* pStructure, CResGFF* pRes, CResStruct* pStruct); // +0x24
};

struct CVirtualMachine {
    unsigned char m_pad00[0x3b8];
    CVirtualMachineImplementer* m_pCmdImplementer; // +0x3b8
};

struct CVirtualMachineStack {
    int m_nStackPointer;      // +0x00
    int m_nBasePointer;       // +0x04
    int m_nTotalSize;         // +0x08
    char* m_pchStackTypes;    // +0x0c
    int* m_pStackNodes;       // +0x10
    CVirtualMachine* m_pVM;   // +0x14

    int SaveStack(CResGFF* pRes, CResStruct* pStruct);
};

int CVirtualMachineStack::SaveStack(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct elemStruct;
    CResList stackList;

    if (m_nBasePointer != 0) {
        pRes->WriteFieldINT(pStruct, m_nBasePointer, "BasePointer");
    }
    if (m_nStackPointer != 0) {
        pRes->WriteFieldINT(pStruct, m_nStackPointer, "StackPointer");
    }
    if (m_nTotalSize != 0) {
        pRes->WriteFieldINT(pStruct, m_nTotalSize, "TotalSize");
    }

    if (m_nTotalSize > 0) {
        pRes->AddList(&stackList, pStruct, "Stack");
        for (int i = 0; i < m_nStackPointer; i++) {
            pRes->AddListElement(&elemStruct, &stackList, i);
            char chType = m_pchStackTypes[i];
            if (chType != 0) {
                pRes->WriteFieldCHAR(&elemStruct, chType, "Type");
            }
            switch (m_pchStackTypes[i]) {
            case 3:
                if (m_pStackNodes[i] != 0) {
                    pRes->WriteFieldINT(&elemStruct, m_pStackNodes[i], "Value");
                }
                break;
            case 4: {
                float fVal = *(float*)&m_pStackNodes[i];
                if (fVal != 0.0f) {
                    pRes->WriteFieldFLOAT(&elemStruct, fVal, "Value");
                }
                break;
            }
            case 5: {
                CExoString sEmpty("");
                CExoString* pStr = (CExoString*)m_pStackNodes[i];
                if (!(*pStr == sEmpty)) {
                    pRes->WriteFieldCExoString(&elemStruct, *pStr, "Value");
                }
                break;
            }
            case 6:
                if (m_pStackNodes[i] != 0) {
                    pRes->WriteFieldDWORD(&elemStruct, (unsigned long)m_pStackNodes[i], "Value");
                }
                break;
            default:
                m_pVM->m_pCmdImplementer->SaveGameDefinedStructure(
                    m_pchStackTypes[i] - 0x10,
                    (void*)m_pStackNodes[i],
                    pRes,
                    &elemStruct);
                break;
            }
        }
    }

    return 1;
}
