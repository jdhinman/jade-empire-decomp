// Function: je_crt_0067def0
// Address:  0x0067def0 (389 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:26:48.000Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0067def0
/*
 * Notes:
 * LogDirectSoundError(long hr, const char* szFile, int nLine) formats and logs DirectSound HRESULT diagnostics in the audio subsystem. It switches on the signed 32-bit HRESULT hr across 22 DirectSound and COM status codes (DS_OK, DS_NO_VIRTUALIZATION, DSERR_ALLOCATED, DSERR_CONTROLUNAVAIL, DSERR_INVALIDPARAM, DSERR_INVALIDCALL, DSERR_GENERIC, DSERR_PRIOLEVELNEEDED, DSERR_OUTOFMEMORY, DSERR_BADFORMAT, E_NOTIMPL, DSERR_NODRIVER, DSERR_ALREADYINITIALIZED, DSERR_NOINTERFACE, DSERR_BUFFERLOST, DSERR_OTHERAPPHASPRIO, DSERR_UNINITIALIZED, DSERR_NOAGGREGATION, DSERR_ACCESSDENIED, DSERR_BUFFERTOOSMALL, DSERR_DS8_REQUIRED, and DSERR_OBJECTNOTFOUND). DS_NO_VIRTUALIZATION (0x0878000a) returns immediately without logging; E_NOTIMPL (0x80004001) and unknown codes map to "Unknown". All other cases log via DirectSoundLog("DS Error: [%s], line %d: %s (%08x)\r\n", szFile, nLine, szDesc, hr). MSVC 7.1 lowers the switch into a balanced binary decision tree combined with a 51-entry indirect byte-index jump table for the clustered 0x88780078..0x887800aa range.
 */

extern "C" void DirectSoundLog(const char* szFormat, ...);

void LogDirectSoundError(long hr, const char* szFile, int nLine) {
    const char* szDesc;
    switch (hr) {
    case (long)0x00000000:
        szDesc = "DS_OK: The method succeeded.";
        break;
    case (long)0x0878000a:
        return;
    case (long)0x8878000a:
        szDesc = "DSERR_ALLOCATED: The request failed because resources, such as a priority level, were already in use by another caller.";
        break;
    case (long)0x8878001e:
        szDesc = "DSERR_CONTROLUNAVAIL: The buffer control (volume, pan, and so on) requested by the caller is not available.";
        break;
    case (long)0x80070057:
        szDesc = "DSERR_INVALIDPARAM: An invalid parameter was passed to the returning function.";
        break;
    case (long)0x88780032:
        szDesc = "DSERR_INVALIDCALL: This function is not valid for the current state of this object.";
        break;
    case (long)0x80004005:
        szDesc = "DSERR_GENERIC: An undetermined error occurred inside the DirectSound subsystem.";
        break;
    case (long)0x88780046:
        szDesc = "DSERR_PRIOLEVELNEEDED: The caller does not have the priority level required for the function to succeed.";
        break;
    case (long)0x8007000e:
        szDesc = "DSERR_OUTOFMEMORY: The DirectSound subsystem could not allocate sufficient memory to complete the caller's request.";
        break;
    case (long)0x88780064:
        szDesc = "DSERR_BADFORMAT: The specified wave format is not supported.";
        break;
    case (long)0x80004001:
        szDesc = "Unknown";
        break;
    case (long)0x88780078:
        szDesc = "DSERR_NODRIVER: No sound driver is available for use, or the given GUID is not a valid DirectSound device ID.";
        break;
    case (long)0x88780082:
        szDesc = "DSERR_ALREADYINITIALIZED: The object is already initialized.";
        break;
    case (long)0x80004002:
        szDesc = "DSERR_NOINTERFACE: The requested COM interface is not available.";
        break;
    case (long)0x88780096:
        szDesc = "DSERR_BUFFERLOST: The buffer memory has been lost and must be restored.";
        break;
    case (long)0x887800a0:
        szDesc = "DSERR_OTHERAPPHASPRIO: Another application has a higher priority level, preventing this call from succeeding.";
        break;
    case (long)0x887800aa:
        szDesc = "DSERR_UNINITIALIZED: The IDirectSound8::Initialize method has not been called or has not been called successfully before other methods were called.";
        break;
    case (long)0x80040110:
        szDesc = "DSERR_NOAGGREGATION: The object does not support aggregation.";
        break;
    case (long)0x80070005:
        szDesc = "DSERR_ACCESSDENIED: The request failed because access was denied.";
        break;
    case (long)0x887800b4:
        szDesc = "DSERR_BUFFERTOOSMALL: The buffer size is not great enough to enable effects processing.";
        break;
    case (long)0x887800be:
        szDesc = "DSERR_DS8_REQUIRED: A DirectSound object of class CLSID_DirectSound8 or later is required for the requested functionality. For more information, see IDirectSound8.";
        break;
    case (long)0x88781161:
        szDesc = "DSERR_OBJECTNOTFOUND: The requested object was not found.";
        break;
    default:
        szDesc = "Unknown";
        break;
    }
    DirectSoundLog("DS Error: [%s], line %d: %s (%08x)\r\n", szFile, nLine, szDesc, hr);
}
