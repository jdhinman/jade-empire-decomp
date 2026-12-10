// Function: je_game_00693f50
// Address:  0x00693f50 (331 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:36:42.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693f50
/*
 * Notes:
 * CVirtualMachineStack::AddToTopOfStack (0x00693f50, 331 bytes) pushes a default-initialized typed slot onto the BioWare Aurora NWScript virtual machine stack, dynamically growing both the parallel data-node and type-tag buffers when capacity is reached.
 * 
 * Parameters:
 * - this (CVirtualMachineStack*, ecx): NWScript VM stack with m_nStackPointer (+0x00), m_nBasePointer (+0x04), m_nTotalSize (+0x08), m_pchStackTypes (+0x0C, uint8_t*), m_pStackNodes (+0x10, int32_t*), and m_pVMachine (+0x14, void*).
 * - nDataType (int32_t): NWScript stack type tag (3 = integer, 4 = float, 5 = string, 6 = object ID, 0x10..0x19 = engine-defined structure types).
 * 
 * Algorithm & Side Effects:
 * 1. If m_nStackPointer == m_nTotalSize, increments m_nTotalSize by 256 (0x100), allocates new parallel arrays via operator new [0x006b27aa], copies existing m_nStackPointer entries via memcpy when m_nStackPointer != 0, frees old buffers via operator delete [0x006b2306] if non-null, and swaps in the new pointers.
 * 2. Guards against negative m_nStackPointer (< 0), logging "VM_ERROR: Stack Pointer Is Already Less Than Zero\n" via g_pLogSystem->m_pLogFile [0x0076c588 + 0x08] / LogVMError [0x00654070] and returning.
 * 3. Writes (uint8_t)nDataType to m_pchStackTypes[m_nStackPointer] and initializes m_pStackNodes[m_nStackPointer] according to type: 0 for string (5), integer (3), and engine structures (0x10..0x19, which additionally require m_pVMachine != NULL or log "VM_ERROR: Undefined Virtual Machine Stack Callback\n" and abort); bit-punned 0.0f for float (4); and -1 (OBJECT_INVALID) for object ID (6). Increments m_nStackPointer on success, or logs "VM_ERROR:  Bad Offset On Stack Add Operation\n" for unknown tags.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 inlines both memcpy calls (rep movsd for 4-byte nodes; shr 2 / rep movsd + and 3 / rep movsb for 1-byte types), merges the type-3 and type-5 zero-init tails, shares the error-log tail between negative-SP and bad-type branches, and spills float fZero = 0.0f into the dead parameter slot [esp+0xC] when bit-cast via *(int32_t*)&fZero.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

void* __cdecl operator new(uint32_t nSize);
void __cdecl operator delete(void* pMem);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, uint32_t nSize);

struct CLogSystem {
    uint8_t m_pad00[0x08];
    void* m_pLogFile;
};

extern CLogSystem* g_pLogSystem;

void __cdecl LogVMError(void* pLogFile, const char* szFormat, ...);

class CVirtualMachineStack {
public:
    int32_t m_nStackPointer;
    int32_t m_nBasePointer;
    int32_t m_nTotalSize;
    uint8_t* m_pchStackTypes;
    int32_t* m_pStackNodes;
    void* m_pVMachine;

    void AddToTopOfStack(int32_t nDataType);
};

void CVirtualMachineStack::AddToTopOfStack(int32_t nDataType) {
    if (m_nStackPointer == m_nTotalSize) {
        m_nTotalSize += 256;
        int32_t* pNewNodes = new int32_t[m_nTotalSize];
        uint8_t* pNewTypes = new uint8_t[m_nTotalSize];

        if (m_nStackPointer != 0) {
            memcpy(pNewNodes, m_pStackNodes, m_nStackPointer * sizeof(int32_t));
            memcpy(pNewTypes, m_pchStackTypes, m_nStackPointer);
        }

        if (m_pchStackTypes) {
            delete[] m_pchStackTypes;
        }
        if (m_pStackNodes) {
            delete[] m_pStackNodes;
        }

        m_pStackNodes = pNewNodes;
        m_pchStackTypes = pNewTypes;
    }

    if (m_nStackPointer < 0) {
        LogVMError(g_pLogSystem->m_pLogFile, "VM_ERROR: Stack Pointer Is Already Less Than Zero\n");
        return;
    }

    m_pchStackTypes[m_nStackPointer] = (uint8_t)nDataType;

    if (nDataType == 5) {
        m_pStackNodes[m_nStackPointer] = 0;
        m_nStackPointer++;
    } else if (nDataType >= 0x10 && nDataType <= 0x19) {
        if (!m_pVMachine) {
            LogVMError(g_pLogSystem->m_pLogFile, "VM_ERROR: Undefined Virtual Machine Stack Callback\n");
            return;
        }
        m_pStackNodes[m_nStackPointer] = 0;
        m_nStackPointer++;
    } else if (nDataType == 3) {
        m_pStackNodes[m_nStackPointer] = 0;
        m_nStackPointer++;
    } else if (nDataType == 4) {
        float fZero = 0.0f;
        m_pStackNodes[m_nStackPointer] = *(int32_t*)&fZero;
        m_nStackPointer++;
    } else if (nDataType == 6) {
        m_pStackNodes[m_nStackPointer] = -1;
        m_nStackPointer++;
    } else {
        LogVMError(g_pLogSystem->m_pLogFile, "VM_ERROR:  Bad Offset On Stack Add Operation\n");
    }
}
