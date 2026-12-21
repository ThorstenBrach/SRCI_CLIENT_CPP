// SRCI Robot Library - C++ client: RobotLibrarySendDataBaseFB (ST source: POUs/_internal/Send/RobotLibrarySendDataBaseFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/Send/RobotLibrarySendDataBaseFB.hpp"
#include "srci/functions/Convert/Misc/CombineHalfBytes.hpp"
#include "srci/functions/Convert/Misc/TURN_TO_SIGN_MAGNITUDE.hpp"
#include "srci/functions/Swap/SwapDword.hpp"
#include "srci/functions/Swap/SwapIecDate.hpp"
#include "srci/functions/Swap/SwapIecTime.hpp"
#include "srci/functions/Swap/SwapInt.hpp"
#include "srci/functions/Swap/SwapReal.hpp"
#include "srci/functions/Swap/SwapUdint.hpp"
#include "srci/functions/Swap/SwapUint.hpp"

namespace srci {

void RobotLibrarySendDataBaseFB::operator()() {
}

UDINT RobotLibrarySendDataBaseFB::AddArmConfig(const ArmConfigParameter& Value) {
    UDINT AddArmConfig = 0;
    // temporary Byte
    BYTE _tmpByte = 0;
    _tmpByte = set_bit(_tmpByte, 0, Value.Shoulder == ArmConfigShoulder::BACK);
    _tmpByte = set_bit(_tmpByte, 1, Value.Elbow == ArmConfigElbow::DOWN);
    _tmpByte = set_bit(_tmpByte, 2, Value.Wrist == ArmConfigWrist::FLIP);

    this->AddByte(_tmpByte);
    this->AddByte(0);

    AddArmConfig = PayloadLen;
    return AddArmConfig;
}

UDINT RobotLibrarySendDataBaseFB::AddBool(BOOL Value) {
    UDINT AddBool = 0;
    // temporary byte
    BYTE _tmpByte = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddBool;
    }

    _tmpByte = set_bit(_tmpByte, 0, Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&_tmpByte), 1);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 1);
    // return payload len
    PayloadLen = PayloadPtr;
    AddBool = PayloadLen;
    return AddBool;
}

UDINT RobotLibrarySendDataBaseFB::AddByte(BYTE Value) {
    UDINT AddByte = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddByte;
    }

    Value = Value;
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 1);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 1);
    // return payload len
    PayloadLen = PayloadPtr;
    AddByte = PayloadLen;
    return AddByte;
}

UDINT RobotLibrarySendDataBaseFB::AddDataBlock(BYTE* pValue, UDINT Size) {
    UDINT AddDataBlock = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddDataBlock;
    }

    if ((pValue == nullptr) || (Size == 0U)) {
        return AddDataBlock;
    }

    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, pValue, Size);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + LINT(Size));
    // return payload len
    PayloadLen = PayloadPtr;
    AddDataBlock = PayloadLen;
    return AddDataBlock;
}

UDINT RobotLibrarySendDataBaseFB::AddDataEnableSync(const DataEnableSync& Value) {
    UDINT AddDataEnableSync = 0;
    DataEnableSync Value_copy = Value;
    // temporary Byte
    BYTE _tmpByte = 0;
    Value_copy = Value_copy;

    _tmpByte = set_bit(_tmpByte, 0, Value_copy.EnableSyncTool);
    _tmpByte = set_bit(_tmpByte, 1, Value_copy.EnableSyncFrame);
    _tmpByte = set_bit(_tmpByte, 2, Value_copy.EnableSyncLoad);
    _tmpByte = set_bit(_tmpByte, 3, Value_copy.EnableSyncWorkArea);
    _tmpByte = set_bit(_tmpByte, 4, Value_copy.EnableSyncSWLimits);
    _tmpByte = set_bit(_tmpByte, 5, Value_copy.EnableSyncDefaultDynamics);
    _tmpByte = set_bit(_tmpByte, 6, Value_copy.EnableSyncReferenceDynamics);

    this->AddByte(_tmpByte);

    AddDataEnableSync = PayloadLen;
    return AddDataEnableSync;
}

UDINT RobotLibrarySendDataBaseFB::AddDataInSync(const DataInSync& Value) {
    UDINT AddDataInSync = 0;
    DataInSync Value_copy = Value;
    // temporary Byte
    BYTE _tmpByte = 0;
    Value_copy = Value_copy;

    _tmpByte = set_bit(_tmpByte, 0, Value_copy.ToolsInSync);
    _tmpByte = set_bit(_tmpByte, 1, Value_copy.FramesInSync);
    _tmpByte = set_bit(_tmpByte, 2, Value_copy.LoadsInSync);
    _tmpByte = set_bit(_tmpByte, 3, Value_copy.WorkAreasInSync);
    _tmpByte = set_bit(_tmpByte, 4, Value_copy.SoftwareLimitsInSync);
    _tmpByte = set_bit(_tmpByte, 5, Value_copy.DefaultDynamicsInSync);
    _tmpByte = set_bit(_tmpByte, 6, Value_copy.ReferenceDynamicsInSync);
    _tmpByte = set_bit(_tmpByte, 7, false);

    this->AddByte(_tmpByte);

    AddDataInSync = PayloadLen;
    return AddDataInSync;
}

UDINT RobotLibrarySendDataBaseFB::AddDword(DWORD Value) {
    UDINT AddDword = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddDword;
    }

    // swap byte order
    Value = SwapDword(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 4);
    // inc data index
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 4);
    // return payload len
    PayloadLen = PayloadPtr;
    AddDword = PayloadLen;
    return AddDword;
}

UDINT RobotLibrarySendDataBaseFB::AddHalfBytes(BYTE HalfByteHi, BYTE HalfByteLo) {
    UDINT AddHalfBytes = 0;
    // internal value
    BYTE _value = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddHalfBytes;
    }

    _value = static_cast<BYTE>(CombineHalfBytes(HalfByteHi, HalfByteLo));
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&_value), 1);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 1);
    // return payload len
    PayloadLen = PayloadPtr;
    AddHalfBytes = PayloadLen;
    return AddHalfBytes;
}

UDINT RobotLibrarySendDataBaseFB::AddIecDate(UINT Value) {
    UDINT AddIecDate = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddIecDate;
    }

    Value = SwapIecDate(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 2);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 2);
    // return payload len
    PayloadLen = PayloadPtr;
    AddIecDate = PayloadLen;
    return AddIecDate;
}

UDINT RobotLibrarySendDataBaseFB::AddIecTime(TOD Value) {
    UDINT AddIecTime = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddIecTime;
    }

    Value = SwapIecTime(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 4);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 4);
    // return payload len
    PayloadLen = PayloadPtr;
    AddIecTime = PayloadLen;
    return AddIecTime;
}

UDINT RobotLibrarySendDataBaseFB::AddInt(INT Value) {
    UDINT AddInt = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddInt;
    }

    // swap byte order
    Value = SwapInt(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 2);
    // inc data index
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 2);
    // return payload len
    PayloadLen = PayloadPtr;
    AddInt = PayloadLen;
    return AddInt;
}

UDINT RobotLibrarySendDataBaseFB::AddReal(REAL Value) {
    UDINT AddReal = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddReal;
    }

    // swap byte order
    Value = SwapReal(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 4);
    // inc data index
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 4);
    // return payload len
    PayloadLen = PayloadPtr;
    AddReal = PayloadLen;
    return AddReal;
}

UDINT RobotLibrarySendDataBaseFB::AddSint(SINT Value) {
    UDINT AddSint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddSint;
    }

    Value = Value;
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 1);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 1);
    // return payload len
    PayloadLen = PayloadPtr;
    AddSint = PayloadLen;
    return AddSint;
}

UDINT RobotLibrarySendDataBaseFB::AddString(const STRING<255>& Value) {
    UDINT AddString = 0;
    STRING<255> Value_copy = Value;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddString;
    }

    if (LEN(Value_copy) == 0) {
        return AddString;
    }

    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value_copy), convert<UDINT>(LEN(Value_copy)));
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + LINT(convert<UDINT>(LEN(Value_copy))));
    // return payload len
    PayloadLen = PayloadPtr;
    AddString = PayloadLen;
    return AddString;
}

UDINT RobotLibrarySendDataBaseFB::AddTime(TOD Value) {
    UDINT AddTime = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddTime;
    }

    // swap byte order
    Value = SwapIecTime(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 4);
    // inc data index
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 4);
    // return payload len
    PayloadLen = PayloadPtr;
    AddTime = PayloadLen;
    return AddTime;
}

UDINT RobotLibrarySendDataBaseFB::AddTurnNumber(const TurnNumber& Value) {
    UDINT AddTurnNumber = 0;
    TurnNumber Value_copy = Value;
    // temporary Byte
    BYTE _tmpByte = 0;
    Value_copy = Value_copy;

    // sign + magnitude (spec 5.5.4.4)
    this->AddHalfBytes(TURN_TO_SIGN_MAGNITUDE(Value_copy.J2Turns, 3), TURN_TO_SIGN_MAGNITUDE(Value_copy.J1Turns, 3));
    this->AddHalfBytes(TURN_TO_SIGN_MAGNITUDE(Value_copy.J4Turns, 3), TURN_TO_SIGN_MAGNITUDE(Value_copy.J3Turns, 3));
    this->AddHalfBytes(TURN_TO_SIGN_MAGNITUDE(Value_copy.J6Turns, 3), TURN_TO_SIGN_MAGNITUDE(Value_copy.J5Turns, 3));
    this->AddByte(TURN_TO_SIGN_MAGNITUDE(Value_copy.E1Turns, 7));

    AddTurnNumber = PayloadLen;
    return AddTurnNumber;
}

UDINT RobotLibrarySendDataBaseFB::AddUdint(UDINT Value) {
    UDINT AddUdint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddUdint;
    }

    // swap byte order
    Value = SwapUdint(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 4);
    // inc data index
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 4);
    // return payload len
    PayloadLen = PayloadPtr;
    AddUdint = PayloadLen;
    return AddUdint;
}

UDINT RobotLibrarySendDataBaseFB::AddUint(UINT Value) {
    UDINT AddUint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddUint;
    }

    // swap byte order
    Value = SwapUint(Value);
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 2);
    // inc data index
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 2);
    // return payload len
    PayloadLen = PayloadPtr;
    AddUint = PayloadLen;
    return AddUint;
}

UDINT RobotLibrarySendDataBaseFB::AddUsint(USINT Value) {
    UDINT AddUsint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return AddUsint;
    }

    Value = Value;
    // copy data
    SysDepMemCpy(pPayload + PayloadPtr, adr(&Value), 1);
    // inc payload pointer
    PayloadPtr = static_cast<UDINT>(LINT(PayloadPtr) + 1);
    // return payload len
    PayloadLen = PayloadPtr;
    AddUsint = PayloadLen;
    return AddUsint;
}

void RobotLibrarySendDataBaseFB::Reset() {
    PayloadLen = 0;
    PayloadPtr = 0;
}

void RobotLibrarySendDataBaseFB::UpdatePointer() {
}

}  // namespace srci
