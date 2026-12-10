// Function: je_res_00661140
// Address:  0x00661140 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:01:19.413Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661140
/*
 * Notes:
 * Subsystem: Resource & Scripting / Resource Handle Teardown & Stream Unloading (Resource_Scripting.cpp).
 * Role: CResourceHandle::UnloadData() releases an Aurora resource handle's open stream object and heap-allocated payload buffer whenever the resource is loaded or has an active stream state, resetting all state flags cleanly.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CResourceHandle*.
 *   - +0x18: CResourceStream* m_pStream (stream object with CloseStream() at 0x65b7d0 and non-trivial destructor ~CResourceStream() at 0x65b670).
 *   - +0x20: int m_bDataLoaded (loaded status flag, cleared to 0 after teardown).
 *   - +0x2c: int m_nStreamState (stream activity state; when == 1, CloseStream() is called before deleting m_pStream).
 *   - +0x30: char* m_pBuffer (heap-allocated resource data buffer freed via operator delete[] at 0x6b2306).
 * 
 * Algorithm & Side Effects:
 * 1. If both m_bDataLoaded == 0 and m_nStreamState == 0, skips cleanup and returns 1.
 * 2. If m_nStreamState == 1, clears m_nStreamState = 0; if m_pStream != NULL, calls m_pStream->CloseStream(), deletes m_pStream (calling ~CResourceStream() + operator delete), and nulls m_pStream.
 * 3. Otherwise (m_nStreamState != 1), if m_pStream != NULL, deletes and nulls m_pStream directly without calling CloseStream().
 * 4. If m_pBuffer != NULL, frees it via delete[] and sets m_pBuffer = NULL, then clears m_bDataLoaded = 0 and returns 1.
 * 
 * Edge Cases & Modding Notes:
 * - Always returns 1 (success) and is idempotent across repeated unload calls.
 * - Compiler codegen: omitting the redundant inner null check before `delete m_pStream` in the `m_nStreamState == 1` branch produces MSVC 7.1's exact dual null-check branches (`je 0x661186` vs `je 0x661189`) sharing the destructor/delete tail across all 42 instructions.
 */

class CResourceStream {
public:
    void CloseStream();
    ~CResourceStream();
};

class CResourceHandle {
public:
    unsigned char m_pad00[0x18];
    CResourceStream* m_pStream;
    unsigned char m_pad1c[0x04];
    int m_bDataLoaded;
    unsigned char m_pad24[0x08];
    int m_nStreamState;
    char* m_pBuffer;

    int UnloadData();
};

int CResourceHandle::UnloadData() {
    if (m_bDataLoaded != 0 || m_nStreamState != 0) {
        if (m_nStreamState == 1) {
            m_nStreamState = 0;
            if (m_pStream != 0) {
                m_pStream->CloseStream();
                delete m_pStream;
                m_pStream = 0;
            }
        } else if (m_pStream != 0) {
            delete m_pStream;
            m_pStream = 0;
        }

        if (m_pBuffer != 0) {
            delete[] m_pBuffer;
            m_pBuffer = 0;
        }
        m_bDataLoaded = 0;
    }
    return 1;
}
