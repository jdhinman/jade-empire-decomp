// Function: je_crt_00694460
// Address:  0x00694460 (604 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:12.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694460
/*
 * Notes:
 * CVirtualMachineStack::LoadStack (VA 0x00694460, 604 bytes, __thiscall ret 0x8) deserializes a saved BioWare NWScript virtual machine stack from a GFF resource (CResGFF *pRes, CResStruct *pStruct). Struct layout of CVirtualMachineStack: +0x00 m_nStackPointer (int32_t), +0x04 m_nBasePointer (int32_t), +0x08 m_nTotalSize (int32_t), +0x0C m_pchStackTypes (char*), +0x10 m_pStackNodes (int32_t*), and +0x14 m_pVM (CVirtualMachine*, whose implementer interface pointer sits at +0x3B8 with LoadEngineStructure at vtable slot +0x28). The function reads BasePointer, StackPointer, and TotalSize via CResGFF::ReadFieldINT; if TotalSize <= 0 it skips allocation and returns 1 (TRUE). Otherwise it allocates m_pchStackTypes (new char[TotalSize]) and m_pStackNodes (new int32_t[TotalSize]), fetches the Stack GFF list, and loops i = 0 .. m_nStackPointer - 1 (skipping the loop when StackPointer <= 0). Each entry reads its signed byte Type and dispatches via a 4-entry jump table: case 3 (INT) uses ReadFieldINT; case 4 (FLOAT) reads x87 ST(0) via ReadFieldFLOAT and stores raw IEEE-754 bits into m_pStackNodes[i] via a spilled float temporary; case 5 (STRING) heap-allocates a 12-byte Jade Empire ScriptString (new ScriptString()) and assigns the by-value result of ReadFieldCExoString using its implicit default-argument temporary (""), generating MSVC /EHsc fs:0x0 unwind states 0, 1, and 2 across operator new, the default-argument temporary, and the sret temporary; case 6 (OBJECT) uses ReadFieldDWORD; and any other type delegates (type - 16) to m_pVM->m_pImplementer->LoadEngineStructure. Note on ABI/codegen: MSVC 2003 packs the local bSuccess flag into the dead stack home of pStruct (+0x0C) and both the case-4 float spill and case-5 operator new temporary into the dead stack home of pRes (+0x08), keeping the local frame at exactly 0x24 bytes. Modding edge cases: LoadStack does not free pre-existing m_pchStackTypes/m_pStackNodes buffers before overwriting them, does not clamp m_nStackPointer against m_nTotalSize (a malformed save with StackPointer > TotalSize would overrun both arrays), and does not guard against null pStr if operator new returns 0.
 */

#include "je_common.h"

struct CResStruct {
    int32_t m_nId;
    CResStruct() { m_nId = -1; }
};

struct CResList {
    int32_t m_nId;
    int32_t m_nCount;
    CResList() { m_nId = -1; m_nCount = -1; }
};

struct ScriptString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    ScriptString();
    ScriptString(const char *s);
    ~ScriptString();
    ScriptString &operator=(const ScriptString &rhs);
};

struct CResGFF {
    int32_t GetList(CResList *pList, CResStruct *pStruct, const char *szFieldID);
    int32_t GetListElement(CResStruct *pStruct, CResList *pList, uint32_t nIndex);
    char ReadFieldCHAR(CResStruct *pStruct, const char *szFieldID, int32_t *pSuccess, char cDefault = 0);
    uint32_t ReadFieldDWORD(CResStruct *pStruct, const char *szFieldID, int32_t *pSuccess, uint32_t nDefault = 0);
    int32_t ReadFieldINT(CResStruct *pStruct, const char *szFieldID, int32_t *pSuccess, int32_t nDefault = 0);
    float ReadFieldFLOAT(CResStruct *pStruct, const char *szFieldID, int32_t *pSuccess, float fDefault = 0.0f);
    ScriptString ReadFieldCExoString(CResStruct *pStruct, const char *szFieldID, int32_t *pSuccess, const ScriptString &sDefault = "");
};

struct CVirtualMachineImplementer {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual int32_t LoadEngineStructure(int32_t nType, void **ppStruct, CResGFF *pRes, CResStruct *pStruct);
};

struct CVirtualMachine {
    uint8_t pad_00[0x3b8];
    CVirtualMachineImplementer *m_pImplementer;
};

extern const char g_szBasePointer[];
extern const char g_szStackPointer[];
extern const char g_szTotalSize[];
extern const char g_szStack[];
extern const char g_szType[];
extern const char g_szValue[];

struct CVirtualMachineStack {
    int32_t m_nStackPointer;
    int32_t m_nBasePointer;
    int32_t m_nTotalSize;
    char *m_pchStackTypes;
    int32_t *m_pStackNodes;
    CVirtualMachine *m_pVM;

    int32_t sub_00694460(CResGFF *pRes, CResStruct *pStruct);
};

int32_t CVirtualMachineStack::sub_00694460(CResGFF *pRes, CResStruct *pStruct) {
    int32_t bSuccess;
    CResStruct cElementStruct;
    CResList cList;

    m_nBasePointer = pRes->ReadFieldINT(pStruct, g_szBasePointer, &bSuccess);
    m_nStackPointer = pRes->ReadFieldINT(pStruct, g_szStackPointer, &bSuccess);
    m_nTotalSize = pRes->ReadFieldINT(pStruct, g_szTotalSize, &bSuccess);

    if (m_nTotalSize > 0) {
        m_pchStackTypes = new char[m_nTotalSize];
        m_pStackNodes = new int32_t[m_nTotalSize];
        pRes->GetList(&cList, pStruct, g_szStack);

        for (int32_t i = 0; i < m_nStackPointer; i++) {
            pRes->GetListElement(&cElementStruct, &cList, i);
            m_pchStackTypes[i] = pRes->ReadFieldCHAR(&cElementStruct, g_szType, &bSuccess);
            switch (m_pchStackTypes[i]) {
                case 3:
                    m_pStackNodes[i] = pRes->ReadFieldINT(&cElementStruct, g_szValue, &bSuccess);
                    break;
                case 4: {
                    float fVal = pRes->ReadFieldFLOAT(&cElementStruct, g_szValue, &bSuccess);
                    m_pStackNodes[i] = *(int32_t *)&fVal;
                    break;
                }
                case 5: {
                    ScriptString *pStr = new ScriptString();
                    *pStr = pRes->ReadFieldCExoString(&cElementStruct, g_szValue, &bSuccess);
                    m_pStackNodes[i] = (int32_t)pStr;
                    break;
                }
                case 6:
                    m_pStackNodes[i] = (int32_t)pRes->ReadFieldDWORD(&cElementStruct, g_szValue, &bSuccess);
                    break;
                default:
                    m_pVM->m_pImplementer->LoadEngineStructure(m_pchStackTypes[i] - 16, (void **)&m_pStackNodes[i], pRes, &cElementStruct);
                    break;
            }
        }
    }
    return 1;
}
