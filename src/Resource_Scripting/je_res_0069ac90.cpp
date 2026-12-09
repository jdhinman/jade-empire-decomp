// Function: je_res_0069ac90
// Address:  0x0069ac90 (683 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:35:56.766Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069ac90
/*
 * Notes:
 * Subsystem & Role: CVirtualMachineDebuggerInstance::SendDebuggerTypeAndWatchList transmits the initial script-debugger watch window entries and engine type labels to an attached remote NWScript debugger client.
 * 
 * Parameters & Key Offsets:
 * - this (CVirtualMachineDebuggerInstance*): m_pVM (+0x00, CVirtualMachine*), m_pSendBuffer (+0x10, char*), m_nSendBufferSize (+0x14, int).
 * - CVirtualMachine: m_pCmdImplementer (+0x3b8, CVirtualMachineCmdImplementer*), exposing virtual slots +0x2c (GetDebuggerWatchWindowEntry), +0x30 (GetDebuggerTypeName), and +0x44 (SendDebugMessage).
 * 
 * Algorithm & Packet Format:
 * 1. Iterates indices 0..9, fetching each watch entry as a CExoString. When GetLength() > 0, formats packet header "G1Ks", writes the 4-byte big-endian string length at offsets +4..+7, copies the payload via memcpy to +8, appends terminator 'e', updates m_nSendBufferSize = nLen + 9, and transmits via SendDebugMessage.
 * 2. Allocates one CExoString before a second loop over indices 0..7, assigning each debugger type name and framing it with headers "G2Ts", "G3Ts", "G3Os", "G3Vs", "G4Es", "G4Os", "G4Is", and "G4Gs" respectively, followed by big-endian length, payload copy, 'e', and SendDebugMessage.
 * 
 * Compiler Codegen Notes:
 * Accessing m_pVM through an inline GetVM() accessor forces MSVC 7.1 (/O2 /Ob2) to materialize the pointer in eax before loading m_pCmdImplementer and m_pSendBuffer, reproducing the exact scratch-register phase across all 215 instructions and 3 SEH unwind states (watch string, type string, and return temporary).
 */

// CVirtualMachineDebuggerInstance::SendDebuggerTypeAndWatchList - Aurora VM Debugger

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rOther);
    int GetLength() const;
    char* CStr() const;
};

class CVirtualMachineCmdImplementer {
public:
    virtual void Pad00() = 0;
    virtual void Pad04() = 0;
    virtual void Pad08() = 0;
    virtual void Pad0c() = 0;
    virtual void Pad10() = 0;
    virtual void Pad14() = 0;
    virtual void Pad18() = 0;
    virtual void Pad1c() = 0;
    virtual void Pad20() = 0;
    virtual void Pad24() = 0;
    virtual void Pad28() = 0;
    virtual CExoString GetDebuggerWatchWindowEntry(int nIndex) = 0;
    virtual CExoString GetDebuggerTypeName(int nIndex) = 0;
    virtual void Pad34() = 0;
    virtual void Pad38() = 0;
    virtual void Pad3c() = 0;
    virtual void Pad40() = 0;
    virtual void SendDebugMessage(char* pBuffer, int nSize) = 0;
};

class CVirtualMachine {
public:
    unsigned char m_nPad00[0x3b8];
    CVirtualMachineCmdImplementer* m_pCmdImplementer;
};

class CVirtualMachineDebuggerInstance {
public:
    CVirtualMachine* m_pVM;
    unsigned char m_nPad04[0x0c];
    char* m_pSendBuffer;
    int m_nSendBufferSize;

    void SendDebuggerTypeAndWatchList();
    CVirtualMachine* GetVM() { return m_pVM; }
};

void CVirtualMachineDebuggerInstance::SendDebuggerTypeAndWatchList() {
    for (int i = 0; i < 10; i++) {
        CExoString sWatch = GetVM()->m_pCmdImplementer->GetDebuggerWatchWindowEntry(i);
        int nLen = sWatch.GetLength();
        if (nLen > 0) {
            m_pSendBuffer[0] = 'G';
            m_pSendBuffer[1] = '1';
            m_pSendBuffer[2] = 'K';
            m_pSendBuffer[3] = 's';
            m_pSendBuffer[4] = (char)((nLen & 0xFF000000) >> 24);
            m_pSendBuffer[5] = (char)((nLen & 0x00FF0000) >> 16);
            m_pSendBuffer[6] = (char)((nLen & 0x0000FF00) >> 8);
            m_pSendBuffer[7] = (char)(nLen & 0x000000FF);
            memcpy(&m_pSendBuffer[8], sWatch.CStr(), nLen);
            m_pSendBuffer[nLen + 8] = 'e';
            m_nSendBufferSize = nLen + 9;
            GetVM()->m_pCmdImplementer->SendDebugMessage(m_pSendBuffer, m_nSendBufferSize);
        }
    }

    CExoString sTypeName;
    for (int i = 0; i < 8; i++) {
        sTypeName = GetVM()->m_pCmdImplementer->GetDebuggerTypeName(i);
        int nLen = sTypeName.GetLength();
        m_pSendBuffer[0] = 'G';
        if (i == 0) {
            m_pSendBuffer[1] = '2';
            m_pSendBuffer[2] = 'T';
        } else if (i == 1) {
            m_pSendBuffer[1] = '3';
            m_pSendBuffer[2] = 'T';
        } else if (i == 2) {
            m_pSendBuffer[1] = '3';
            m_pSendBuffer[2] = 'O';
        } else if (i == 3) {
            m_pSendBuffer[1] = '3';
            m_pSendBuffer[2] = 'V';
        } else if (i == 4) {
            m_pSendBuffer[1] = '4';
            m_pSendBuffer[2] = 'E';
        } else if (i == 5) {
            m_pSendBuffer[1] = '4';
            m_pSendBuffer[2] = 'O';
        } else if (i == 6) {
            m_pSendBuffer[1] = '4';
            m_pSendBuffer[2] = 'I';
        } else {
            m_pSendBuffer[1] = '4';
            m_pSendBuffer[2] = 'G';
        }
        m_pSendBuffer[3] = 's';
        m_pSendBuffer[4] = (char)((nLen & 0xFF000000) >> 24);
        m_pSendBuffer[5] = (char)((nLen & 0x00FF0000) >> 16);
        m_pSendBuffer[6] = (char)((nLen & 0x0000FF00) >> 8);
        m_pSendBuffer[7] = (char)(nLen & 0x000000FF);
        memcpy(&m_pSendBuffer[8], sTypeName.CStr(), nLen);
        m_pSendBuffer[nLen + 8] = 'e';
        m_nSendBufferSize = nLen + 9;
        GetVM()->m_pCmdImplementer->SendDebugMessage(m_pSendBuffer, m_nSendBufferSize);
    }
}
