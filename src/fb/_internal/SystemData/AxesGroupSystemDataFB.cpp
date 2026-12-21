// SRCI Robot Library - C++ client: AxesGroupSystemDataFB (ST source: POUs/_internal/SystemData/AxesGroupSystemDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"
#include "srci/fb/_internal/SystemData/AxesGroupSystemDataFB.hpp"

namespace srci {

void AxesGroupSystemDataFB::operator()() {
}

DINT AxesGroupSystemDataFB::UpdateDefaultDynamics(const ::srci::DefaultDynamics& DynamicValues) {
    DINT UpdateDefaultDynamics = 0;
    // Check pointer is vaild ?
    if (!(DefaultDynamics != nullptr)) {
        return UpdateDefaultDynamics;
    }

    // Applay new values
    (*DefaultDynamics) = DynamicValues;
    return UpdateDefaultDynamics;
}

DINT AxesGroupSystemDataFB::UpdateFrameData(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT FrameNo, const FrameData& FrameData) {
    DINT UpdateFrameData = 0;
    // pointer to frame data
    Frame* pFrameData = nullptr;
    // Check pointer is vaild ?
    if (FrameDataPtr == nullptr) {
        return UpdateFrameData;
    }

    // Check Frame number is in range ?
    if ((FrameNo < LINT(FrameDataMin)) || (FrameNo > LINT(FrameDataMax))) {
        if (Caller != nullptr) {
            // set warning
            Caller->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SAVE_FRAME_FAILED), false);

            // Create log entry
            Caller->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::WARNING, static_cast<DWORD>(Caller->WarningID), "Save FrameData failed. Index {1} not available in user defined system data", INT_TO_STRING(FrameNo));
        }

        return UpdateFrameData;
    }

    // Calculate pointer address for the index of the FrameData Array
    pFrameData = ptr_cast<Frame>(reinterpret_cast<BYTE*>(FrameDataPtr) + ((FrameNo - LINT(convert<UDINT>(FrameDataMin))) * LINT(UDINT(sizeof(Frame)))));
    // copy frame data to Array index
    pFrameData->Available = true;
    pFrameData->Data = FrameData;
    return UpdateFrameData;
}

DINT AxesGroupSystemDataFB::UpdateLoadData(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT LoadNo, const LoadData& LoadData) {
    DINT UpdateLoadData = 0;
    // pointer to load data
    Load* pLoadData = nullptr;
    // Check pointer is vaild ?
    if (LoadDataPtr == nullptr) {
        return UpdateLoadData;
    }

    // Check Load number is in range ?
    if ((LoadNo < LINT(LoadDataMin)) || (LoadNo > LINT(LoadDataMax))) {
        if (Caller != nullptr) {
            // set warning
            Caller->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SAVE_LOAD_FAILED), false);

            // Create log entry
            Caller->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::WARNING, static_cast<DWORD>(Caller->WarningID), "Save LoadData failed. Index {1} not available in user defined system data", INT_TO_STRING(LoadNo));
        }

        return UpdateLoadData;
    }

    // Calculate pointer address for the index of the LoadData Array
    pLoadData = ptr_cast<Load>(reinterpret_cast<BYTE*>(LoadDataPtr) + ((LoadNo - LINT(convert<UDINT>(LoadDataMin))) * LINT(UDINT(sizeof(Load)))));
    // copy load data to Array index
    pLoadData->Available = true;
    pLoadData->Data = LoadData;
    return UpdateLoadData;
}

DINT AxesGroupSystemDataFB::UpdateReferenceDynamics(const ::srci::ReferenceDynamics& DynamicValues) {
    DINT UpdateReferenceDynamics = 0;
    // Check pointer is vaild ?
    if (!(ReferenceDynamics != nullptr)) {
        return UpdateReferenceDynamics;
    }

    // Applay new values
    (*ReferenceDynamics) = DynamicValues;
    return UpdateReferenceDynamics;
}

DINT AxesGroupSystemDataFB::UpdateSWLimits(const ::srci::SWLimits& LimitValues) {
    DINT UpdateSWLimits = 0;
    // Check pointer is vaild ?
    if (!(SWLimits != nullptr)) {
        return UpdateSWLimits;
    }

    // Applay new values
    (*SWLimits) = LimitValues;
    return UpdateSWLimits;
}

DINT AxesGroupSystemDataFB::UpdateToolData(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT ToolNo, const ToolData& ToolData) {
    DINT UpdateToolData = 0;
    // pointer to tool data
    Tool* pToolData = nullptr;
    // Check pointer is vaild ?
    if (ToolDataPtr == nullptr) {
        return UpdateToolData;
    }

    // Check Tool number is in range ?
    if ((ToolNo < LINT(ToolDataMin)) || (ToolNo > LINT(ToolDataMax))) {
        if (Caller != nullptr) {
            // set warning
            Caller->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SAVE_TOOL_FAILED), false);

            // Create log entry
            Caller->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::WARNING, static_cast<DWORD>(Caller->WarningID), "Save ToolData failed. Index {1} not available in user defined system data", INT_TO_STRING(ToolNo));
        }

        return UpdateToolData;
    }

    // copy the tool into the ToolData array (was commented out)
    // Calculate pointer address for the index of the ToolData Array
    pToolData = ptr_cast<Tool>(reinterpret_cast<BYTE*>(ToolDataPtr) + ((ToolNo - LINT(convert<UDINT>(ToolDataMin))) * LINT(UDINT(sizeof(Tool)))));
    // copy tool data to Array index
    pToolData->Available = true;
    pToolData->Data = ToolData;
    return UpdateToolData;
}

DINT AxesGroupSystemDataFB::UpdateWorAreas(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT WorkAreaNo, const RobotWorkAreaData& WorkAreaData) {
    DINT UpdateWorAreas = 0;
    // pointer to WorkArea
    RobotWorkArea* pWorkAreaData = nullptr;
    // Check pointer is vaild ?
    if (WorkAreasPtr == nullptr) {
        return UpdateWorAreas;
    }

    // Check WorkArea number is in range ?
    if ((WorkAreaNo < LINT(WorkAreasMin)) || (WorkAreaNo > LINT(WorkAreasMax))) {
        if (Caller != nullptr) {
            // set warning
            Caller->SetWarning(static_cast<WORD>(RobotLibraryWarningIdEnum::WARN_SAVE_WORKAREA_FAILED), false);

            // Create log entry
            Caller->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::WARNING, static_cast<DWORD>(Caller->WarningID), "Save WorkArea failed. Index {1} not available in user defined system data", INT_TO_STRING(WorkAreaNo));
        }

        return UpdateWorAreas;
    }

    // Calculate pointer address for the index of the WorkArea Array
    pWorkAreaData = ptr_cast<RobotWorkArea>(reinterpret_cast<BYTE*>(WorkAreasPtr) + ((WorkAreaNo - LINT(convert<UDINT>(WorkAreasMin))) * LINT(UDINT(sizeof(RobotWorkArea)))));
    // copy WorkArea to Array index
    pWorkAreaData->Available = true;
    pWorkAreaData->Data = WorkAreaData;
    return UpdateWorAreas;
}

}  // namespace srci
