// SRCI Robot Library - C++ client: SyncModesToDataEnableSync (ST source: Functions/Convert/Misc/SyncModesToDataEnableSync.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/functions/Convert/Misc/SyncModesToDataEnableSync.hpp"

namespace srci {

DataEnableSync SyncModesToDataEnableSync(const SynchronizationModes& Value) {
    DataEnableSync SyncModesToDataEnableSync = DataEnableSync();
    SyncModesToDataEnableSync.EnableSyncTool = (Value.Tool[to_int(SyncTime::DURING_START_UP)] > SyncMode::NO_SYNCHRONIZATION) || (Value.Tool[to_int(SyncTime::AFTER_START_UP)] > SyncMode::NO_SYNCHRONIZATION);
    SyncModesToDataEnableSync.EnableSyncFrame = (Value.Frame[to_int(SyncTime::DURING_START_UP)] > SyncMode::NO_SYNCHRONIZATION) || (Value.Frame[to_int(SyncTime::AFTER_START_UP)] > SyncMode::NO_SYNCHRONIZATION);
    SyncModesToDataEnableSync.EnableSyncLoad = (Value.Load[to_int(SyncTime::DURING_START_UP)] > SyncMode::NO_SYNCHRONIZATION) || (Value.Load[to_int(SyncTime::AFTER_START_UP)] > SyncMode::NO_SYNCHRONIZATION);
    SyncModesToDataEnableSync.EnableSyncWorkArea = (Value.WorkAreas[to_int(SyncTime::DURING_START_UP)] > SyncMode::NO_SYNCHRONIZATION) || (Value.WorkAreas[to_int(SyncTime::AFTER_START_UP)] > SyncMode::NO_SYNCHRONIZATION);
    SyncModesToDataEnableSync.EnableSyncSWLimits = (Value.SWLimits[to_int(SyncTime::DURING_START_UP)] > SyncMode::NO_SYNCHRONIZATION) || (Value.SWLimits[to_int(SyncTime::AFTER_START_UP)] > SyncMode::NO_SYNCHRONIZATION);
    SyncModesToDataEnableSync.EnableSyncDefaultDynamics = (Value.DefaultDynamics[to_int(SyncTime::DURING_START_UP)] > SyncMode::NO_SYNCHRONIZATION) || (Value.DefaultDynamics[to_int(SyncTime::AFTER_START_UP)] > SyncMode::NO_SYNCHRONIZATION);
    SyncModesToDataEnableSync.EnableSyncReferenceDynamics = (Value.ReferenceDynamics[to_int(SyncTime::DURING_START_UP)] > SyncMode::NO_SYNCHRONIZATION) || (Value.ReferenceDynamics[to_int(SyncTime::AFTER_START_UP)] > SyncMode::NO_SYNCHRONIZATION);
    return SyncModesToDataEnableSync;
}

}  // namespace srci
