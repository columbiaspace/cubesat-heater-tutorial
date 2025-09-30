// ======================================================================
// \title  Heater.cpp
// \author wesleymaa
// \brief  cpp file for Heater component implementation class
// ======================================================================

#include "Thermalcontrol/Components/Heater/Heater.hpp"

namespace Components {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

Heater ::Heater(const char* const compName) : HeaterComponentBase(compName) {}

Heater ::~Heater() {}

// ----------------------------------------------------------------------
// Handler implementations for typed input ports
// ----------------------------------------------------------------------

void Heater ::schedIn_handler(FwIndexType portNum, U32 context) {
    if (this->control_state == Heater_ControlState::HEATING){
        if (this->current_temp > this->upper_bound){
            this->control_state = Heater_ControlState::IDLE;
            this->heater_state = false;
            this->tlmWrite_ControlState(this->control_state);
            this->log_ACTIVITY_LO_HeaterDeactivated();
        } else {
            this->current_temp += 1.0;
        }
        this->tlmWrite_CurrentTemp(this->current_temp);
    }else{
        if (this->current_temp < this->lower_bound){
            this->control_state = Heater_ControlState::HEATING;
            this->heater_state = true;
            this->tlmWrite_ControlState(this->control_state);
            this->log_ACTIVITY_LO_HeaterActivated();
        }else{
            this->current_temp -= 1.0;
        }
        this->tlmWrite_CurrentTemp(this->current_temp);
    }
}

// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------

void Heater ::EnableAuto_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if(this->control_state == Heater_ControlState::DISABLED){
        this->control_state = Heater_ControlState::IDLE;
        this->tlmWrite_ControlState(this->control_state);
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    }else{
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

void Heater ::DisableAuto_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if(this->control_state == Heater_ControlState::IDLE){
        this->control_state = Heater_ControlState::DISABLED;
        this->tlmWrite_ControlState(this->control_state);
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    }else if (this->control_state == Heater_ControlState::HEATING){
        this->control_state = Heater_ControlState::DISABLED;
        this->heater_state = false;
        this->tlmWrite_ControlState(this->control_state);
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    }else{
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

void Heater ::SetBounds_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, F32 lowerBound, F32 upperBound) {
    this->lower_bound = lowerBound;
    this->upper_bound = upperBound;
    this->tlmWrite_LowerBound(this->lower_bound);
    this->tlmWrite_UpperBound(this->upper_bound);
    this->log_COMMAND_BoundsChanged(this->lower_bound, this->upper_bound);
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}

}  // namespace Components
