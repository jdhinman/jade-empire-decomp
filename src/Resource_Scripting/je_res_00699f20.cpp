// Function: je_res_00699f20
// Address:  0x00699f20 (2072 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:57:06.587Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00699f20
/*
 * Notes:
 * CVirtualMachineDebuggerInstance::SendWatchWindowEntry serializes a single NWScript debugger watch-window entry into the G3L wire protocol, updates the cached watch-view table, and recursively emits child rows for expanded objects, engine structures, and script structs.
 * 
 * Parameters & Key Offsets:
 * - `this` (CVirtualMachineDebuggerInstance*): `m_pVM` at +0x00 (`m_pStackValues` at +0x1A0, `m_pImplementer` at +0x3B8 with vtable slots +0x34/+0x38/+0x44), `m_pSendBuffer` at +0x10, `m_nSendBufferSize` at +0x14, struct metadata arrays at +0x28/+0x2C/+0x30 (`m_pStructFieldCounts`, `m_ppStructFieldNames`, `m_ppStructFieldTypes`), and parallel watch-view arrays at +0x80..+0x9C (`Empty`, `Touched`, `Expanded`, `StackLocations`, `VariableNames`, `TypeNames`, `VarKeys`, `VariableValues`).
 * - Args: `(CExoString* pVarKey, CExoString* pVarName, CExoString* pVarValue, CExoString* pVarType, int nStackLocation)`.
 * 
 * Algorithm & Side Effects:
 * 1. Looks up an existing watch entry via `FindWatchViewEntry(pVarName, pVarType, nStackLocation)` and determines expandability (`'o'`/`'e'`/`'t'` -> 1, or 2 if expanded) and value-changed flag (`!=`).
 * 2. Packs `"G3L"` followed by `'s'` key, `'i'` expand state, `'s'` name, `'i'` changed flag, `'s'` value (clamped to `0xFFA - nPos` for 4096-byte buffer), and `'e'` terminator using big-endian 32-bit lengths/ints, then transmits via `DebuggerSendMessageToClient`.
 * 3. Allocates a new entry via `FindEmptyWatchViewEntry` if missing and updates cached strings and stack location.
 * 4. For `'o'`/`'e'` types, allocates 32-element name/value arrays, queries `DebuggerGetObjectWatchView` (parsing 8-hex-digit OID from `pVarValue` when `nStackLocation < 0`) or `DebuggerGetEngineStructureWatchView` (type digit `pVarType->CStr()[1] - '0'`), recurses on `"%s.%d"` (`i+1`) children with type `"s"`, and deletes the child strings/arrays.
 * 5. Marks `m_pWatchViewTouched[idx] = 1`; for `'t'` structs, sets `Expanded = 1`, parses struct ID via `atoi(pVarType->CStr() + 1)`, and recurses over each field using `GenerateValueFromType((nByteOffset >> 2) + nStackLocation, ...)` and `ComputeTypeSize`.
 * 
 * Codegen: MSVC 7.1 `/O2 /EHsc` with 6 EH states (3 recursive `CExoString` loops), shared `int nLen` producing exact `sub esp, 0x40` slot layout, and `char cEngineType` kept in `al` until argument push.
 */

#include <string.h>
#include <stdlib.h>

typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    CExoString& operator=(const CExoString& rhs);
    int operator!=(const CExoString& rhs) const;
    char* CStr() const;
    int GetLength() const;
    void Format(const char* szFormat, ...);
};

class CVirtualMachineImplementer {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void DebuggerGetEngineStructureWatchView(int nType, void* pEngineStruct, int* pCount, CExoString** pNames, CExoString** pValues);
    virtual void DebuggerGetObjectWatchView(uint32_t oid, int* pCount, CExoString** pNames, CExoString** pValues);
    virtual void Pad3C();
    virtual void Pad40();
    virtual void DebuggerSendMessageToClient(char* pBuffer, int nSize);
};

class CVirtualMachine {
public:
    int m_nPad0[104];
    uint32_t* m_pStackValues;
    int m_nPad1[133];
    CVirtualMachineImplementer* m_pImplementer;
};

class CVirtualMachineDebuggerInstance {
public:
    CVirtualMachine* m_pVM;
    int m_nPad04[3];
    char* m_pSendBuffer;
    int m_nSendBufferSize;
    int m_nPad18[4];
    int* m_pStructFieldCounts;
    CExoString** m_ppStructFieldNames;
    CExoString** m_ppStructFieldTypes;
    int m_nPad34[18];
    int m_nWatchViewArraySize;
    int* m_pWatchViewEmpty;
    int* m_pWatchViewTouched;
    int* m_pWatchViewExpanded;
    int* m_pWatchViewStackLocations;
    CExoString* m_pWatchViewVariableNames;
    CExoString* m_pWatchViewTypeNames;
    CExoString* m_pWatchViewVarKeys;
    CExoString* m_pWatchViewVariableValues;

    int FindWatchViewEntry(CExoString* pVarName, CExoString* pVarType, int nStackLocation);
    int FindEmptyWatchViewEntry();
    CExoString GenerateValueFromType(int nStackLocation, CExoString* pTypeName);
    int ComputeTypeSize(CExoString* pTypeName);
    void SendWatchWindowEntry(CExoString* pVarKey, CExoString* pVarName, CExoString* pVarValue, CExoString* pVarType, int nStackLocation);
};

void CVirtualMachineDebuggerInstance::SendWatchWindowEntry(
    CExoString* pVarKey,
    CExoString* pVarName,
    CExoString* pVarValue,
    CExoString* pVarType,
    int nStackLocation)
{
    int nExpandState = 0;
    int nEntryIndex = FindWatchViewEntry(pVarName, pVarType, nStackLocation);

    if (pVarType != 0 && pVarType->CStr() != 0) {
        char cType = pVarType->CStr()[0];
        if (cType == 'o' || cType == 'e' || cType == 't') {
            nExpandState = 1;
            if (nEntryIndex != -1 && m_pWatchViewExpanded[nEntryIndex] == 1) {
                nExpandState = 2;
            }
        }
    }

    int bValueChanged = 0;
    if (nEntryIndex != -1 && m_pWatchViewVariableValues[nEntryIndex] != *pVarValue) {
        bValueChanged = 1;
    }

    m_pSendBuffer[0] = 'G';
    m_pSendBuffer[1] = '3';
    m_pSendBuffer[2] = 'L';

    int nPos = 3;
    int nLen = pVarKey->GetLength();
    m_pSendBuffer[nPos] = 's';
    m_pSendBuffer[nPos + 1] = (char)((nLen & 0xFF000000) >> 24);
    m_pSendBuffer[nPos + 2] = (char)((nLen & 0x00FF0000) >> 16);
    m_pSendBuffer[nPos + 3] = (char)((nLen & 0x0000FF00) >> 8);
    m_pSendBuffer[nPos + 4] = (char)(nLen & 0x000000FF);
    memcpy(m_pSendBuffer + nPos + 5, pVarKey->CStr(), nLen);
    nPos += nLen + 5;

    m_pSendBuffer[nPos] = 'i';
    m_pSendBuffer[nPos + 1] = (char)((nExpandState & 0xFF000000) >> 24);
    m_pSendBuffer[nPos + 2] = (char)((nExpandState & 0x00FF0000) >> 16);
    m_pSendBuffer[nPos + 3] = (char)((nExpandState & 0x0000FF00) >> 8);
    m_pSendBuffer[nPos + 4] = (char)(nExpandState & 0x000000FF);
    nPos += 5;

    nLen = pVarName->GetLength();
    m_pSendBuffer[nPos] = 's';
    m_pSendBuffer[nPos + 1] = (char)((nLen & 0xFF000000) >> 24);
    m_pSendBuffer[nPos + 2] = (char)((nLen & 0x00FF0000) >> 16);
    m_pSendBuffer[nPos + 3] = (char)((nLen & 0x0000FF00) >> 8);
    m_pSendBuffer[nPos + 4] = (char)(nLen & 0x000000FF);
    memcpy(m_pSendBuffer + nPos + 5, pVarName->CStr(), nLen);
    nPos += nLen + 5;

    m_pSendBuffer[nPos] = 'i';
    m_pSendBuffer[nPos + 1] = (char)((bValueChanged & 0xFF000000) >> 24);
    m_pSendBuffer[nPos + 2] = (char)((bValueChanged & 0x00FF0000) >> 16);
    m_pSendBuffer[nPos + 3] = (char)((bValueChanged & 0x0000FF00) >> 8);
    m_pSendBuffer[nPos + 4] = (char)(bValueChanged & 0x000000FF);
    nPos += 5;

    nLen = pVarValue->GetLength();
    if (nLen >= 0xFFA - nPos) {
        nLen = 0xFFA - nPos;
    }
    m_pSendBuffer[nPos] = 's';
    m_pSendBuffer[nPos + 1] = (char)((nLen & 0xFF000000) >> 24);
    m_pSendBuffer[nPos + 2] = (char)((nLen & 0x00FF0000) >> 16);
    m_pSendBuffer[nPos + 3] = (char)((nLen & 0x0000FF00) >> 8);
    m_pSendBuffer[nPos + 4] = (char)(nLen & 0x000000FF);
    memcpy(m_pSendBuffer + nPos + 5, pVarValue->CStr(), nLen);
    nPos += nLen + 5;

    m_pSendBuffer[nPos] = 'e';
    nPos++;
    m_nSendBufferSize = nPos;
    CVirtualMachine* pVM = m_pVM;
    pVM->m_pImplementer->DebuggerSendMessageToClient(m_pSendBuffer, m_nSendBufferSize);

    if (nEntryIndex == -1) {
        nEntryIndex = FindEmptyWatchViewEntry();
        m_pWatchViewEmpty[nEntryIndex] = 0;
        m_pWatchViewExpanded[nEntryIndex] = 0;
        m_pWatchViewStackLocations[nEntryIndex] = nStackLocation;
        m_pWatchViewVariableNames[nEntryIndex] = *pVarName;
        m_pWatchViewTypeNames[nEntryIndex] = *pVarType;
        m_pWatchViewVarKeys[nEntryIndex] = *pVarKey;
        m_pWatchViewVariableValues[nEntryIndex] = *pVarValue;
    } else {
        m_pWatchViewStackLocations[nEntryIndex] = nStackLocation;
        m_pWatchViewVariableNames[nEntryIndex] = *pVarName;
        m_pWatchViewTypeNames[nEntryIndex] = *pVarType;
        m_pWatchViewVarKeys[nEntryIndex] = *pVarKey;
        m_pWatchViewVariableValues[nEntryIndex] = *pVarValue;
    }

    if (pVarType != 0 && pVarType->CStr() != 0) {
        char cType = pVarType->CStr()[0];
        if (cType == 'o' || cType == 'e') {
            int nChildCount = 32;
            CExoString** pChildNames = new CExoString*[nChildCount];
            CExoString** pChildValues = new CExoString*[nChildCount];
            if (cType == 'o') {
                if (m_pWatchViewExpanded[nEntryIndex] == 1) {
                    if (nStackLocation >= 0) {
                        m_pVM->m_pImplementer->DebuggerGetObjectWatchView(
                            m_pVM->m_pStackValues[nStackLocation],
                            &nChildCount,
                            pChildNames,
                            pChildValues);
                    } else {
                        uint32_t oid = 0;
                        for (unsigned int i = 0; i < 8; ++i) {
                            char ch = pVarValue->CStr()[i];
                            int nDigit = 0;
                            if (ch >= '0' && ch <= '9') {
                                nDigit = ch - '0';
                            } else if (ch >= 'A' && ch <= 'F') {
                                nDigit = ch - 'A' + 10;
                            } else if (ch >= 'a' && ch <= 'f') {
                                nDigit = ch - 'a' + 10;
                            }
                            oid = (oid << 4) + nDigit;
                        }
                        CVirtualMachine* pVM = m_pVM;
                        pVM->m_pImplementer->DebuggerGetObjectWatchView(
                            oid,
                            &nChildCount,
                            pChildNames,
                            pChildValues);
                    }

                    for (int i = 0; i < nChildCount; ++i) {
                        CExoString sChildKey;
                        sChildKey.Format("%s.%d", pVarKey->CStr(), i + 1);
                        CExoString sChildType("s");
                        SendWatchWindowEntry(&sChildKey, pChildNames[i], pChildValues[i], &sChildType, -1);
                        if (pChildNames[i] != 0) {
                            delete pChildNames[i];
                        }
                        if (pChildValues[i] != 0) {
                            delete pChildValues[i];
                        }
                    }
                }
            } else if (cType == 'e') {
                if (m_pWatchViewExpanded[nEntryIndex] == 1) {
                    char cEngineType = pVarType->CStr()[1];
                    m_pVM->m_pImplementer->DebuggerGetEngineStructureWatchView(
                        cEngineType - '0',
                        (void*)m_pVM->m_pStackValues[nStackLocation],
                        &nChildCount,
                        pChildNames,
                        pChildValues);

                    for (int i = 0; i < nChildCount; ++i) {
                        CExoString sChildKey;
                        sChildKey.Format("%s.%d", pVarKey->CStr(), i + 1);
                        CExoString sChildType("s");
                        SendWatchWindowEntry(&sChildKey, pChildNames[i], pChildValues[i], &sChildType, -1);
                        if (pChildNames[i] != 0) {
                            delete pChildNames[i];
                        }
                        if (pChildValues[i] != 0) {
                            delete pChildValues[i];
                        }
                    }
                }
            }
            delete[] pChildNames;
            delete[] pChildValues;
        }
    }

    m_pWatchViewTouched[nEntryIndex] = 1;

    if (pVarType != 0 && pVarType->CStr() != 0 && pVarType->CStr()[0] == 't') {
        m_pWatchViewExpanded[nEntryIndex] = 1;
        int nStructId = atoi(pVarType->CStr() + 1);
        int nFieldCount = m_pStructFieldCounts[nStructId];
        int nByteOffset = 0;
        for (int i = 0; i < nFieldCount; ++i) {
            CExoString sChildKey;
            sChildKey.Format("%s.%d", pVarKey->CStr(), i);
            int nChildStackLoc = (nByteOffset >> 2) + nStackLocation;
            CExoString sFieldValue = GenerateValueFromType(nChildStackLoc, &m_ppStructFieldTypes[nStructId][i]);
            SendWatchWindowEntry(
                &sChildKey,
                &m_ppStructFieldNames[nStructId][i],
                &sFieldValue,
                &m_ppStructFieldTypes[nStructId][i],
                nChildStackLoc);
            nByteOffset += ComputeTypeSize(&m_ppStructFieldTypes[nStructId][i]);
        }
    }
}
