module Components {
    @ Monitors temperature and toggles a heater
    active component Heater {

        # One async command/port is required for active components
        # This should be overridden by the developers with a useful command/port

        @ Command to enable autonomous control
        async command EnableAuto()

        @ Command to disable autonomous control 
        async command DisableAuto()

        @ Command to set the temperature bounds
        async command SetBounds(lowerBound: F32, upperBound: F32)

        @ Event emitted when the temperature bounds are changed
        event BoundsChanged(lowerBound: F32, upperBound: F32) severity command format "Temperature bounds changed to {} - {}"
        
        @ Event emitted when the heater turns on
        event HeaterActivated severity activity low format "Heater activated"

        @ Event emitted when the heater turns off
        event HeaterDeactivated severity activity low format "Heater deactivated"

        telemetry CurrentTemp: F32
        telemetry HeaterState: bool

        @ Control state enumeration
        enum ControlState {
            DISABLED,
            IDLE, 
            HEATING
        }

        @ Current control state
        telemetry ControlState: ControlState 

        @ Heating activation threshold
        telemetry LowerBound: F32

        @ Heating deactivation threshold
        telemetry UpperBound: F32 

        sync input port schedIn: Svc.Sched

        ##############################################################################
        #### Uncomment the following examples to start customizing your component ####
        ##############################################################################

        # @ Example async command
        # async command COMMAND_NAME(param_name: U32)

        # @ Example telemetry counter
        # telemetry ExampleCounter: U64

        # @ Example event
        # event ExampleStateEvent(example_state: Fw.On) severity activity high id 0 format "State set to {}"

        # @ Example port: receiving calls from the rate group
        # sync input port run: Svc.Sched

        # @ Example parameter
        # param PARAMETER_NAME: U32

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################
        @ Port for requesting the current time
        time get port timeCaller

        @ Port for sending command registrations
        command reg port cmdRegOut

        @ Port for receiving commands
        command recv port cmdIn

        @ Port for sending command responses
        command resp port cmdResponseOut

        @ Port for sending textual representation of events
        text event port logTextOut

        @ Port for sending events to downlink
        event port logOut

        @ Port for sending telemetry channels to downlink
        telemetry port tlmOut

        @ Port to return the value of a parameter
        param get port prmGetOut

        @Port to set the value of a parameter
        param set port prmSetOut

    }
}
