// SRCI Robot Library - C++ client: ActiveCommandRegisterFB (ST source: POUs/_internal/ActiveCommandRegisterFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryLogFB.hpp"

namespace srci {

class ActiveCommandRegisterFB : public RobotLibraryLogFB {
public:
    ActiveCommandRegisterFB() { ActiveCommandRegisterFB::FB_init(false, false); }
    ActiveCommandRegisterFB(const ActiveCommandRegisterFB&) = delete;
    ActiveCommandRegisterFB& operator=(const ActiveCommandRegisterFB&) = delete;

    // VAR_INPUT
    // Active Command Register
    ARRAY<1, RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, AxesGroupAcyclicAcrEntry> Register;
    // System Time
    ::srci::SystemTime SystemTime;
    // usable size of the arc register
    DINT RegisterSize = RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX;
    // VAR_OUTPUT
    // Execution Order List
    ARRAY<1, RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, DINT> ExecutionOrderList;
    // Current amount of used registers
    DINT CurrentAcrUsageCount = 0;
    // Current percent of used registers
    REAL CurrentAcrUsagePercent = 0.0F;
    // VAR
    // temporarty Active Command Register
    ARRAY<1, RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, AxesGroupAcyclicAcrEntry> TmpRegister;
    // last used unique ID
    UINT LastUniqueID = 0;
    // Warning for ACR usage at 80%
    R_TRIG WarningAcrUsage;
    // VAR CONSTANT
    // Active command
    static constexpr UDINT ACTIVE_CMD = 1;
    // Buffered command
    static constexpr UDINT BUFFER_CMD = 2;
    // Empty ACR entry
    inline static const AxesGroupAcyclicAcrEntry EMPTY_ACR_ENTRY = [] { AxesGroupAcyclicAcrEntry v; v.State = ActiveCommandRegisterState::IS_FREE; return v; }();
    // Empty command entry
    inline static const AxesGroupAcyclicAcrEntryCmdBuffer EMPTY_CMD_ENTRY = [] { AxesGroupAcyclicAcrEntryCmdBuffer v; v.State = BufferStateCmd::EMPTY; return v; }();
    // constant for byte index of priority in payload
    static constexpr BYTE PRIORITY_IDX = 3;
    // bitmask to mask the priority out of the halfbyte
    static constexpr BYTE PRIORITY_BIT_MASK = 15;
    // VAR_OUTPUT
    // active commands of the primary sequence
    DINT ActivePrimaryCmds = 0;
    // active commands of the secondary sequence
    DINT ActiveSecondaryCmds = 0;
    // VAR
    // loop index for the active commands
    DINT _seqIdx = 0;
    // execution mode of the command of the entry
    ExecutionMode _seqExecMode = ExecutionMode::SEQUENCE_PRIMARY;
    // state of the response of the entry
    CmdMessageState _seqState = CmdMessageState::EMPTY;
    // loop index of the reset
    DINT _clrIdx = 0;
    // error response 16#8617 for the commands still processed at the reset
    AxesGroupAcyclicAcrEntryRspBuffer _clrRsp;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual UDINT AddCmd(RobotLibraryBaseFB* pCommandFB);
    virtual UDINT AddRsp(const TelegramRobToPlcFragment& Rsp);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    virtual void ManageRegister();
    virtual DINT OnOnlineChange(UDINT UniqueID, RobotLibraryBaseFB* pCommandFB);
    virtual DINT RemoveCmd(UDINT UniqueID);
    virtual void Reset();
    virtual void UpdateExecutionOrderList();
    virtual void set_NotifyParameterChanged(UDINT NotifyParameterChanged);
};

}  // namespace srci
