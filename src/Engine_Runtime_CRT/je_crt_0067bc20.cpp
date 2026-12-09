// Function: je_crt_0067bc20
// Address:  0x0067bc20 (989 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:26:43.840Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0067bc20
/*
 * Notes:
 * CSoundAPI::ShutdownEngine tears down all active audio streams, sound channels, and sound sources owned by the engine state struct m_pEngineData, freeing their heap buffers and clearing their CExoArrayList containers.
 * 
 * Key Parameters & Struct Offsets:
 * - this (CSoundAPI): m_nMode (+0x04, checked against -1 to determine full channel/buffer teardown vs partial release), m_pEngineData (+0x08, CSoundEngineData*), m_pSecondary (+0x0c, cleared to NULL on exit), m_bHasFlag (+0x20, gates clearing m_bFlag51).
 * - CSoundEngineData: m_nBufferSize (+0x24, uint32_t) and m_pBuffer (+0x28, shared scratch buffer), m_lstSources (+0x2c, CExoArrayList<CSoundSource*>), m_lstChannels (+0x38, CExoArrayList<CSoundChannel*>), m_lstStreams (+0x44, CExoArrayList<CSoundStream*>), m_bFlag50 (+0x50), m_bFlag51 (+0x51).
 * - CSoundChannel: m_pBuffer (+0x00, CSoundBuffer* with m_nDataSize at +0x14, m_pData at +0x18, and non-trivial destructor ~CSoundBuffer).
 * - CSoundSource: m_nDataSize (+0x14c) and m_pData (+0x150).
 * 
 * Algorithm & Side Effects:
 * - Sets TU-static g_bAudioShuttingDown = true while stopping every non-null stream in m_lstStreams and channel in m_lstChannels via StopSoundItem, then clears m_bFlag50, g_bAudioShuttingDown, and (if m_bHasFlag) m_bFlag51.
 * - Caches m_lstChannels.m_nNum before freeing m_pBuffer (when m_nBufferSize > 0 && m_pBuffer != 0).
 * - Iterates channels to free each CSoundBuffer's m_pData; when m_nMode == -1, also destroys and frees each CSoundBuffer, deletes each CSoundChannel entry, and calls m_lstChannels.Clear().
 * - Iterates sources (caching m_lstSources.m_nNum) to free each source's m_pData (when m_nDataSize != 0) and the CSoundSource itself, then calls m_lstSources.Clear(). Finally clears m_pSecondary if non-null.
 * 
 * Codegen Notes:
 * - Declaring g_bAudioShuttingDown as a file-static bool prevents MSVC from assuming it aliases m_pEngineData, keeping m_pEngineData in eax across the flag store and matching all 319 instructions and the exact scratch register phase across every bounds-checked CExoArrayList::operator[] (exobase.h line 0x72b) expansion.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;
static bool g_bAudioShuttingDown;

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    inline void Clear() {
        if (m_pElement) {
            delete[] m_pElement;
            m_pElement = 0;
            m_nArraySize = 0;
        }
        m_nNum = 0;
    }
};

class CSoundBuffer {
public:
    uint8_t m_pad00[0x14];
    int m_nDataSize;
    uint8_t* m_pData;

    ~CSoundBuffer();
};

struct CSoundChannel {
    CSoundBuffer* m_pBuffer;
};

struct CSoundSource {
    uint8_t m_pad00[0x14c];
    int m_nDataSize;
    uint8_t* m_pData;
};

struct CSoundStream {
    uint32_t m_nId;
};

struct CSoundEngineData {
    uint8_t m_pad00[0x24];
    uint32_t m_nBufferSize;
    uint8_t* m_pBuffer;
    CExoArrayList<CSoundSource*> m_lstSources;
    CExoArrayList<CSoundChannel*> m_lstChannels;
    CExoArrayList<CSoundStream*> m_lstStreams;
    uint8_t m_bFlag50;
    uint8_t m_bFlag51;
};

class CSoundAPI {
public:
    uint8_t m_pad00[0x4];
    int m_nMode;
    CSoundEngineData* m_pEngineData;
    void* m_pSecondary;
    uint8_t m_pad10[0x10];
    int m_bHasFlag;

    void StopSoundItem(void* pItem);
    void ShutdownEngine();
};

void CSoundAPI::ShutdownEngine() {
    if (m_pEngineData != 0) {
        g_bAudioShuttingDown = true;

        for (int i = 0; i < m_pEngineData->m_lstStreams.m_nNum; ++i) {
            if (m_pEngineData->m_lstStreams[i] != 0) {
                StopSoundItem(m_pEngineData->m_lstStreams[i]);
            }
        }

        for (int i = 0; i < m_pEngineData->m_lstChannels.m_nNum; ++i) {
            if (m_pEngineData->m_lstChannels[i] != 0) {
                StopSoundItem(m_pEngineData->m_lstChannels[i]);
            }
        }

        m_pEngineData->m_bFlag50 = 0;
        g_bAudioShuttingDown = false;

        if (m_bHasFlag != 0) {
            m_pEngineData->m_bFlag51 = 0;
        }

        int nChannelCount = m_pEngineData->m_lstChannels.m_nNum;
        if (m_pEngineData->m_nBufferSize > 0 && m_pEngineData->m_pBuffer != 0) {
            delete[] m_pEngineData->m_pBuffer;
            m_pEngineData->m_nBufferSize = 0;
            m_pEngineData->m_pBuffer = 0;
        }

        for (int i = 0; i < nChannelCount; ++i) {
            CSoundChannel* pChan = m_pEngineData->m_lstChannels[i];
            if (pChan != 0 && pChan->m_pBuffer != 0) {
                if (pChan->m_pBuffer->m_nDataSize != 0) {
                    delete[] pChan->m_pBuffer->m_pData;
                    pChan->m_pBuffer->m_pData = 0;
                    pChan->m_pBuffer->m_nDataSize = 0;
                }
                if (m_nMode == -1) {
                    if (pChan->m_pBuffer != 0) {
                        delete pChan->m_pBuffer;
                        pChan->m_pBuffer = 0;
                    }
                }
            }
            if (m_nMode == -1) {
                if (m_pEngineData->m_lstChannels[i] != 0) {
                    delete m_pEngineData->m_lstChannels[i];
                    m_pEngineData->m_lstChannels[i] = 0;
                }
            }
        }

        if (m_nMode == -1) {
            m_pEngineData->m_lstChannels.Clear();
        }

        int nSourceCount = m_pEngineData->m_lstSources.m_nNum;
        for (int i = 0; i < nSourceCount; ++i) {
            CSoundSource* pSrc = m_pEngineData->m_lstSources[i];
            if (pSrc != 0 && pSrc->m_nDataSize != 0) {
                delete[] pSrc->m_pData;
                pSrc->m_pData = 0;
            }
            if (m_pEngineData->m_lstSources[i] != 0) {
                delete m_pEngineData->m_lstSources[i];
                m_pEngineData->m_lstSources[i] = 0;
            }
        }

        m_pEngineData->m_lstSources.Clear();
    }

    if (m_pSecondary != 0) {
        m_pSecondary = 0;
    }
}
