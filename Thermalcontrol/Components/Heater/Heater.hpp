// ======================================================================
// \title  Heater.hpp
// \author wesleymaa
// \brief  hpp file for Heater component implementation class
// ======================================================================

#ifndef Components_Heater_HPP
#define Components_Heater_HPP

#include "Thermalcontrol/Components/Heater/HeaterComponentAc.hpp"

namespace Components {

class Heater final : public HeaterComponentBase {
  public:
    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------
    Heater_ControlState control_state = Heater_ControlState::DISABLED;

    bool heater_state = false;

    F32 current_temp = 0;
    F32 lower_bound = 0;
    F32 upper_bound = 0;
    //! Construct Heater object
    Heater(const char* const compName  //!< The component name
    );

    //! Destroy Heater object
    ~Heater();

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for typed input ports
    // ----------------------------------------------------------------------

    //! Handler implementation for schedIn
    void schedIn_handler(FwIndexType portNum,  //!< The port number
                         U32 context           //!< The call order
                         ) override;

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for commands
    // ----------------------------------------------------------------------

    //! Handler implementation for command EnableAuto
    //!
    //! Command to enable autonomous control
    void EnableAuto_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                               U32 cmdSeq            //!< The command sequence number
                               ) override;

    //! Handler implementation for command DisableAuto
    //!
    //! Command to disable autonomous control
    void DisableAuto_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                U32 cmdSeq            //!< The command sequence number
                                ) override;

    //! Handler implementation for command SetBounds
    //!
    //! Command to set the temperature bounds
    void SetBounds_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                              U32 cmdSeq,           //!< The command sequence number
                              F32 lowerBound,
                              F32 upperBound) override;
};

}  // namespace Components

#endif
