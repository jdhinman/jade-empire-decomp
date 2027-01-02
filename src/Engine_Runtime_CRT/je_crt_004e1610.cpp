// Function: je_crt_004e1610
// Address:  0x004e1610 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:55:31.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1610
/*
 * Notes:
 * Saves a small 8-byte record to a resource struct, __thiscall with two stack arguments (writer, struct) and ret 8. Fields are written only when they differ from a default: the byte at +3 (default 0), the 16-bit value at +0 (default 0), the byte at +2 (default 0) and the dword at +4 (default -1). Each write goes through a helper that returns 1 when the value is skipped and otherwise returns the writer's result. Only the result for the +4 field reaches the caller, so failures in the first three writes are dropped. The two byte fields use the same callee (0x00652510), the 16-bit field uses 0x006525b0 and the dword uses 0x00652650. The listing matches under the /G7 pass. Class, method and label names are inferred; the label strings are only visible as addresses.
 */

class CResStruct;

class CResGFF {
public:
    int WriteFieldBYTE(CResStruct* pStruct, unsigned char nValue, const char* szLabel);
    int WriteFieldSHORT(CResStruct* pStruct, short nValue, const char* szLabel);
    int WriteFieldINT(CResStruct* pStruct, int nValue, const char* szLabel);

    int WriteFieldBYTE(CResStruct* pStruct, unsigned char nValue, const char* szLabel, unsigned char nDefault) {
        if (nValue == nDefault) {
            return 1;
        }
        return WriteFieldBYTE(pStruct, nValue, szLabel);
    }
    int WriteFieldSHORT(CResStruct* pStruct, short nValue, const char* szLabel, short nDefault) {
        if (nValue == nDefault) {
            return 1;
        }
        return WriteFieldSHORT(pStruct, nValue, szLabel);
    }
    int WriteFieldINT(CResStruct* pStruct, int nValue, const char* szLabel, int nDefault) {
        if (nValue == nDefault) {
            return 1;
        }
        return WriteFieldINT(pStruct, nValue, szLabel);
    }
};

extern const char g_szField3[];
extern const char g_szField0[];
extern const char g_szField2[];
extern const char g_szField4[];

class CInventoryEntry {
public:
    short m_nField0;
    unsigned char m_nField2;
    unsigned char m_nField3;
    int m_nField4;

    int SaveToGFF(CResGFF* pResGFF, CResStruct* pResStruct);
};

int CInventoryEntry::SaveToGFF(CResGFF* pResGFF, CResStruct* pResStruct) {
    pResGFF->WriteFieldBYTE(pResStruct, m_nField3, g_szField3, 0);
    pResGFF->WriteFieldSHORT(pResStruct, m_nField0, g_szField0, 0);
    pResGFF->WriteFieldBYTE(pResStruct, m_nField2, g_szField2, 0);
    return pResGFF->WriteFieldINT(pResStruct, m_nField4, g_szField4, -1);
}
