// SRCI Robot Library - C++ client: RobotLibrarySendDataBaseFB (ST source: POUs/_internal/Send/RobotLibrarySendDataBaseFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// Source: RobotLibrary.xml (sha256 48d72c2d68dcbbaa)
// SPDX-License-Identifier: MIT
#pragma once

#include "srci/constants.hpp"
#include "srci/fwd.hpp"
#include "srci/iec/rt.hpp"

namespace srci {

class RobotLibrarySendDataBaseFB : public FunctionBlock {
public:
    RobotLibrarySendDataBaseFB() {}

    // VAR_INPUT
    // Payload length
    UDINT PayloadLen = 0;
    // Payload pointer
    UDINT PayloadPtr = 0;
    // VAR
    // internal pointer to payload
    BYTE* pPayload = nullptr;

    /// Body of the function block, call it once per cycle
    void operator()() override;
    // Adds a ArmConfigParameter to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddArmConfig(const ArmConfigParameter& Value);
    // Adds a BOOL to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddBool(BOOL Value);
    // Adds a BYTE to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddByte(BYTE Value);
    // Adds a DataBlock to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddDataBlock(BYTE* pValue, UDINT Size);
    // Adds a DataInSync to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddDataEnableSync(const DataEnableSync& Value);
    // Adds a DataInSync to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddDataInSync(const DataInSync& Value);
    // Adds a DWORD to the payload buffer , increase the payload pointer and returns the payload lenght
    virtual UDINT AddDword(DWORD Value);
    // Adds two halfe BYTE to the payload buffer , increase the payload pointer and returns the payload lenght
    virtual UDINT AddHalfBytes(BYTE HalfByteHi, BYTE HalfByteLo);
    // Adds a IEC_DATE to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddIecDate(UINT Value);
    // Adds a IEC_TIME to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddIecTime(TOD Value);
    // Adds a INT to the payload buffer , increase the payload pointer and returns the payload lenght
    virtual UDINT AddInt(INT Value);
    // Adds a REAL to the payload buffer , increase the payload pointer and returns the payload lenght
    virtual UDINT AddReal(REAL Value);
    // Adds a SINT to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddSint(SINT Value);
    // Adds a String to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddString(const STRING<255>& Value);
    // Adds a TIME to the payload buffer , increase the payload pointer and returns the payload lenght
    virtual UDINT AddTime(TOD Value);
    // Adds a TurnNumber to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddTurnNumber(const TurnNumber& Value);
    // Adds a UDINT to the payload buffer , increase the payload pointer and returns the payload lenght
    virtual UDINT AddUdint(UDINT Value);
    // Adds a UINT to the payload buffer , increase the payload pointer and returns the payload lenght
    virtual UDINT AddUint(UINT Value);
    // Adds a USINT to the payload buffer, increase the payload pointer and returns the payload lenght
    virtual UDINT AddUsint(USINT Value);
    // Resets the payload buffer, the payload pointer and the payload length
    virtual void Reset();
    virtual void UpdatePointer();
};

}  // namespace srci
