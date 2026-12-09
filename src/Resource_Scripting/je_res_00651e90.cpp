// Function: je_res_00651e90
// Address:  0x00651e90 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:18:23.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651e90
/*
 * Notes:
 * Reads a GFF CExoString field (type 10) by label from a CResStruct in a BioWare Aurora GFF resource (Resource_Scripting.cpp / resgff.cpp:0x835), returning a newly constructed CExoString via sret or a copy of sDefault on failure.
 * 
 * Parameters and Struct Layout (CResGFF::ReadFieldCExoString, __thiscall, ret 0x14):
 * - Hidden sret pointer ([esp+0x10]): destination CExoStringVal buffer returned in EAX.
 * - pStruct (CResStruct*, [esp+0x14]): GFF structure containing the field; slot is reused for the nRawSize out-parameter after pStruct is moved to EDI.
 * - pszFieldID (const char*, [esp+0x18]): field label string.
 * - bSuccess (int&, [esp+0x1c]): receives 1 on success or 0 on failure.
 * - sDefault (const CExoStringVal&, [esp+0x20]): fallback string copied via CExoString copy constructor (0x00653540) on failure.
 * 
 * Algorithm and Side Effects:
 * - If pStruct or pszFieldID is null, sets bSuccess = 0 and returns a copy of sDefault.
 * - Looks up the field via GetFieldByLabel (0x00651610) and GetField (0x006505a0).
 * - If pField is non-null: checks pField->m_nType == 10 (GFF CExoString). On type mismatch, triggers g_pExoBase->m_pDebug->Assert(0x835, ".\\resgff.cpp", 0) (0x005a3290) and falls through to default return.
 * - Reads the raw data payload via GetDataField (0x00650630) and validates pData != null, nSize >= 4, and nSize >= *(uint32_t*)pData + 4.
 * - On success, sets bSuccess = 1 and constructs the return value in-place using CExoString(const char*, int) (0x006535d0) with (pData + 4, nLen).
 * 
 * Compiler Codegen Notes:
 * - Declaring ~CExoStringVal() on the sret return type causes MSVC 7.1 (/O2) to emit the 4-byte return-constructed flag slot (push ecx; mov [esp+0x8], 0) without triggering fs:0x0 EH (since no local CExoStringVal exists), while scoping nRawSize around GetDataField lets it coalesce into the dead pStruct parameter slot [esp+0x14].
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoStringVal {
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringVal(const CExoStringVal& sOther);
    CExoStringVal(const char* pData, int nLength);
    ~CExoStringVal();
};

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
};

struct CResGFF {
    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* pszFieldID);
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);
    uint8_t* GetDataField(CResGFFField* pField, uint32_t* pOutSize);

    CExoStringVal ReadFieldCExoString(CResStruct* pStruct, const char* pszFieldID, int& bSuccess, const CExoStringVal& sDefault);
};

CExoStringVal CResGFF::ReadFieldCExoString(
    CResStruct* pStruct,
    const char* pszFieldID,
    int& bSuccess,
    const CExoStringVal& sDefault)
{
    if (!pStruct || !pszFieldID) {
        bSuccess = 0;
        return sDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, pszFieldID);
    CResGFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField) {
        if (pField->m_nType == 10) {
            uint32_t nSize;
            uint8_t* pData;
            {
                uint32_t nRawSize;
                pData = GetDataField(pField, &nRawSize);
                nSize = nRawSize;
            }
            if (!pData || nSize < 4) {
                bSuccess = 0;
                return sDefault;
            }
            uint32_t nLen = *(uint32_t*)pData;
            if (nSize < nLen + 4) {
                bSuccess = 0;
                return sDefault;
            }
            bSuccess = 1;
            return CExoStringVal((const char*)(pData + 4), nLen);
        }
        g_pExoBase->m_pDebug->Assert(0x835, ".\\resgff.cpp", 0);
    }

    bSuccess = 0;
    return sDefault;
}
