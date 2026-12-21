// SRCI Robot Library - C++ client: RobotLibraryRecvDataBaseFB (ST source: POUs/_internal/Recv/RobotLibraryRecvDataBaseFB.st)
// Generated from the PLC library by tools.st2cpp - DO NOT EDIT.
// SPDX-License-Identifier: MIT
#include "srci/axes_group.hpp"
#include "srci/fb/_internal/Recv/RobotLibraryRecvDataBaseFB.hpp"
#include "srci/functions/Convert/Misc/SIGN_MAGNITUDE_TO_TURN.hpp"
#include "srci/functions/Swap/SwapIecDate.hpp"
#include "srci/functions/Swap/SwapIecTime.hpp"
#include "srci/functions/Swap/SwapInt.hpp"
#include "srci/functions/Swap/SwapReal.hpp"
#include "srci/functions/Swap/SwapUdint.hpp"
#include "srci/functions/Swap/SwapUint.hpp"
#include "srci/functions/Swap/SwapWord.hpp"

namespace srci {

void RobotLibraryRecvDataBaseFB::operator()() {
}

ArmConfigParameter RobotLibraryRecvDataBaseFB::GetArmConfig() {
    ArmConfigParameter GetArmConfig = ArmConfigParameter();
    // temporary byte
    BYTE _tmpByte = 0;
    // get 1st Byte
    _tmpByte = this->GetByte();

    if (bit(_tmpByte, 0)) {
        GetArmConfig.Shoulder = ArmConfigShoulder::BACK;
    } else {
        GetArmConfig.Shoulder = ArmConfigShoulder::FRONT;
    }

    if (bit(_tmpByte, 1)) {
        GetArmConfig.Elbow = ArmConfigElbow::DOWN;
    } else {
        GetArmConfig.Elbow = ArmConfigElbow::UP;
    }

    if (bit(_tmpByte, 2)) {
        GetArmConfig.Wrist = ArmConfigWrist::FLIP;
    } else {
        GetArmConfig.Wrist = ArmConfigWrist::NON_FLIP;
    }

    // get 2nd byte to inc the PayloadPointer
    _tmpByte = this->GetByte();
    return GetArmConfig;
}

BOOL RobotLibraryRecvDataBaseFB::GetBool() {
    BOOL GetBool = false;
    // temporary byte
    BYTE _tmpByte = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetBool;
    }

    _tmpByte = this->GetByte();

    // copy data
    GetBool = bit(_tmpByte, 0);
    return GetBool;
}

BYTE RobotLibraryRecvDataBaseFB::GetByte() {
    BYTE GetByte = 0;
    // internal pointer to byte
    BYTE* _tmpPointer = nullptr;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetByte;
    }

    _tmpPointer = pPayload + convert<DWORD>(PayloadPtr);

    // copy data
    GetByte = (*_tmpPointer);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 1);
    return GetByte;
}

void RobotLibraryRecvDataBaseFB::GetDataBlock(BYTE* pData, UDINT Size, BOOL IsString) {
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return;
    }

    if (pData != nullptr) {
        if (IsString) {
            Size = static_cast<UDINT>(LINT(Size) - 1);
        }

        // copy data (only the bytes that are in the buffer, the rest is 0)
        SysDepMemSet(pData, 0, Size);
        if ((PayloadPtr >= 0) && (convert<UDINT>(PayloadPtr) < _payloadSize)) {
            SysDepMemCpy(pData, pPayload + convert<DWORD>(PayloadPtr), MIN<LINT>(Size, LINT(_payloadSize) - LINT(convert<UDINT>(PayloadPtr))));
        }

        // inc payload pointer
        PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + LINT(convert<DINT>(Size)));
    }
}

DataInSync RobotLibraryRecvDataBaseFB::GetDataInSync() {
    DataInSync GetDataInSync = DataInSync();
    // temporary byte
    BYTE _tmpByte = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetDataInSync;
    }

    // copy data
    _tmpByte = this->GetByte();

    GetDataInSync.ToolsInSync = bit(_tmpByte, 0);
    GetDataInSync.FramesInSync = bit(_tmpByte, 1);
    GetDataInSync.LoadsInSync = bit(_tmpByte, 2);
    GetDataInSync.WorkAreasInSync = bit(_tmpByte, 3);
    GetDataInSync.SoftwareLimitsInSync = bit(_tmpByte, 4);
    GetDataInSync.DefaultDynamicsInSync = bit(_tmpByte, 5);
    GetDataInSync.ReferenceDynamicsInSync = bit(_tmpByte, 6);
    return GetDataInSync;
}

DWORD RobotLibraryRecvDataBaseFB::GetDword() {
    DWORD GetDword = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetDword;
    }

    // copy data
    SysDepMemCpy(adr(&GetDword), pPayload + convert<DWORD>(PayloadPtr), 4);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 4);
    return GetDword;
}

FragmentAction RobotLibraryRecvDataBaseFB::GetFragmentAction() {
    FragmentAction GetFragmentAction = FragmentAction();
    // temporary byte
    BYTE _tmpByte = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetFragmentAction;
    }

    // copy data
    _tmpByte = this->GetByte();

    GetFragmentAction.Complete = bit(_tmpByte, 0);
    GetFragmentAction.Reset = bit(_tmpByte, 1);
    GetFragmentAction.Clear = bit(_tmpByte, 2);
    GetFragmentAction.BIT03 = bit(_tmpByte, 3);
    GetFragmentAction.BIT04 = bit(_tmpByte, 4);
    GetFragmentAction.BIT05 = bit(_tmpByte, 5);
    GetFragmentAction.BIT06 = bit(_tmpByte, 6);
    GetFragmentAction.BIT07 = bit(_tmpByte, 7);
    return GetFragmentAction;
}

BYTE RobotLibraryRecvDataBaseFB::GetHalfeByte1(BOOL IncPayloadPtr) {
    BYTE GetHalfeByte1 = 0;
    // temporary byte
    BYTE _tmpByte = 0;
    // internal pointer to byte
    BYTE* _tmpPointer = nullptr;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetHalfeByte1;
    }

    // set pointer
    _tmpPointer = pPayload + convert<DWORD>(PayloadPtr);
    // copy data
    _tmpByte = (*_tmpPointer);

    GetHalfeByte1 = set_bit(GetHalfeByte1, 0, bit(_tmpByte, 0));
    GetHalfeByte1 = set_bit(GetHalfeByte1, 1, bit(_tmpByte, 1));
    GetHalfeByte1 = set_bit(GetHalfeByte1, 2, bit(_tmpByte, 2));
    GetHalfeByte1 = set_bit(GetHalfeByte1, 3, bit(_tmpByte, 3));

    if (IncPayloadPtr) {
        // inc payload pointer
        PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 1);
    }
    return GetHalfeByte1;
}

BYTE RobotLibraryRecvDataBaseFB::GetHalfeByte2(BOOL IncPayloadPtr) {
    BYTE GetHalfeByte2 = 0;
    // temporary byte
    BYTE _tmpByte = 0;
    // internal pointer to byte
    BYTE* _tmpPointer = nullptr;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetHalfeByte2;
    }

    // set pointer
    _tmpPointer = pPayload + convert<DWORD>(PayloadPtr);
    // copy data
    _tmpByte = (*_tmpPointer);

    GetHalfeByte2 = set_bit(GetHalfeByte2, 0, bit(_tmpByte, 4));
    GetHalfeByte2 = set_bit(GetHalfeByte2, 1, bit(_tmpByte, 5));
    GetHalfeByte2 = set_bit(GetHalfeByte2, 2, bit(_tmpByte, 6));
    GetHalfeByte2 = set_bit(GetHalfeByte2, 3, bit(_tmpByte, 7));

    if (IncPayloadPtr) {
        // inc payload pointer
        PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 1);
    }
    return GetHalfeByte2;
}

UINT RobotLibraryRecvDataBaseFB::GetIecDate() {
    UINT GetIecDate = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetIecDate;
    }

    // copy data
    SysDepMemCpy(adr(&GetIecDate), pPayload + convert<DWORD>(PayloadPtr), 2);
    // swap byte order
    GetIecDate = SwapIecDate(GetIecDate);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 2);
    return GetIecDate;
}

TOD RobotLibraryRecvDataBaseFB::GetIecTime() {
    TOD GetIecTime = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetIecTime;
    }

    // copy data
    SysDepMemCpy(adr(&GetIecTime), pPayload + convert<DWORD>(PayloadPtr), 4);
    // swap byte order
    GetIecTime = SwapIecTime(GetIecTime);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 4);
    return GetIecTime;
}

INT RobotLibraryRecvDataBaseFB::GetInt() {
    INT GetInt = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetInt;
    }

    // copy data
    SysDepMemCpy(adr(&GetInt), pPayload + convert<DWORD>(PayloadPtr), 2);
    // swap byte order
    GetInt = SwapInt(GetInt);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 2);
    return GetInt;
}

REAL RobotLibraryRecvDataBaseFB::GetReal() {
    REAL GetReal = 0.0F;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetReal;
    }

    // copy data
    SysDepMemCpy(adr(&GetReal), pPayload + convert<DWORD>(PayloadPtr), 4);
    // swap byte order
    GetReal = SwapReal(GetReal);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 4);
    return GetReal;
}

SINT RobotLibraryRecvDataBaseFB::GetSint() {
    SINT GetSint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetSint;
    }

    // copy data
    SysDepMemCpy(adr(&GetSint), pPayload + convert<DWORD>(PayloadPtr), 1);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 1);
    return GetSint;
}

STRING<255> RobotLibraryRecvDataBaseFB::GetString(DINT Size) {
    STRING<255> GetString = STRING<255>();
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetString;
    }

    // copy data
    SysDepMemCpy(adr(&GetString), pPayload + convert<DWORD>(PayloadPtr), convert<UDINT>(Size));

    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + LINT(Size));
    return GetString;
}

TrackingStatus RobotLibraryRecvDataBaseFB::GetTrackingStatus() {
    TrackingStatus GetTrackingStatus = TrackingStatus();
    // temporary byte
    BYTE tmpByte = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetTrackingStatus;
    }

    // copy data
    tmpByte = this->GetByte();

    GetTrackingStatus.ConveyorTrackingEnabled = bit(tmpByte, 0);
    GetTrackingStatus.WaitingForSynchronization = bit(tmpByte, 1);
    GetTrackingStatus.Synchronizing = bit(tmpByte, 2);
    GetTrackingStatus.Synchronous = bit(tmpByte, 3);
    GetTrackingStatus.Desynchronizing = bit(tmpByte, 4);
    GetTrackingStatus.SyncOutZoneEntered = bit(tmpByte, 5);
    GetTrackingStatus.SyncOutZoneLeft = bit(tmpByte, 6);
    GetTrackingStatus.NotUsed = bit(tmpByte, 7);
    return GetTrackingStatus;
}

TurnNumber RobotLibraryRecvDataBaseFB::GetTurnNumbers() {
    TurnNumber GetTurnNumbers = TurnNumber();
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetTurnNumbers;
    }

    GetTurnNumbers.J1Turns = SIGN_MAGNITUDE_TO_TURN(this->GetHalfeByte1(false), 3);
    GetTurnNumbers.J2Turns = SIGN_MAGNITUDE_TO_TURN(this->GetHalfeByte2(true), 3);

    GetTurnNumbers.J3Turns = SIGN_MAGNITUDE_TO_TURN(this->GetHalfeByte1(false), 3);
    GetTurnNumbers.J4Turns = SIGN_MAGNITUDE_TO_TURN(this->GetHalfeByte2(true), 3);

    GetTurnNumbers.J5Turns = SIGN_MAGNITUDE_TO_TURN(this->GetHalfeByte1(false), 3);
    GetTurnNumbers.J6Turns = SIGN_MAGNITUDE_TO_TURN(this->GetHalfeByte2(true), 3);

    GetTurnNumbers.E1Turns = SIGN_MAGNITUDE_TO_TURN(this->GetByte(), 7);
    return GetTurnNumbers;
}

UDINT RobotLibraryRecvDataBaseFB::GetUdint() {
    UDINT GetUdint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetUdint;
    }

    // copy data
    SysDepMemCpy(adr(&GetUdint), pPayload + convert<DWORD>(PayloadPtr), 4);
    // swap byte order
    GetUdint = SwapUdint(GetUdint);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 4);
    return GetUdint;
}

UINT RobotLibraryRecvDataBaseFB::GetUint() {
    UINT GetUint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetUint;
    }

    // copy data
    SysDepMemCpy(adr(&GetUint), pPayload + convert<DWORD>(PayloadPtr), 2);
    // swap byte order
    GetUint = SwapUint(GetUint);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 2);
    return GetUint;
}

USINT RobotLibraryRecvDataBaseFB::GetUsint() {
    USINT GetUsint = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetUsint;
    }

    // copy data
    SysDepMemCpy(adr(&GetUsint), pPayload + convert<DWORD>(PayloadPtr), 1);
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 1);
    return GetUsint;
}

WORD RobotLibraryRecvDataBaseFB::GetWord() {
    WORD GetWord = 0;
    // update internal pointer
    this->UpdatePointer();

    // check pointer is valid ?
    if (pPayload == nullptr) {
        return GetWord;
    }

    // copy data
    SysDepMemCpy(adr(&GetWord), pPayload + convert<DWORD>(PayloadPtr), 2);
    // swap byte order
    GetWord = SwapWord(static_cast<UINT>(GetWord));
    // inc payload pointer
    PayloadPtr = static_cast<DINT>(LINT(PayloadPtr) + 2);
    return GetWord;
}

void RobotLibraryRecvDataBaseFB::Reset() {
    PayloadLen = 0;
    PayloadPtr = 0;
}

void RobotLibraryRecvDataBaseFB::UpdatePointer() {
}

}  // namespace srci
