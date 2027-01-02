// Function: je_res_0069bfa0
// Address:  0x0069bfa0 (651 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T11:22:52.648Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069bfa0
/*
 * Notes:
 * Parses one message from the script debugger's input buffer at *pOffset and runs it. Every message starts with 'D' and ends with 'e'. D0X: returns 0. D2F plus a number: sends the contents of that file, with the 1-based number in the message turned into a 0-based index. D3F plus a string: adds the string as a watch expression, sends the watch values for the current instruction pointer, then echoes the string back as G3Ss, a 4-byte big-endian length, the text and 'e'. An empty string is not echoed. D41: returns 0. D42 and D43: return the result of the step function called with 0 and 1. On success the offset is moved past the message. Anything not recognised sets the offset to 0x1000 and returns 1, which drops the rest of the buffer if 0x1000 is its size. The function does not check the output buffer's size before copying the echoed string. Names here are descriptive guesses.
 */

#include <string.h>

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const CExoString& sOther);
    ~CExoString();

    const char* CStr() const;
    int32_t GetLength() const;
};

class CVirtualMachineDebugClient {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void SendDebugMessage(uint8_t* pData, int32_t nSize);
};

class CVirtualMachine {
public:
    uint8_t m_pad00[0x3B8];
    CVirtualMachineDebugClient* m_pDebugClient;
};

class CVirtualMachineDebuggerInstance {
public:
    CVirtualMachine* m_pVM;
    uint8_t m_pad04[0x04];
    uint8_t* m_pInputBuffer;
    uint8_t m_pad0C[0x04];
    uint8_t* m_pOutputBuffer;
    int32_t m_nOutputBufferSize;
    uint8_t m_pad18[0xD0];
    int32_t m_nCurrentIP;

    int32_t ReadIntegerFromInput(int32_t* pOffset, int32_t* pOutValue);
    int32_t ReadStringFromInput(int32_t* pOffset, CExoString* pOutString);
    void AddWatchExpression(CExoString sWatchExpr);
    void SendWatchValues(int32_t nIP);
    void SendFileContents(int32_t nFileIndex, int32_t bFlag);
    int32_t StepExecution(int32_t bStepInto);

    bool IsCommand(int32_t* pOffset, uint8_t c1, uint8_t c2) {
        return m_pInputBuffer[*pOffset + 1] == c1 && m_pInputBuffer[*pOffset + 2] == c2;
    }
    int32_t ParseAndExecuteMessage(int32_t* pOffset);
};

int32_t CVirtualMachineDebuggerInstance::ParseAndExecuteMessage(int32_t* pOffset) {
    if (m_pInputBuffer[*pOffset] == 'D') {
        if (IsCommand(pOffset, '0', 'X') && m_pInputBuffer[*pOffset + 3] == 'e') {
            *pOffset += 4;
            return 0;
        }

        if (IsCommand(pOffset, '2', 'F')) {
            *pOffset += 3;
            int32_t nFileNum;
            if (ReadIntegerFromInput(pOffset, &nFileNum) == 1 &&
                m_pInputBuffer[*pOffset] == 'e') {
                (*pOffset)++;
                SendFileContents(nFileNum - 1, 0);
                return 1;
            }
        }

        if (IsCommand(pOffset, '3', 'F')) {
            *pOffset += 3;
            CExoString sWatchExpr;
            if (ReadStringFromInput(pOffset, &sWatchExpr) == 1 &&
                m_pInputBuffer[*pOffset] == 'e') {
                (*pOffset)++;
                AddWatchExpression(sWatchExpr);
                SendWatchValues(m_nCurrentIP);
                int32_t nLen = sWatchExpr.GetLength();
                if (nLen > 0) {
                    m_pOutputBuffer[0] = 'G';
                    m_pOutputBuffer[1] = '3';
                    m_pOutputBuffer[2] = 'S';
                    m_pOutputBuffer[3] = 's';
                    m_pOutputBuffer[4] = (uint8_t)((nLen & 0xFF000000) >> 24);
                    m_pOutputBuffer[5] = (uint8_t)((nLen & 0x00FF0000) >> 16);
                    m_pOutputBuffer[6] = (uint8_t)((nLen & 0x0000FF00) >> 8);
                    m_pOutputBuffer[7] = (uint8_t)(nLen & 0x000000FF);
                    memcpy(m_pOutputBuffer + 8, sWatchExpr.CStr(), nLen);
                    m_pOutputBuffer[nLen + 8] = 'e';
                    m_nOutputBufferSize = nLen + 9;
                    CVirtualMachine* pVM = m_pVM;
                    pVM->m_pDebugClient->SendDebugMessage(m_pOutputBuffer, m_nOutputBufferSize);
                }
                return 1;
            }
        }

        if (m_pInputBuffer[*pOffset + 1] == '4') {
            if (m_pInputBuffer[*pOffset + 2] == '1' &&
                m_pInputBuffer[*pOffset + 3] == 'e') {
                *pOffset += 4;
                return 0;
            }
            if (m_pInputBuffer[*pOffset + 2] == '2' &&
                m_pInputBuffer[*pOffset + 3] == 'e') {
                *pOffset += 4;
                return StepExecution(0);
            }
            if (m_pInputBuffer[*pOffset + 2] == '3' &&
                m_pInputBuffer[*pOffset + 3] == 'e') {
                *pOffset += 4;
                return StepExecution(1);
            }
        }
    }

    *pOffset = 0x1000;
    return 1;
}
