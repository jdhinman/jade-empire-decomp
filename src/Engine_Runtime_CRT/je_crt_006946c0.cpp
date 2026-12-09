// Function: je_crt_006946c0
// Address:  0x006946c0 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:13:01.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006946c0
/*
 * Notes:
 * Clears and deallocates the NWScript virtual machine operand stack (`CVirtualMachineStack::ClearStack`, 0x006946c0), destroying any heap-allocated `CExoString` values and engine structure instances still on the stack before freeing the parallel type-tag and value arrays.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CVirtualMachineStack`.
 *   - `+0x00`: `int m_nStackPointer` (current stack depth).
 *   - `+0x04`: `int m_nBasePointer`.
 *   - `+0x08`: `int m_nTotalSize`.
 *   - `+0x0c`: `char* m_pTypes` (signed byte array of NWScript stack type tags: `5` = string, `16..25` = engine structures `0..9`).
 *   - `+0x10`: `void** m_pValues` (parallel 32-bit stack slot array).
 *   - `+0x14`: `CVirtualMachine* m_pVM`, holding `CVirtualMachineImplementer* m_pImplementer` at `+0x3b8` (`DestroyEngineStructure(int, void*)` at vtable `+0x18`).
 * 
 * Algorithm and side effects:
 * - If both `m_pTypes` and `m_pValues` are non-null, iterates backward from `m_nStackPointer - 1` down to `0`:
 *   - If `m_pTypes[i] == 5`, deletes `(CExoString*)m_pValues[i]` if non-null (`~CExoString` at 0x005a1a50 + `operator delete` at 0x006b2306).
 *   - Else if `m_pTypes[i]` is in `[16, 25]`, invokes `m_pVM->m_pImplementer->DestroyEngineStructure(nType - 16, m_pValues[i])`.
 *   - Clears `m_pValues[i] = 0`.
 * - Resets `m_nBasePointer`, `m_nStackPointer`, and `m_nTotalSize` to `0`, and frees and nulls `m_pTypes` and `m_pValues` via `delete[]`.
 * 
 * Compiler codegen notes:
 * - Declaring `m_pTypes` as signed `char*` produces signed `jl`/`jg` range checks and `movsx eax, al; sub eax, 0x10`. Zero is held in `ebp` across all checks and clears with zero local stack frame.
 */

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    ~CExoString();
};

struct CVirtualMachineImplementer {
    virtual void Destroy();
    virtual void Init();
    virtual void Shutdown();
    virtual void Reset();
    virtual void CreateEngineStructure();
    virtual void CopyEngineStructure();
    virtual void DestroyEngineStructure(int nStructType, void* pStruct);
};

struct CVirtualMachine {
    unsigned char m_pad00[0x3b8];
    CVirtualMachineImplementer* m_pImplementer;
};

class CVirtualMachineStack {
public:
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    char* m_pTypes;
    void** m_pValues;
    CVirtualMachine* m_pVM;

    void ClearStack();
};

void CVirtualMachineStack::ClearStack() {
    if (m_pTypes && m_pValues) {
        for (int i = m_nStackPointer - 1; i >= 0; --i) {
            char nType = m_pTypes[i];
            if (nType == 5) {
                CExoString* pStr = (CExoString*)m_pValues[i];
                if (pStr) {
                    delete pStr;
                }
            } else if (nType >= 16 && nType <= 25) {
                m_pVM->m_pImplementer->DestroyEngineStructure(nType - 16, m_pValues[i]);
            }
            m_pValues[i] = 0;
        }
    }

    m_nBasePointer = 0;
    m_nStackPointer = 0;
    m_nTotalSize = 0;
    if (m_pTypes) {
        delete[] m_pTypes;
        m_pTypes = 0;
    }
    if (m_pValues) {
        delete[] m_pValues;
        m_pValues = 0;
    }
}
