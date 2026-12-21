// SRCI Robot Library - C++ client: ActiveCommandRegisterFB (ST source: POUs/_internal/ActiveCommandRegisterFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/ActiveCommandRegisterFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryBaseFB.hpp"
#include "srci/fb/_internal/Send/RobotLibraryCommandDataFB.hpp"
#include "srci/functions/Convert/Misc/ByteToFragmentAction.hpp"
#include "srci/functions/Convert/Misc/CombineBytesToUint.hpp"
#include "srci/functions/Convert/Misc/CombineHalfBytes.hpp"
#include "srci/functions/Convert/TO_STRING/CMD_MESSAGE_STATE_TO_STRING.hpp"
#include "srci/functions/Convert/TO_STRING/CMD_TYPE_TO_STRING.hpp"
#include "srci/functions/Swap/GetHalfeByteHi.hpp"
#include "srci/functions/Swap/GetHalfeByteLo.hpp"
#include "srci/functions/Swap/SwapUint.hpp"

namespace srci {

void ActiveCommandRegisterFB::operator()() {
    this->ManageRegister();

    this->UpdateExecutionOrderList();
}

UDINT ActiveCommandRegisterFB::AddCmd(RobotLibraryBaseFB* pCommandFB) {
    UDINT AddCmd = 0;
    // internal index for loops
    DINT _regIdx = 0;
    // internal command type
    CmdType _cmdType = CmdType::RobotTask;
    // log message
    AlarmMessage _messageLog = AlarmMessage();
    // flag for free register found
    BOOL _freeRegisterFound = false;
    // internal Acr error
    WORD _errorAcrEntry = static_cast<WORD>(RobotLibraryErrorIdEnum::ERR_NO_FREE_ACR_ENTRY);
    // a command with a parameter error of the block is not added
    if (pCommandFB != nullptr) {
        if ((pCommandFB->ErrorID == to_int(RobotLibraryErrorIdEnum::ERR_INVALID_PARAM_EXECUTION_MODE)) || (pCommandFB->ErrorID == to_int(RobotLibraryErrorIdEnum::ERR_PROCESSINGMODE_NOT_DEFINED))) {
            AddCmd = 0;
            return AddCmd;
        }
    }

    // calculate the used length of the ACR
    {
        const LINT end_1 = RegisterSize;
        for (_regIdx = 1; _regIdx <= end_1; ++_regIdx) {
            if (Register[_regIdx].State == ActiveCommandRegisterState::IS_FREE) {
                Register[_regIdx].State = ActiveCommandRegisterState::IS_PROCESSING;
                Register[_regIdx].UniqueID = convert<UINT>(_regIdx);
                Register[_regIdx].pCommandFB = pCommandFB;

                // check pointer to command FB
                if (Register[_regIdx].pCommandFB != nullptr) {
                    Register[_regIdx].Command[RobotLibraryConstants::ACTIVE_CMD].Timestamp = SystemTime;

                    Register[_regIdx].Command[RobotLibraryConstants::ACTIVE_CMD].Payload = pCommandFB->CommandData.Payload;
                    Register[_regIdx].Command[RobotLibraryConstants::ACTIVE_CMD].PayloadLen = pCommandFB->CommandData.PayloadLen;
                    Register[_regIdx].Command[RobotLibraryConstants::ACTIVE_CMD].PayLoadPtr = 0;
                    Register[_regIdx].Command[RobotLibraryConstants::ACTIVE_CMD].State = BufferStateCmd::CREATED;
                }

                // set flag for free register found
                _freeRegisterFound = true;

                // Increment Current used register counter
                CurrentAcrUsageCount = static_cast<DINT>(LINT(CurrentAcrUsageCount) + 1);

                // return Unique ID
                AddCmd = static_cast<UDINT>(Register[_regIdx].UniqueID);

                // Get CmdType from payload
                SysDepMemCpy(adr(&_cmdType), adr(&pCommandFB->CommandData.Payload), UDINT(sizeof(CmdType)));

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Added  Command-Payload of CmdType <{2}>", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(static_cast<CmdType>(SwapUint(static_cast<UINT>(_cmdType)))));
                break;
            }
        }
    }

    // Check a free register could be found ?
    if (!_freeRegisterFound) {
        // set error in Command FB
        if (pCommandFB != nullptr) {
            SysDepMemCpy(adr(&pCommandFB->ErrorID), adr(&_errorAcrEntry), 2);
        }

        // Create log entry
        this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::FATAL_ERROR, 0, "Not possible to add CMD <{1}> to ACR - NO FREE REGISTER FOUND ! -> STOPPING SRCI INTERFACE...", CMD_TYPE_TO_STRING(static_cast<CmdType>(SwapUint(static_cast<UINT>(_cmdType)))));
    }
    return AddCmd;
}

UDINT ActiveCommandRegisterFB::AddRsp(const TelegramRobToPlcFragment& Rsp) {
    UDINT AddRsp = 0;
    // internal index for loops
    DINT _Idx = 0;
    // internal registen index
    DINT _regIdx = 0;
    // internal command type
    CmdType _cmdType = CmdType::RobotTask;
    // internal FragmentAction
    FragmentAction _fragmentAction = FragmentAction();
    // internal command message state
    CmdMessageState _cmdMessageState = CmdMessageState::EMPTY;
    // internal flag for CmdID found
    BOOL _found = false;
    {
        const LINT end_1 = RegisterSize;
        for (_regIdx = 1; _regIdx <= end_1; ++_regIdx) {
            if (Register[_regIdx].UniqueID == Rsp.Header.CmdID) {
                // CmdID was found in the ACR
                _found = true;
                // convert to fragment action
                _fragmentAction = ByteToFragmentAction(Rsp.Header.FragmentAction);

                // delete response
                if (_fragmentAction.Clear) {
                    SysDepMemSet(adr(&Register[_regIdx].Response[ACTIVE_CMD]), 0, UDINT(sizeof(AxesGroupAcyclicAcrEntryRspBuffer)));
                }

                // add payload to response
                {
                    const LINT end_2 = (Rsp.Header.PayloadPointer + Rsp.Header.PayloadLength) - 1;
                    for (_Idx = static_cast<DINT>(Rsp.Header.PayloadPointer); _Idx <= end_2; ++_Idx) {
                        Register[_regIdx].Response[ACTIVE_CMD].Timestamp = SystemTime;
                        Register[_regIdx].Response[ACTIVE_CMD].State = BufferStateRsp::RECEIVING;
                        Register[_regIdx].Response[ACTIVE_CMD].PayloadLen = static_cast<UDINT>(LINT(Register[_regIdx].Response[ACTIVE_CMD].PayloadLen) + 1);
                        Register[_regIdx].Response[ACTIVE_CMD].Payload[_Idx] = Rsp.Command.Payload[_Idx];
                    }
                }

                // Get current message state
                _cmdMessageState = static_cast<CmdMessageState>(GetHalfeByteLo(Register[_regIdx].Response[ACTIVE_CMD].Payload[0]));
                // Get command type from payload
                _cmdType = static_cast<CmdType>(CombineBytesToUint(Register[_regIdx].Command[ACTIVE_CMD].Payload[0], Register[_regIdx].Command[ACTIVE_CMD].Payload[1]));

                // Create log entry
                this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Added Response-Payload of CmdType <{2}> with State = {3}", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(_cmdType), CMD_MESSAGE_STATE_TO_STRING(_cmdMessageState));

                if (_fragmentAction.Complete) {
                    // set response state
                    Register[_regIdx].Response[ACTIVE_CMD].State = BufferStateRsp::RECEIVED;

                    // Check current message state and tag the register state as IS_FINAL, if needed
                    if (_cmdMessageState >= CmdMessageState::DONE) {
                        Register[_regIdx].State = ActiveCommandRegisterState::IS_FINAL;

                        // get command type from payload
                        _cmdType = static_cast<CmdType>(CombineBytesToUint(Register[_regIdx].Command[ACTIVE_CMD].Payload[0], Register[_regIdx].Command[ACTIVE_CMD].Payload[1]));

                        // Create log entry
                        this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Detected Response-Payload of CmdType <{2}> has reached final state <{3}>", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(_cmdType), CMD_MESSAGE_STATE_TO_STRING(_cmdMessageState));
                        // Exit the loop
                    }
                }

                // Check Response received complete ?
                if (Register[_regIdx].Response[ACTIVE_CMD].State == BufferStateRsp::RECEIVED) {
                    // update state
                    Register[_regIdx].Response[ACTIVE_CMD].State = BufferStateRsp::PROCESSED;
                    // callback CommandFB
                    Register[_regIdx].pCommandFB->CallBack(Register[_regIdx].Response[ACTIVE_CMD], SystemTime);
                }

                break;
            }
        }
    }

    // Check CmdID was found in the ACR ?
    if (!_found) {
        // Create log entry
        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::WARNING, 0, "ACR-ID [?]: Response-Payload of CmdID <{1}> with State = {2} received, but no matching ACR entry found", INT_TO_STRING(Rsp.Header.CmdID), CMD_MESSAGE_STATE_TO_STRING(_cmdMessageState));
    }
    return AddRsp;
}

BOOL ActiveCommandRegisterFB::FB_init(BOOL bInitRetains, BOOL bInCopyCode) {
    BOOL FB_init = false;
    set_MyType("ActiveCommandRegisterFB");
    return FB_init;
}

void ActiveCommandRegisterFB::ManageRegister() {
    // internal index
    DINT _regIdx = 0;
    // internal command type
    CmdType _cmdType = CmdType::RobotTask;
    // internal command message state
    CmdMessageState _cmdMessageState = CmdMessageState::EMPTY;
    {
        const LINT end_1 = RegisterSize;
        for (_regIdx = 1; _regIdx <= end_1; ++_regIdx) {
            // Check pointer to command FB is valid ?
            if (Register[_regIdx].pCommandFB != nullptr) {
                // Check apply Cmd parameter update ?
                if ((Register[_regIdx].Command[ACTIVE_CMD].State == BufferStateCmd::PROCESSED) && (Register[_regIdx].Command[BUFFER_CMD].State == BufferStateCmd::UPDATE_AVAILABLE)) {
                    Register[_regIdx].Command[ACTIVE_CMD] = Register[_regIdx].Command[BUFFER_CMD];
                    Register[_regIdx].Command[BUFFER_CMD] = EMPTY_CMD_ENTRY;

                    // get command type from payload
                    _cmdType = static_cast<CmdType>(CombineBytesToUint(Register[_regIdx].Command[ACTIVE_CMD].Payload[0], Register[_regIdx].Command[ACTIVE_CMD].Payload[1]));

                    // Create log entry
                    this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Moved BUFFER_CMD to ACTIVE_CMD, CmdType <{2}>", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(_cmdType));
                }

                // // Check Response received ?
                // IF ( Register[_regIdx].Response[ACTIVE_CMD].State = BufferStateRsp.RECEIVED)
                // THEN
                //   // update state
                //   Register[_regIdx].Response[ACTIVE_CMD].State := BufferStateRsp.PROCESSED;
                //   // callback CommandFB
                //   Register[_regIdx].pCommandFB^.CallBack(RspData := Register[_regIdx].Response[ACTIVE_CMD],TimeStamp := SystemTime);
                // END_IF
                // delete entries with State.IS_Final
                if (Register[_regIdx].State == ActiveCommandRegisterState::IS_FINAL) {
                    // get command type from payload
                    _cmdType = static_cast<CmdType>(CombineBytesToUint(Register[_regIdx].Command[ACTIVE_CMD].Payload[0], Register[_regIdx].Command[ACTIVE_CMD].Payload[1]));

                    // Get current message state
                    _cmdMessageState = static_cast<CmdMessageState>(GetHalfeByteLo(Register[_regIdx].Response[ACTIVE_CMD].Payload[0]));

                    // Create log entry
                    this->CreateLogMessagePara3(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Deleted ACR-Entry of CmdType <{2}> with State = {3}, because of Final-State was reached", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(_cmdType), CMD_MESSAGE_STATE_TO_STRING(_cmdMessageState));

                    // delete register entry
                    Register[_regIdx] = EMPTY_ACR_ENTRY;

                    // decrement current used register counter
                    CurrentAcrUsageCount = static_cast<DINT>(LINT(CurrentAcrUsageCount) - 1);
                }
            }
        }
    }

    // Calculate percent of register usage
    if (CurrentAcrUsageCount > 0) {
        CurrentAcrUsagePercent = (convert<REAL>(CurrentAcrUsageCount) / convert<REAL>(RegisterSize)) * 100.0F;
    } else {
        CurrentAcrUsagePercent = 0.0F;
    }

    // build rising edge for arc usage over 80%
    WarningAcrUsage.CLK = CurrentAcrUsagePercent > RobotLibraryParameter::ACR_USAGE_WARNING_LIMIT;
    WarningAcrUsage();

    if (WarningAcrUsage.Q) {
        // Create log entry
        this->CreateLogMessagePara4(SystemTime, MessageType::CMD, Severity::WARNING, 0, "ACR Register usage has reached the warning limit ({1}): {2}/{3} = {4}%", REAL_TO_STRING(RobotLibraryParameter::ACR_USAGE_WARNING_LIMIT), INT_TO_STRING(CurrentAcrUsageCount), INT_TO_STRING(RegisterSize), REAL_TO_STRING(CurrentAcrUsagePercent));
    }

    // active commands of the primary and the secondary sequence (RobotTask: 16#7051 / 16#8009)
    ActivePrimaryCmds = 0;
    ActiveSecondaryCmds = 0;
    {
        const LINT end_2 = RegisterSize;
        for (_seqIdx = 1; _seqIdx <= end_2; ++_seqIdx) {
            _seqState = static_cast<CmdMessageState>(GetHalfeByteLo(Register[_seqIdx].Response[ACTIVE_CMD].Payload[0]));
            if ((Register[_seqIdx].State == ActiveCommandRegisterState::IS_PROCESSING) && (_seqState == CmdMessageState::ACTIVE)) {
                _seqExecMode = static_cast<ExecutionMode>(GetHalfeByteLo(Register[_seqIdx].Command[ACTIVE_CMD].Payload[2]));
                if ((_seqExecMode == ExecutionMode::SEQUENCE_PRIMARY) || (_seqExecMode == ExecutionMode::SEQUENCE_ABORT_OTHERS_PRIMARY)) {
                    ActivePrimaryCmds = static_cast<DINT>(LINT(ActivePrimaryCmds) + 1);
                } else if ((_seqExecMode == ExecutionMode::SEQUENCE_SECONDARY) || (_seqExecMode == ExecutionMode::SEQUENCE_ABORT_OTHERS_SECONDARY)) {
                    ActiveSecondaryCmds = static_cast<DINT>(LINT(ActiveSecondaryCmds) + 1);
                }
            }
        }
    }
}

DINT ActiveCommandRegisterFB::OnOnlineChange(UDINT UniqueID, RobotLibraryBaseFB* pCommandFB) {
    DINT OnOnlineChange = 0;
    // internal index for loops
    DINT _regIdx = 0;
    OnOnlineChange = -1;

    // Check command FB pointer is valid ?
    if (pCommandFB != nullptr) {
        {
            const LINT end_1 = RegisterSize;
            for (_regIdx = 1; _regIdx <= end_1; ++_regIdx) {
                // check unique ID found ?
                if (Register[_regIdx].UniqueID == UniqueID) {
                    // update pointer to command FB
                    Register[_regIdx].pCommandFB = pCommandFB;
                    // Return result OK
                    OnOnlineChange = RobotLibraryConstants::OK;
                    break;
                }
            }
        }
    }
    return OnOnlineChange;
}

DINT ActiveCommandRegisterFB::RemoveCmd(UDINT UniqueID) {
    DINT RemoveCmd = 0;
    // internal index
    DINT _regIdx = 0;
    // internal command type
    CmdType _cmdType = CmdType::RobotTask;
    RemoveCmd = RobotLibraryConstants::HAS_ERROR;

    if (UniqueID == 0U) {
        UniqueID = UniqueID;
    }

    {
        const LINT end_1 = RegisterSize;
        for (_regIdx = 1; _regIdx <= end_1; ++_regIdx) {
            // check unique ID found and not yet sended ?
            if ((Register[_regIdx].UniqueID == UniqueID) && (Register[_regIdx].Command[ACTIVE_CMD].State < BufferStateCmd::UPDATE_AVAILABLE)) {
                // Get CmdType from payload
                SysDepMemCpy(adr(&_cmdType), adr(&Register[_regIdx].Command[ACTIVE_CMD].Payload), UDINT(sizeof(CmdType)));
                // delete register entry
                SysDepMemSet(adr(&Register[_regIdx]), 0, UDINT(sizeof(AxesGroupAcyclicAcrEntry)));
                // decrement current used register counter
                CurrentAcrUsageCount = static_cast<DINT>(LINT(CurrentAcrUsageCount) - 1);
                // Command successfull removed
                RemoveCmd = RobotLibraryConstants::OK;

                // Create log entry
                this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Removed CmdType <{2}>", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(static_cast<CmdType>(SwapUint(static_cast<UINT>(_cmdType)))));
                break;
            }
        }
    }
    return RemoveCmd;
}

void ActiveCommandRegisterFB::Reset() {
    // commands still processed end with 16#8617 'AxesGroup cleared during execution' (table 7-1),
    // given to the block like an error response of the RC (state ERROR, severity ERROR)
    {
        const LINT end_1 = RegisterSize;
        for (_clrIdx = 1; _clrIdx <= end_1; ++_clrIdx) {
            if ((Register[_clrIdx].State == ActiveCommandRegisterState::IS_PROCESSING) && (Register[_clrIdx].pCommandFB != nullptr)) {
                SysDepMemSet(adr(&_clrRsp), 0, UDINT(sizeof(AxesGroupAcyclicAcrEntryRspBuffer)));
                // ParSeq of the command, state ERROR (15)
                _clrRsp.Payload[0] = static_cast<BYTE>(CombineHalfBytes(GetHalfeByteHi(Register[_clrIdx].Command[ACTIVE_CMD].Payload[3]), 15));
                // severity ERROR (28), AlarmMessageCode 16#8617
                _clrRsp.Payload[1] = 28;
                _clrRsp.Payload[2] = 134;
                _clrRsp.Payload[3] = 23;
                _clrRsp.PayloadLen = 4;
                Register[_clrIdx].pCommandFB->CallBack(_clrRsp, SystemTime);
            }
        }
    }
    SysDepMemSet(adr(&Register), 0, UDINT(sizeof(ARRAY<1, RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, AxesGroupAcyclicAcrEntry>)));

    CurrentAcrUsageCount = 0;
    CurrentAcrUsagePercent = 0.0F;

    // Create log entry
    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR Registers has been reset and all entries deleted by Reset method call", "");
}

void ActiveCommandRegisterFB::UpdateExecutionOrderList() {
    // temporary Active Command Register entry
    AxesGroupAcyclicAcrEntry TmpRegisterEntry = AxesGroupAcyclicAcrEntry();
    // temporary index
    DINT TmpIndex = 0;
    // internal index
    DINT i = 0;
    // internal index
    DINT j = 0;
    // Reset temporary register
    SysDepMemSet(adr(&TmpRegister), 0, UDINT(sizeof(ARRAY<1, RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, AxesGroupAcyclicAcrEntry>)));
    // Reset Execution Order List
    SysDepMemSet(adr(&ExecutionOrderList), 0, UDINT(sizeof(ARRAY<1, RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX, DINT>)));
    // pre-set temporary register index
    j = 1;

    {
        const LINT end_1 = RegisterSize;
        for (i = 1; i <= end_1; ++i) {
            // add only entries which are not in status free and where datas must be processed
            if (((Register[i].State > ActiveCommandRegisterState::IS_FREE) && (Register[i].Command[ACTIVE_CMD].State != BufferStateCmd::EMPTY)) && (Register[i].Command[ACTIVE_CMD].State != BufferStateCmd::PROCESSED)) {
                // copy register entry
                TmpRegister[j] = Register[i];
                // store index of the entry from the ACR
                ExecutionOrderList[j] = i;
                // inc temporar register index
                j = static_cast<DINT>(LINT(j) + 1);
            }
        }
    }

    // Bubble Sort to sort the priorities from the active command register
    {
        const LINT end_2 = RegisterSize;
        for (i = 1; i <= end_2; ++i) {
            {
                const LINT end_3 = LINT(RegisterSize) - 1;
                for (j = 1; j <= end_3; ++j) {
                    // check list entry is not empty ?
                    if ((TmpRegister[i].State == ActiveCommandRegisterState::IS_FREE) || (TmpRegister[LINT(j) + 1].State == ActiveCommandRegisterState::IS_FREE)) {
                        break;
                    }

                    if ((TmpRegister[j].Command[ACTIVE_CMD].Payload[PRIORITY_IDX] & PRIORITY_BIT_MASK) > (TmpRegister[LINT(j) + 1].Command[ACTIVE_CMD].Payload[PRIORITY_IDX] & PRIORITY_BIT_MASK)) {
                        // swap position of register entry
                        TmpRegisterEntry = TmpRegister[j];
                        TmpRegister[j] = TmpRegister[LINT(j) + 1];
                        TmpRegister[LINT(j) + 1] = TmpRegisterEntry;

                        // swap position of index in the Execution Order List
                        TmpIndex = ExecutionOrderList[j];
                        ExecutionOrderList[j] = ExecutionOrderList[LINT(j) + 1];
                        ExecutionOrderList[LINT(j) + 1] = TmpIndex;
                    }
                }
            }
        }
    }

    // Bubble Sort to sort the Timestamp from the pre-sorted active command register
    {
        const LINT end_4 = RegisterSize;
        for (i = 1; i <= end_4; ++i) {
            {
                const LINT end_5 = LINT(RegisterSize) - 1;
                for (j = 1; j <= end_5; ++j) {
                    // check list entry is not empty ?
                    if ((TmpRegister[i].State == ActiveCommandRegisterState::IS_FREE) || (TmpRegister[LINT(j) + 1].State == ActiveCommandRegisterState::IS_FREE)) {
                        break;
                    }

                    // Priority is higher
                    // Date is greater
                    // Date is the same, but Time is greater
                    if (((TmpRegister[j].Command[ACTIVE_CMD].Payload[PRIORITY_IDX] & PRIORITY_BIT_MASK) >= (TmpRegister[LINT(j) + 1].Command[ACTIVE_CMD].Payload[PRIORITY_IDX] & PRIORITY_BIT_MASK)) && ((TmpRegister[j].Command[ACTIVE_CMD].Timestamp.SystemDate > TmpRegister[LINT(j) + 1].Command[ACTIVE_CMD].Timestamp.SystemDate) || ((TmpRegister[j].Command[ACTIVE_CMD].Timestamp.SystemDate == TmpRegister[LINT(j) + 1].Command[ACTIVE_CMD].Timestamp.SystemDate) && (TmpRegister[j].Command[ACTIVE_CMD].Timestamp.SystemTime_ > TmpRegister[LINT(j) + 1].Command[ACTIVE_CMD].Timestamp.SystemTime_)))) {
                        // swap position of register entry
                        TmpRegisterEntry = TmpRegister[j];
                        TmpRegister[j] = TmpRegister[LINT(j) + 1];
                        TmpRegister[LINT(j) + 1] = TmpRegisterEntry;

                        // swap position of index in the Execution Order List
                        TmpIndex = ExecutionOrderList[j];
                        ExecutionOrderList[j] = ExecutionOrderList[LINT(j) + 1];
                        ExecutionOrderList[LINT(j) + 1] = TmpIndex;
                    }
                }
            }
        }
    }
}

void ActiveCommandRegisterFB::set_NotifyParameterChanged(UDINT NotifyParameterChanged) {
    // internal register index
    DINT _regIdx = 0;
    // internal command type
    CmdType _cmdType = CmdType::RobotTask;
    {
        const LINT end_1 = RobotLibraryParameter::ACTIVE_CMD_REGISTER_ENTRIES_MAX;
        for (_regIdx = 1; _regIdx <= end_1; ++_regIdx) {
            // check unique ID found ?
            if (Register[_regIdx].UniqueID == NotifyParameterChanged) {
                // a parameter change before the command is sent (state CREATED) must not turn the new
                // command into a parameter update (it was never sent): the command keeps the parameters of the rising edge
                if (Register[_regIdx].Command[ACTIVE_CMD].State == BufferStateCmd::CREATED) {
                    // Create log entry
                    this->CreateLogMessagePara1(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Cmd-Parameter changed before the command was sent -> ignored", INT_TO_STRING(_regIdx));
                } else if ((Register[_regIdx].Command[ACTIVE_CMD].State != BufferStateCmd::SENDING) && (Register[_regIdx].Command[ACTIVE_CMD].State != BufferStateCmd::PROCESSED)) {
                    // Check pointer is valid ?
                    if (Register[_regIdx].pCommandFB != nullptr) {
                        // add to send register
                        Register[_regIdx].Command[ACTIVE_CMD].Timestamp = SystemTime;
                        Register[_regIdx].Command[ACTIVE_CMD].State = BufferStateCmd::UPDATE_AVAILABLE;
                        Register[_regIdx].Command[ACTIVE_CMD].Payload = Register[_regIdx].pCommandFB->CommandData.Payload;
                        Register[_regIdx].Command[ACTIVE_CMD].PayloadLen = Register[_regIdx].pCommandFB->CommandData.PayloadLen;

                        // get command type from payload
                        _cmdType = static_cast<CmdType>(CombineBytesToUint(Register[_regIdx].pCommandFB->CommandData.Payload[0], Register[_regIdx].pCommandFB->CommandData.Payload[1]));

                        // Create log entry
                        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Updated Cmd-Parameter of CmdType <{2}> -> written to ACTIVE_CMD Index", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(_cmdType));
                    }
                } else {
                    // Check pointer is valid ?
                    if (Register[_regIdx].pCommandFB != nullptr) {
                        // add to buffer register
                        Register[_regIdx].Command[BUFFER_CMD].Timestamp = SystemTime;
                        Register[_regIdx].Command[BUFFER_CMD].State = BufferStateCmd::UPDATE_AVAILABLE;
                        Register[_regIdx].Command[BUFFER_CMD].Payload = Register[_regIdx].pCommandFB->CommandData.Payload;
                        Register[_regIdx].Command[BUFFER_CMD].PayloadLen = Register[_regIdx].pCommandFB->CommandData.PayloadLen;

                        // get command type from payload
                        _cmdType = static_cast<CmdType>(CombineBytesToUint(Register[_regIdx].pCommandFB->CommandData.Payload[0], Register[_regIdx].pCommandFB->CommandData.Payload[1]));

                        // Create log entry
                        this->CreateLogMessagePara2(SystemTime, MessageType::CMD, Severity::INFO, 0, "ACR-ID [{1}]: Updated Cmd-Parameter of CmdType <{2}> -> written to BUFFER_CMD Index", INT_TO_STRING(_regIdx), CMD_TYPE_TO_STRING(_cmdType));
                    }
                }
            }
        }
    }
}

}  // namespace srci
