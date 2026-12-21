// SRCI Robot Library - C++ client: MC_UnitMeasurementFB (ST source: POUs/Additional/MC_UnitMeasurement/MC_UnitMeasurementFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseEnableFB.hpp"

namespace srci {

// Measure the length of objects in the cartesian space, execution time for specified section of a job or signal output time of a specified signal
class MC_UnitMeasurementFB : public RobotLibraryBaseEnableFB {
public:
    MC_UnitMeasurementFB() { MC_UnitMeasurementFB::FB_init(false, false); }
    MC_UnitMeasurementFB(const MC_UnitMeasurementFB&) = delete;
    MC_UnitMeasurementFB& operator=(const MC_UnitMeasurementFB&) = delete;

    // VAR_INPUT
    // command results
    UnitMeasurementParCmd ParCmd;
    // VAR_OUTPUT
    // Command is transferred and confirmed by the RC
    BOOL CommandBuffered = false;
    // Receiving of input parameter values has been acknowledged by RC
    BOOL ParameterAccepted = false;
    // command results
    UnitMeasurementOutCmd OutCmd;
    // VAR
    // internal copy of command parameter
    UnitMeasurementParCmd _parCmd;
    // command data to send
    UnitMeasurementSendData _command;
    // response data received
    UnitMeasurementRecvData _response;
    // measurement number
    USINT _measurementNo = 0;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual BOOL CheckAddParameter(UDINT PayloadPtr);
    BOOL CheckFunctionSupported(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup) override;
    BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup) override;
    RobotLibraryCommandDataFB CreateCommandPayload(::srci::AxesGroup& AxesGroup) override;
    virtual void CreateCommandPayloadLog(::srci::AxesGroup& AxesGroup, DINT ParameterCnt);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    void OnApplyOutCmd(CmdMessageState State) override;
    DINT OnExecCancel(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecErrorClear(::srci::AxesGroup& AxesGroup) override;
    DINT OnExecRun(::srci::AxesGroup& AxesGroup) override;
    void OnUpdateStateFlags(CmdMessageState State) override;
    DINT ParseResponsePayload(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp) override;
    virtual void ParseResponsePayloadLog(RobotLibraryResponseDataFB ResponseData, const SystemTime& Timestamp, DINT ParameterCnt);
    DINT Reset() override;
};

}  // namespace srci
