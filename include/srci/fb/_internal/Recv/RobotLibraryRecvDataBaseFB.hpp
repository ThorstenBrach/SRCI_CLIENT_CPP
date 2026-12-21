// SRCI Robot Library - C++ client: RobotLibraryRecvDataBaseFB (ST source: POUs/_internal/Recv/RobotLibraryRecvDataBaseFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

class RobotLibraryRecvDataBaseFB : public FunctionBlock {
public:
    RobotLibraryRecvDataBaseFB() {}

    // VAR_INPUT
    // Payload length
    UDINT PayloadLen = 0;
    // Payload pointer
    DINT PayloadPtr = 0;
    // VAR
    // internal pointer to payload
    BYTE* pPayload = nullptr;
    // Size of the payload buffer, set in UpdatePointer
    UDINT _payloadSize = 0;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    // returns a ArmConfigParameter from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual ArmConfigParameter GetArmConfig();
    // returns a BOOL from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual BOOL GetBool();
    // returns a BYTE from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual BYTE GetByte();
    // returns a datablock from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual void GetDataBlock(BYTE* pData, UDINT Size, BOOL IsString);
    // returns a DataInSync from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual DataInSync GetDataInSync();
    // returns a DWORD from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual DWORD GetDword();
    // returns a FragmentAction from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual FragmentAction GetFragmentAction();
    // returns the 1st halfe BYTE from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual BYTE GetHalfeByte1(BOOL IncPayloadPtr);
    // returns the 1st halfe BYTE from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual BYTE GetHalfeByte2(BOOL IncPayloadPtr);
    // returns a IEC_Date from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual UINT GetIecDate();
    // returns a IEC_TIME from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual TOD GetIecTime();
    // returns a INT from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual INT GetInt();
    // returns a REAL from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual REAL GetReal();
    // returns a SINT from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual SINT GetSint();
    // returns a String from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual STRING<255> GetString(DINT Size);
    // returns a TrackingStatus from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual TrackingStatus GetTrackingStatus();
    // returns a TurnNumber from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual TurnNumber GetTurnNumbers();
    // returns a UDINT from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual UDINT GetUdint();
    // returns a UINT from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual UINT GetUint();
    // returns a USINT from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual USINT GetUsint();
    // returns a WORD from the payload buffer from the current payload pointer address and increase the payload pointer afterwards
    virtual WORD GetWord();
    // Resets the payload buffer, the payload pointer and the payload length
    virtual void Reset();
    virtual void UpdatePointer();
};

}  // namespace srci
