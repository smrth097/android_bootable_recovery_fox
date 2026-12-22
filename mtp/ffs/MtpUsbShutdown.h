#pragma once

#include <android-base/properties.h>
#include <cerrno>

// DisconnectMtpGadget requests "none" before FunctionFS tears down the endpoints.
// A cable disconnect with MTP still configured is not a requested shutdown.
inline bool isRequestedMtpShutdown(int error) {
    return error == ESHUTDOWN &&
           android::base::GetBoolProperty("ro.recovery.mtp_ffs_sync", false) &&
           android::base::GetProperty("sys.usb.config", "") == "none";
}
