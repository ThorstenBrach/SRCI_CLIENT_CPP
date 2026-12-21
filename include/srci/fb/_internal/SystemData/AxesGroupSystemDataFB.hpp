// SRCI Robot Library - C++ client: AxesGroupSystemDataFB (ST source: POUs/_internal/SystemData/AxesGroupSystemDataFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

class AxesGroupSystemDataFB : public FunctionBlock {
public:
    AxesGroupSystemDataFB() {}
    AxesGroupSystemDataFB(const AxesGroupSystemDataFB&) = delete;
    AxesGroupSystemDataFB& operator=(const AxesGroupSystemDataFB&) = delete;

    // VAR_INPUT
    // Pointer to ToolData array
    Tool* ToolDataPtr = nullptr;
    // Lower dimension of ToolData array
    DINT ToolDataMin = 0;
    // Lower dimension of ToolData array
    DINT ToolDataMax = 0;
    // Amount of ToolData elements in array
    UDINT ToolDataCount = 0;
    // Pointer to LoadData array
    Load* LoadDataPtr = nullptr;
    // Lower dimension of LoadData array
    DINT LoadDataMin = 0;
    // Lower dimension of LoadData array
    DINT LoadDataMax = 0;
    // Amount of Load elements in array
    UDINT LoadDataCount = 0;
    // Pointer to FrameData array
    Frame* FrameDataPtr = nullptr;
    // Lower dimension of FrameData array
    DINT FrameDataMin = 0;
    // Lower dimension of FrameData array
    DINT FrameDataMax = 0;
    // Amount of FrameData elements in array
    UDINT FrameDataCount = 0;
    // Pointer to WorkAreas array
    RobotWorkArea* WorkAreasPtr = nullptr;
    // Lower dimension of WorkAreas array
    DINT WorkAreasMin = 0;
    // Lower dimension of WorkAreas array
    DINT WorkAreasMax = 0;
    // Amount of WorkAreas elements in array
    UDINT WorkAreasCount = 0;
    // Software limits stored on PLC
    ::srci::SWLimits* SWLimits = nullptr;
    // Default dynamics stored on PLC. For more information refer to 5.5.7
    ::srci::DefaultDynamics* DefaultDynamics = nullptr;
    // Reference dynamics stored on PLC. For more information refer to 5.5.7
    ::srci::ReferenceDynamics* ReferenceDynamics = nullptr;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual DINT UpdateDefaultDynamics(const ::srci::DefaultDynamics& DynamicValues);
    virtual DINT UpdateFrameData(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT FrameNo, const FrameData& FrameData);
    virtual DINT UpdateLoadData(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT LoadNo, const LoadData& LoadData);
    virtual DINT UpdateReferenceDynamics(const ::srci::ReferenceDynamics& DynamicValues);
    virtual DINT UpdateSWLimits(const ::srci::SWLimits& LimitValues);
    virtual DINT UpdateToolData(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT ToolNo, const ToolData& ToolData);
    virtual DINT UpdateWorAreas(RobotLibraryBaseFB* Caller, const SystemTime& SystemTime, USINT WorkAreaNo, const RobotWorkAreaData& WorkAreaData);
};

}  // namespace srci
