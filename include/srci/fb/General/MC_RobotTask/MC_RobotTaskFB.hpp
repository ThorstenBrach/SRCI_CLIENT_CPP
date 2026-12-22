// SRCI Robot Library - C++ client: MC_RobotTaskFB (ST source: POUs/General/MC_RobotTask/MC_RobotTaskFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"
#include "srci/axes_group.hpp"
#include "srci/fb/Additional/MC_ExchangeConfiguration/MC_ExchangeConfigurationFB.hpp"
#include "srci/fb/Read/MC_ReadFrameData/MC_ReadFrameDataFB.hpp"
#include "srci/fb/Read/MC_ReadLoadData/MC_ReadLoadDataFB.hpp"
#include "srci/fb/Read/MC_ReadMessages/MC_ReadMessagesFB.hpp"
#include "srci/fb/Read/MC_ReadRobotData/MC_ReadRobotDataFB.hpp"
#include "srci/fb/Read/MC_ReadRobotDefaultDynamics/MC_ReadRobotDefaultDynamicsFB.hpp"
#include "srci/fb/Read/MC_ReadRobotReferenceDynamics/MC_ReadRobotReferenceDynamicsFB.hpp"
#include "srci/fb/Read/MC_ReadRobotSWLimits/MC_ReadRobotSWLimitsFB.hpp"
#include "srci/fb/Read/MC_ReadToolData/MC_ReadToolDataFB.hpp"
#include "srci/fb/WorkAreas/MC_ReadWorkArea/MC_ReadWorkAreaFB.hpp"
#include "srci/fb/WorkAreas/MC_WriteWorkArea/MC_WriteWorkAreaFB.hpp"
#include "srci/fb/Write/MC_WriteFrameData/MC_WriteFrameDataFB.hpp"
#include "srci/fb/Write/MC_WriteLoadData/MC_WriteLoadDataFB.hpp"
#include "srci/fb/Write/MC_WriteRobotDefaultDynamics/MC_WriteRobotDefaultDynamicsFB.hpp"
#include "srci/fb/Write/MC_WriteRobotReferenceDynamics/MC_WriteRobotReferenceDynamicsFB.hpp"
#include "srci/fb/Write/MC_WriteRobotSWLimits/MC_WriteRobotSWLimitsFB.hpp"
#include "srci/fb/Write/MC_WriteToolData/MC_WriteToolDataFB.hpp"
#include "srci/fb/_internal/BaseFBs/RobotLibraryLogFB.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryRecvDataFB.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataFB.hpp"

namespace srci {

// Handles multiple mechanisms required for operation of the interface. For maximal performance, this FB must be called after the function FB's, so that the data can be written to the fieldbus in the same cycle as the start of FB occours
class MC_RobotTaskFB : public RobotLibraryLogFB {
public:
    MC_RobotTaskFB() { MC_RobotTaskFB::FB_init(false, false); }
    MC_RobotTaskFB(const MC_RobotTaskFB&) = delete;
    MC_RobotTaskFB& operator=(const MC_RobotTaskFB&) = delete;
    /// Releases the telegram buffers: another RobotTask can use their addresses (otherwise 16#8008)
    ~MC_RobotTaskFB() override;

    // VAR_INPUT
    // Set TRUE (default) to initialize the interface
    BOOL Enable = false;
    // User defined robot name
    STRING<20> RobotName;
    // Current System Time
    ::srci::SystemTime SystemTime;
    // Online Change detected
    BOOL OnlineChange = false;
    // Axes Group ID -> is used to uniquely identify each RA on a per RC basis.
    // /
    // The IDs start with 0: an RC with only one RA uses ID 0.
    // spec V1.5.9 says 1 (one RA) and 1-15 (several RAs); this is an error of the spec
    // (confirmed by PI), the SDK uses 0 too.
    BYTE AxesGroupID = 0;
    // Configuration parameter
    RobotTaskParCfg ParCfg;
    // VAR_IN_OUT
    // Inputs of PLC for communication from RC
    ArrayRef<BYTE> RobotInData{};
    // Outputs of PLC for communication to RC
    ArrayRef<BYTE> RobotOutData{};
    // User data stored on the PLC according to Table 6-10
    ::srci::UserData* UserData = nullptr;
    // ToolData stored on PLC. For more information refer to 5.5.6.3
    ArrayRef<Tool> ToolData{};
    // LoadData stored on PLC.For more information refer to 5.5.6.4
    ArrayRef<Frame> FrameData{};
    // LoadData stored on PLC.For more information refer to 5.5.6.4
    ArrayRef<Load> LoadData{};
    // Work areas stored on PLC. For more information refer to 5.5.8
    ArrayRef<RobotWorkArea> WorkAreas{};
    // Software limits stored on PLC
    ::srci::SWLimits* SWLimits = nullptr;
    // Default dynamics stored on PLC. For more information refer to 5.5.7
    ::srci::DefaultDynamics* DefaultDynamics = nullptr;
    // Reference dynamics stored on PLC. For more information refer to 5.5.7
    ::srci::ReferenceDynamics* ReferenceDynamics = nullptr;
    // System log on PLC
    ARRAY<0, RobotLibraryParameter::SYSTEM_LOG_MAX, STRING<255>>* SystemLog{};
    // Message buffer on the PLC - For more information refer to 5.5.11
    ARRAY<0, RobotLibraryParameter::MESSAGE_LOG_MAX, AlarmMessage>* MessageLog{};
    // Robot assignment of function
    ::srci::AxesGroup* AxesGroup = nullptr;
    // VAR_OUTPUT
    // FB is being processed
    BOOL Busy = false;
    // Interface is initialized (RI state: "Initialized").
    // For more information on RI states refer to chapter 5.5.3.1.
    BOOL Initialized = false;
    // Server and client were successfully synchronized (RI state: "Synchronized").
    // For more information on the synchronization mechanism refer to chapter 5.6.7.
    BOOL Synchronized = false;
    // An error occurred
    BOOL Error = false;
    // ErrorID reported by RC for error identification according to Table 7-1
    WORD ErrorID = 0;
    RobotLibraryErrorIdEnum ErrorIdEnum = RobotLibraryErrorIdEnum::NO_ERROR;
    STRING<40> ErrorAddTxt;
    // WarningID for warning identification reported during execution of command according to Table 7-3
    WORD WarningID = 0;
    RobotLibraryWarningIdEnum WarningIdEnum = RobotLibraryWarningIdEnum::NO_WARNING;
    // InfoID for info identification reported during execution of command according to Table 7-5
    WORD InfoID = 0;
    RobotLibraryInfoIdEnum InfoIdEnum = RobotLibraryInfoIdEnum::NO_INFO;
    // VAR
    // internal copy of configuration parameter
    RobotTaskParCfg _parCfg;
    // internal ToolData for comparation to user ToolData
    ARRAY<0, RobotLibraryParameter::TOOL_MAX - 1, Tool> _toolData;
    // internal FrameData for comparation to user FrameData
    ARRAY<0, RobotLibraryParameter::FRAME_MAX - 1, Frame> _frameData;
    // internal LoadData for comparation to user LoadData
    ARRAY<0, RobotLibraryParameter::LOAD_MAX - 1, Load> _loadData;
    // internal WorkAreas for comparation to user WorkAreas
    ARRAY<0, RobotLibraryParameter::WORK_AREAS_MAX - 1, RobotWorkArea> _workAreas;
    // internal Software limits for comparation to user Software limit
    ::srci::SWLimits _swLimits;
    // internal default dynamics for comparation to user default dynamics
    ::srci::DefaultDynamics _defaultDynamics;
    // internal reference dynamics for comparation to user reference dynamics
    ::srci::ReferenceDynamics _referenceDynamics;
    // FB for exchange configuration
    MC_ExchangeConfigurationFB _exchangeConfiguration;
    // FB for read robot data
    MC_ReadRobotDataFB _readRobotData;
    // FB for read messaged
    MC_ReadMessagesFB _readMessages;
    // FB for read tool data
    MC_ReadToolDataFB _readToolData;
    // FB for read frame data
    MC_ReadFrameDataFB _readFrameData;
    // FB for read load data
    MC_ReadLoadDataFB _readLoadData;
    // FB for read work area
    MC_ReadWorkAreaFB _readWorkArea;
    // FB for read robot software limits
    MC_ReadRobotSWLimitsFB _readRobotSWLimits;
    // FB for read robot default dynamics
    MC_ReadRobotDefaultDynamicsFB _readRobotDefaultDynamics;
    // FB for read robot reference dynamics
    MC_ReadRobotReferenceDynamicsFB _readRobotReferenceDynamics;
    // FB for write tool data
    MC_WriteToolDataFB _writeToolData;
    // FB for write frame data
    MC_WriteFrameDataFB _writeFrameData;
    // FB for write load data
    MC_WriteLoadDataFB _writeLoadData;
    // FB for write work area
    MC_WriteWorkAreaFB _writeWorkArea;
    // FB for write robot software limits
    MC_WriteRobotSWLimitsFB _writeRobotSWLimits;
    // FB for write robot default dynamics
    MC_WriteRobotDefaultDynamicsFB _writeRobotDefaultDynamics;
    // FB for write robot reference dynamics
    MC_WriteRobotReferenceDynamicsFB _writeRobotReferenceDynamics;
    // Send Buffer
    RobotLibrarySendDataFB SendData;
    // Recv Buffer
    RobotLibraryRecvDataFB RecvData;
    // Telegram
    ::srci::Telegram Telegram;
    // internal step counter for command
    DINT _stepCmd = 0;
    // internal timer for command
    TON _timerCmd;
    // internal timeout for command
    TIME _timeoutCmd = 5000;
    // internal step counter for synchronisation of frame data
    DINT _stepSyncFrameData = 0;
    // internal timer for synchronisation of frame data
    TON _timerSyncFrameData;
    // internal timeout for synchronisation of frame data
    TIME _timeoutSyncFrameData = 5000;
    // internal index for frame data synchronisation
    USINT _syncIdxFrameData = 0;
    // internal index for maximal amount of frames data( MIN(PLC,RC) )
    DINT _syncIdxMaxFrameData = 0;
    // internal step counter for synchronisation of load data
    DINT _stepSyncLoadData = 0;
    // internal timer for synchronisation of load data
    TON _timerSyncLoadData;
    // internal timeout for synchronisation of load data
    TIME _timeoutSyncLoadData = 5000;
    // internal index for load data synchronisation
    USINT _syncIdxLoadData = 0;
    // internal index for maximal amount of load data ( MIN(PLC,RC) )
    DINT _syncIdxMaxLoadData = 0;
    // internal step counter for synchronisation of tool data
    DINT _stepSyncToolData = 0;
    // internal timer for synchronisation of tool data
    TON _timerSyncToolData;
    // internal timeout for synchronisation of tool data
    TIME _timeoutSyncToolData = 5000;
    // internal index for tool data synchronisation
    USINT _syncIdxToolData = 0;
    // internal index for maximal amount of tool data ( MIN(PLC,RC) )
    DINT _syncIdxMaxToolData = 0;
    // internal step counter for synchronisation of work areas
    DINT _stepSyncWorkArea = 0;
    // internal timer for synchronisation of work areas
    TON _timerSyncWorkArea;
    // internal timeout for synchronisation of work areas
    TIME _timeoutSyncWorkArea = 5000;
    // internal index for WorkArea synchronisation
    USINT _syncIdxWorkArea = 0;
    // internal index for maximal amount of Work Area( MIN(PLC,RC) )
    DINT _syncIdxMaxWorkArea = 0;
    // internal step counter for synchronisation of software limits
    DINT _stepSyncSWLimits = 0;
    // internal timer for synchronisation of software limits
    TON _timerSyncSWLimits;
    // internal timeout for synchronisation of software limits
    TIME _timeoutSyncSWLimits = 5000;
    // internal step counter for synchronisation of default dynamics
    DINT _stepSyncDefaultDynamics = 0;
    // internal timer for synchronisation of default dynamics
    TON _timerSyncDefaultDynamics;
    // internal timeout for synchronisation of default dynamics
    TIME _timeoutSyncDefaultDynamics = 5000;
    // internal step counter for synchronisation of reference dynamics
    DINT _stepSyncReferenceDynamics = 0;
    // internal timer for synchronisation of reference dynamics
    TON _timerSyncReferenceDynamics;
    // internal timeout for synchronisation of reference dynamics
    TIME _timeoutSyncReferenceDynamics = 5000;
    // Rising edge for enable
    R_TRIG _enable_R;
    // Falling edge for enable
    F_TRIG _enable_F;
    // Flag that indicated the the connection is alive (data exchange)
    BOOL _aliveBit = false;
    // last lifesign counter value
    BYTE _aliveValue = 0;
    // timer for detecting alive state
    TON _aliveCheck;
    // rising edge for connection is alive
    R_TRIG _alive_R;
    // falling edge for connection is alive
    F_TRIG _alive_F;
    // last telegram state
    TelegramState _lastTelegramState = TelegramState::UNDEFINED;
    // last telegram control
    ControlHalfByte _lastTelegramControl = ControlHalfByte::NONE;
    // Lower array dimension of RobotInData
    DINT ROBOT_IN_DATA_MIN = 0;
    // Upper array dimension of RobotInData
    DINT ROBOT_IN_DATA_MAX = 0;
    // Size of RobotInData
    UDINT ROBOT_IN_DATA_SIZE = 0;
    // Lower array dimension of RobotOutData
    DINT ROBOT_OUT_DATA_MIN = 0;
    // Upper array dimension of RobotOutData
    DINT ROBOT_OUT_DATA_MAX = 0;
    // Size of RobotOutData
    UDINT ROBOT_OUT_DATA_SIZE = 0;
    // VAR CONSTANT
    static constexpr UDINT FRAGMENT_HEADER_SIZE = UDINT(sizeof(TelegramPlcToRobFragmentHeader));
    // Size of the comand header
    static constexpr UDINT COMMAND_HEADER_SIZE = UDINT(sizeof(TelegramPlcToRobCommandHeader));
    // Size of the footer
    static constexpr UDINT FOOTER_SIZE = 1;
    // Minimal payload size for telegram
    static constexpr UDINT MIN_PAYLOAD_SIZE = 1;
    // Active command
    static constexpr UDINT ACTIVE_CMD = 1;
    // Buffered command
    static constexpr UDINT BUFFER_CMD = 2;
    // Empty command entry
    inline static const AxesGroupAcyclicAcrEntryCmdBuffer EMPTY_CMD_ENTRY = [] { AxesGroupAcyclicAcrEntryCmdBuffer v; v.State = BufferStateCmd::EMPTY; return v; }();
    // bitmask to mask the LifeSign out of the halfbyte
    static constexpr BYTE LIFESIGN_BIT_MASK = 15;
    // Primary sequence
    static constexpr DINT PRIMARY_SEQUENCE = 0;
    // Secondary sequence
    static constexpr DINT SECONDARY_SEQUENCE = 1;
    // Empty Execution-Order-List entry
    static constexpr DINT EMPTY_EOL_ENTRY = 0;
    // VAR
    // telegram sequence that is handled/filled first (lower Seq/Ack number)
    DINT _seqSendFirst = 0;
    // loop counter over the telegram sequences in Seq order
    DINT _seqOrderIdx = 0;
    // distance of two Seq numbers
    DINT _seqDiff = 0;
    // next Seq number
    UINT _seqNext = 0;
    // telegram sequence timeout (4 x LifeSignTimeOut without new Seq number)
    TON _seqAckTimeout;
    // lifesign of header and footer differ -> frame is not processed
    BOOL _frameInvalid = false;
    // last error state of the RC during the initialization (reported at the init timeout)
    TelegramState _initErrorState = TelegramState::UNDEFINED;
    BYTE _turns = 0;
    BOOL _restartReset = false;
    // identification of this instance (1..n, assigned in FB_init, kept by an online change)
    UDINT _instanceId = 0;
    // VAR_STAT
    // number of RobotTask instances created (source of _instanceId)
    inline static UDINT _instanceCount = 0;
    // instance that uses the telegram buffers of the entry (0 = free entry)
    inline static ARRAY<1, 16, UDINT> _peripheryOwner = ARRAY<1, 16, UDINT>();
    // address of RobotInData of the entry
    inline static ARRAY<1, 16, BYTE*> _peripheryInAdr = ARRAY<1, 16, BYTE*>();
    // address of RobotOutData of the entry
    inline static ARRAY<1, 16, BYTE*> _peripheryOutAdr = ARRAY<1, 16, BYTE*>();
    // VAR CONSTANT
    // number of RobotTask instances whose telegram buffers are checked
    static constexpr DINT PERIPHERY_ENTRIES = 16;
    // VAR
    // value of the stop counter FastStop in the previous cycle
    BYTE _fastStopSent = 0;
    // stopping commands within this cycle
    BYTE _fastStopDelta = 0;
    // fatal error of the client, the RobotTask must be reinitialized (16#9001)
    BOOL _fatalError = false;
    BOOL _HandleAliveBit_First = true;
    TON _HandleInvalidFrames__invalidFrameCounterCheck_D;
    UDINT _HandleInvalidFrames__lastInvalidFrames = 0;
    BOOL _HandleLifeSign__first = true;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    virtual void AxesGroupFromTelegram(::srci::AxesGroup& AxesGroup);
    virtual void AxesGroupFromTelegramCyclic(::srci::AxesGroup& AxesGroup);
    virtual void AxesGroupFromTelegramCyclicOptional(::srci::AxesGroup& AxesGroup);
    virtual DINT AxesGroupToTelegram(::srci::AxesGroup& AxesGroup);
    virtual DINT AxesGroupToTelegramCyclic(::srci::AxesGroup& AxesGroup);
    virtual DINT AxesGroupToTelegramCyclicOptional(::srci::AxesGroup& AxesGroup);
    virtual DINT AxesGroupToTelegramFooter(::srci::AxesGroup& AxesGroup);
    virtual DINT AxesGroupToTelegramHeader(::srci::AxesGroup& AxesGroup);
    virtual DINT AxesGroupToTelegramLogging(::srci::AxesGroup& AxesGroup);
    virtual DINT AxesGroupToTelegramSequence(::srci::AxesGroup& AxesGroup);
    virtual UINT CalculateCyclicDataLength(::srci::AxesGroup& AxesGroup, ComDirection Direction);
    virtual UINT CalculateSequencePayloadMax(::srci::AxesGroup& AxesGroup, ComDirection Direction, SequenceFlag Sequence);
    virtual UINT CalculateSequencePayloadStartAdr(::srci::AxesGroup& AxesGroup, ComDirection Direction, SequenceFlag Sequence);
    virtual UINT CalculateTelegramLengthPlcToRob(::srci::AxesGroup& AxesGroup);
    // checks that the AxesGroup and the telegram buffers are not used by another RobotTask (table 7-1: 16#8007 ERR_AXESGROUP_INVALID, 16#8008 ERR_PERIPHERY_INVALID) and registers them
    virtual BOOL CheckAssignmentValid(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotInData, ArrayRef<BYTE> RobotOutData);
    virtual BOOL CheckParameterChanged(::srci::AxesGroup& AxesGroup);
    virtual BOOL CheckParameterValid(::srci::AxesGroup& AxesGroup);
    virtual DINT CreateSendPayload(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotOutData);
    virtual DINT CreateSendPayloadCyclic(::srci::AxesGroup& AxesGroup);
    virtual DINT CreateSendPayloadCyclicOptional(::srci::AxesGroup& AxesGroup);
    virtual DINT CreateSendPayloadFooter(::srci::AxesGroup& AxesGroup);
    virtual DINT CreateSendPayloadHeader(::srci::AxesGroup& AxesGroup);
    virtual DINT CreateSendPayloadLogging(::srci::AxesGroup& AxesGroup);
    virtual DINT CreateSendPayloadSequence(::srci::AxesGroup& AxesGroup);
    BOOL FB_init(BOOL bInitRetains, BOOL bInCopyCode);
    virtual void HandleAliveBit(BYTE LifeSign);
    virtual void HandleAxesGroup(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData, ArrayRef<Frame> FrameData, ArrayRef<Load> LoadData, ArrayRef<RobotWorkArea> WorkAreas, ::srci::SWLimits& SWLimits, ::srci::DefaultDynamics& DefaultDynamics, ::srci::ReferenceDynamics& ReferenceDynamics);
    virtual void HandleAxesGroupAcyclic(::srci::AxesGroup& AxesGroup);
    virtual void HandleAxesGroupCyclic(::srci::AxesGroup& AxesGroup);
    virtual void HandleAxesGroupCyclicOptional(::srci::AxesGroup& AxesGroup);
    virtual void HandleAxesGroupMessageLog(::srci::AxesGroup& AxesGroup);
    virtual void HandleAxesGroupParameter(::srci::AxesGroup& AxesGroup);
    virtual void HandleAxesGroupState(::srci::AxesGroup& AxesGroup);
    virtual void HandleAxesGroupSystemData(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData, ArrayRef<Frame> FrameData, ArrayRef<Load> LoadData, ArrayRef<RobotWorkArea> WorkAreas, ::srci::SWLimits& SWLimits, ::srci::DefaultDynamics& DefaultDynamics, ::srci::ReferenceDynamics& ReferenceDynamics);
    virtual void HandleInvalidFrames(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotInData);
    virtual void HandleLifeSign(::srci::AxesGroup& AxesGroup);
    virtual void HandleLogMessagesAck(::srci::AxesGroup& AxesGroup);
    virtual void HandleSeqAck(::srci::AxesGroup& AxesGroup);
    virtual void HandleSync(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData, ArrayRef<Frame> FrameData, ArrayRef<Load> LoadData, ArrayRef<RobotWorkArea> WorkAreas, ::srci::SWLimits& SWLimits, ::srci::DefaultDynamics& DefaultDynamics, ::srci::ReferenceDynamics& ReferenceDynamics);
    virtual void HandleSyncFrameData(::srci::AxesGroup& AxesGroup, ArrayRef<Frame> FrameData);
    virtual void HandleSyncLoadData(::srci::AxesGroup& AxesGroup, ArrayRef<Load> LoadData);
    virtual void HandleSyncRobotDefaultDynamics(::srci::AxesGroup& AxesGroup, ::srci::DefaultDynamics& DefaultDynamics);
    virtual void HandleSyncRobotReferenceDynamics(::srci::AxesGroup& AxesGroup, ::srci::ReferenceDynamics& ReferenceDynamics);
    virtual void HandleSyncRobotSWLimits(::srci::AxesGroup& AxesGroup, ::srci::SWLimits& SWLimits);
    virtual void HandleSyncToolData(::srci::AxesGroup& AxesGroup, ArrayRef<Tool> ToolData);
    virtual void HandleSyncWorkArea(::srci::AxesGroup& AxesGroup, ArrayRef<RobotWorkArea> WorkAreas);
    virtual void HandleTelegramStateCtrl();
    virtual void HandleUserData(::srci::AxesGroup& AxesGroup, ::srci::UserData& UserData);
    virtual void OnCall(::srci::AxesGroup& AxesGroup);
    virtual DINT OnExecRun(::srci::AxesGroup& AxesGroup);
    virtual void ParseRecvPayload(::srci::AxesGroup& AxesGroup, ArrayRef<BYTE> RobotInData);
    virtual void ParseRecvPayloadCyclic(::srci::AxesGroup& AxesGroup);
    virtual void ParseRecvPayloadCyclicOptional(::srci::AxesGroup& AxesGroup);
    virtual void ParseRecvPayloadFooter(::srci::AxesGroup& AxesGroup);
    virtual void ParseRecvPayloadHeader(::srci::AxesGroup& AxesGroup);
    virtual void ParseRecvPayloadLogging(::srci::AxesGroup& AxesGroup);
    virtual void ParseRecvPayloadSequence(::srci::AxesGroup& AxesGroup);
    virtual void Reset(::srci::AxesGroup& AxesGroup);
    virtual void SetError(WORD ErrorID, BOOL Overwrite);
    virtual void SetInfo(WORD InfoID, BOOL Overwrite);
    virtual void SetWarning(WORD WarningID, BOOL Overwrite);
    // TRUE when the synchronization modes of a data set are defined (during the start-up NO_SYNCHRONIZATION .. SERVER_TO_CLIENT, after the start-up also AUTOMATIC)
    virtual BOOL SyncModesValid(SyncMode During, SyncMode After);
    virtual BOOL HasError();
    virtual BOOL HasInfo();
    virtual BOOL HasWarning();
};

}  // namespace srci
