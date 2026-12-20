/*
 * aaw_compat.c - Fallback stubs for Win32 functions imported by Action Arcade Wrestling (UE4) that the shared runtime
 * does not implement. Registered as fallbacks, so a real implementation elsewhere always wins.
 * Fibers, Media Foundation and debug-symbol APIs are only stubbed; implement them if a boot log shows they are hit.
 */
#include "w64.h"
#include <pthread.h>
#include <string.h>

const char *w64_current_hostfn(void);

static void log_once(void)
{
    static const char *seen[512];
    static int n;
    static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
    const char *nm = w64_current_hostfn();
    int dup = 0;
    pthread_mutex_lock(&mu);
    for (int i = 0; i < n; i++) if (seen[i] == nm) { dup = 1; break; }
    if (!dup && n < 512) seen[n++] = nm;
    pthread_mutex_unlock(&mu);
    if (!dup) w64_log("[aaw] %s -> stub", nm);
}
static void aaw_zero(CPU *c) { log_once(); RET(0); }
static void aaw_efail(CPU *c) { log_once(); RET(0x80004005u); }  /* E_FAIL */

/* vcruntime140 internal: __vcrt_InitializeCriticalSectionEx(CRITICAL_SECTION*, spin, flags) -> TRUE */
static void aaw_vcrt_initcs(CPU *c) { if (A(0)) memset(AP(0), 0, 40); RET(1); }

static const w64_export_t aaw_stubs[] = {
    { "VCRUNTIME140.dll", "__vcrt_InitializeCriticalSectionEx", aaw_vcrt_initcs },
    { "kernel32.dll", "ReOpenFile", aaw_zero },
    { "kernel32.dll", "GetDateFormatEx", aaw_zero },
    { "kernel32.dll", "GetTimeFormatEx", aaw_zero },
    { "kernel32.dll", "GetCurrencyFormatEx", aaw_zero },
    { "kernel32.dll", "GetNumberFormatEx", aaw_zero },
    { "kernel32.dll", "ConvertThreadToFiber", aaw_zero },
    { "kernel32.dll", "ConvertThreadToFiberEx", aaw_zero },
    { "kernel32.dll", "ConvertFiberToThread", aaw_zero },
    { "kernel32.dll", "CreateFiber", aaw_zero },
    { "kernel32.dll", "DeleteFiber", aaw_zero },
    { "kernel32.dll", "SwitchToFiber", aaw_zero },
    { "kernel32.dll", "IsThreadAFiber", aaw_zero },
    { "dbghelp.dll", "SymRefreshModuleList", aaw_zero },
    { "dbghelp.dll", "SymGetModuleInfoW64", aaw_zero },
    { "dbghelp.dll", "SymInitializeW", aaw_zero },
    { "dbghelp.dll", "SymSetSearchPathW", aaw_zero },
    { "dbghelp.dll", "SymLoadModuleExW", aaw_zero },
    { "dbghelp.dll", "SymUnloadModule64", aaw_zero },
    { "setupapi.dll", "SetupDiOpenDevRegKey", aaw_zero },
    { "setupapi.dll", "SetupGetInfDriverStoreLocationW", aaw_zero },
    { "setupapi.dll", "SetupDiGetDevicePropertyW", aaw_zero },
    { "setupapi.dll", "CM_Get_Device_IDW", aaw_zero },
    { "setupapi.dll", "SetupDiGetClassDevsExW", aaw_zero },
    { "advapi32.dll", "AllocateLocallyUniqueId", aaw_zero },
    { "advapi32.dll", "RegDeleteKeyExW", aaw_zero },
    { "advapi32.dll", "CryptEnumProvidersW", aaw_zero },
    { "advapi32.dll", "CryptGetUserKey", aaw_zero },
    { "advapi32.dll", "EventActivityIdControl", aaw_zero },
    { "advapi32.dll", "EventSetInformation", aaw_zero },
    { "advapi32.dll", "EventWriteEx", aaw_zero },
    { "advapi32.dll", "EnumerateTraceGuidsEx", aaw_zero },
    { "advapi32.dll", "EventWriteString", aaw_zero },
    { "user32.dll", "CloseTouchInputHandle", aaw_zero },
    { "user32.dll", "GetTouchInputInfo", aaw_zero },
    { "user32.dll", "LoadCursorFromFileW", aaw_zero },
    { "imm32.dll", "ImmGetDescriptionW", aaw_zero },
    { "imm32.dll", "ImmGetIMEFileNameW", aaw_zero },
    { "crypt32.dll", "CertDuplicateCertificateContext", aaw_zero },
    { "crypt32.dll", "CertGetCertificateContextProperty", aaw_zero },
    { "normaliz.dll", "IdnToAscii", aaw_zero },
    { "comdlg32.dll", "ChooseFontW", aaw_zero },
    { "gdi32.dll", "CreateRoundRectRgn", aaw_zero },
    { "winhttp.dll", "WinHttpGetDefaultProxyConfiguration", aaw_zero },
    { "api-ms-win-crt-runtime-l1-1-0.dll", "_execute_onexit_table", aaw_zero },
    { "api-ms-win-crt-runtime-l1-1-0.dll", "_seh_filter_dll", aaw_zero },
    { "api-ms-win-crt-runtime-l1-1-0.dll", "_crt_at_quick_exit", aaw_zero },
    { "api-ms-win-crt-stdio-l1-1-0.dll", "_get_stream_buffer_pointers", aaw_zero },
    { "api-ms-win-crt-math-l1-1-0.dll", "_fdtest", aaw_zero },
    { "api-ms-win-crt-heap-l1-1-0.dll", "_callnewh", aaw_zero },
    { "vcruntime140.dll", "__std_type_info_destroy_list", aaw_zero },
    { "vcruntime140.dll", "__telemetry_main_invoke_trigger", aaw_zero },
    { "vcruntime140.dll", "__telemetry_main_return_trigger", aaw_zero },
    { "mfreadwrite.dll", "MFCreateSinkWriterFromURL", aaw_zero },
    { "shell32.dll", "SHCreateItemFromParsingName", aaw_efail },
    { "mf.dll", "MFCreateSampleGrabberSinkActivate", aaw_efail },
    { "mf.dll", "MFGetService", aaw_efail },
    { "mf.dll", "MFEnumDeviceSources", aaw_efail },
    { "mf.dll", "MFCreateDeviceSource", aaw_efail },
    { "mf.dll", "MFCreateAudioRendererActivate", aaw_efail },
    { "mf.dll", "MFCreateTopology", aaw_efail },
    { "mf.dll", "MFCreateTopologyNode", aaw_efail },
    { "mf.dll", "MFCreateMediaSession", aaw_efail },
    { "mfplat.dll", "MFPutWorkItem", aaw_efail },
    { "mfplat.dll", "MFPutWaitingWorkItem", aaw_efail },
    { "mfplat.dll", "MFCreateAsyncResult", aaw_efail },
    { "mfplat.dll", "MFInvokeCallback", aaw_efail },
    { "mfplat.dll", "MFCreateDXGIDeviceManager", aaw_efail },
    { "mfplat.dll", "MFCreateEventQueue", aaw_efail },
    { "mfplat.dll", "MFShutdown", aaw_efail },
    { "mfplat.dll", "MFCreateMediaType", aaw_efail },
    { "mfplat.dll", "MFCreateSourceResolver", aaw_efail },
    { "mfplat.dll", "MFCreateAlignedMemoryBuffer", aaw_efail },
    { "mfplat.dll", "MFCreateSample", aaw_efail },
    { "mfplat.dll", "MFCreateAttributes", aaw_efail },
    { "mfplat.dll", "MFStartup", aaw_efail },
    { 0 }
};

__attribute__((constructor)) static void aaw_compat_init(void) { w64_register_fallback(aaw_stubs); }
