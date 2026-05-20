/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @details
 *      @startuml{CommandManager_sm.png}
        title CommandManager State Machine
        ' use uint32 counter


        [*] --> Init

        Init: do / WaitForInitialization()
        Init --> StoppedLoad : evInitComplete

        StoppedLoad : do / WaitForCommand()
        StoppedLoad --> RelaySwitchDelay: evCommandToSameLoadReceived
        StoppedLoad --> ParametersLoading: evCommandToDifferentLoadReceived
        StoppedLoad -> Failure: evMotorError

        ParametersLoading: do / LoadParameters()
        ParametersLoading --> RelaySwitchDelay : evParametersLoaded
        ParametersLoading --> StoppedLoad : evParametersMissing

        RelaySwitchDelay: entry / SwitchRelay()
        RelaySwitchDelay: do / WaitForRelaySwitchComplete()
        RelaySwitchDelay --> DrivingLoad : evRelaySwitched
        RelaySwitchDelay --> StoppedLoad : evTimeoutSwitching

        DrivingLoad: entry / RunLoad()
        DrivingLoad: do / CheckForStoppedLoad()
        DrivingLoad --> StoppingLoad: evStopCommandReceived
        DrivingLoad --> DrivingLoad: evCommandToSameLoadReceived
        DrivingLoad --> StoppingToSwitch: evCommandToDifferentLoadReceived
        DrivingLoad --> StoppingLoad : evLoadStopped

        StoppingToSwitch: entry / StopLoad()
        StoppingToSwitch: do / CheckForStoppedLoad()
        StoppingToSwitch --> ParametersLoading : evLoadStopped

        StoppingLoad: entry / StopLoad()
        StoppingLoad: do / CheckForStoppedLoad()
        StoppingLoad --> StoppedLoad : evLoadStopped

        Failure --> StoppedLoad : evErrorCleared
        Failure: do / CheckMotorError()

    @enduml
 *
 *
 *  @copyright  Copyright 2018. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "CommandManager.h"
#include "CommandManager_prv.h"
#include "C_Extensions.h"
#include "Mci.h"
#include "SystemConfig.h"
#include "McuFaultManager.h"
#include "MciParametersLoader.h"
#include "SettingFile.h"
#include "string.h"
#if (MCI_FVT_TESTS == ENABLED)
#include "MclFvt.h"
#endif
#include "Utilities.h"
#include "DeblockingManager.h"
#include "API221MotionCtrl.h"
//=====================================================================================================================
//=== StateEngineCrank (v2.8) Auto-Generated Definitions for Command Manager State Machine
//=====================================================================================================================
// !! StateEngineCrank cannot update this code if you change the header !!


//! Unique names used to identify states of the Command Manager state machine.
typedef enum COMMAND_MANAGER_STATE_ENUM
{
    STATE_COMMAND_MANAGER_NONE               = 0,

    STATE_COMMAND_MANAGER_INIT               = 1,   //!< (initial_state)
    STATE_COMMAND_MANAGER_STOPPED_LOAD       = 2,
    STATE_COMMAND_MANAGER_RELAY_SWITCH_DELAY = 3,
    STATE_COMMAND_MANAGER_PARAMETERS_LOADING = 4,
    STATE_COMMAND_MANAGER_FAILURE            = 5,
    STATE_COMMAND_MANAGER_DRIVING_LOAD       = 6,
    STATE_COMMAND_MANAGER_STOPPING_LOAD      = 7,
    STATE_COMMAND_MANAGER_STOPPING_TO_SWITCH = 8,

    STATE_COMMAND_MANAGER_END                = 9
} COMMAND_MANAGER_STATE_TYPE;

//! The state variable for the Command Manager state machine.
//! State machines with a history pseudostate may write to this variable during initialization.
//! Other state machines must only write to this variable through auto-generated functions.
static COMMAND_MANAGER_STATE_TYPE Command_Manager_State;

//! The counter variable for the Command Manager state machine.
//! The auto-generated code automatically sets it to zero upon changing states.
//! The auto-generated code automatically increments it while running.
static uint32 Command_Manager_Up_Counter;

// -- Private Function Prototypes used by the state machine for customization functions --
static void CheckForStoppedLoad(void);
static void CheckMotorError(void);
static void LoadParameters(void);
static void RunLoad(void);
static void StopLoad(void);
static void SwitchRelay(void);
static void WaitForCommand(void);
static void WaitForInitialization(void);
static void WaitForRelaySwitchComplete(void);

// -- Private Function Prototypes used by the state machine for standard state machine functions --
static void CommandManagerExecute(void);
static void CommandManagerInitialize(void);
static void EventCommandToDifferentLoadReceived(void);
static void EventCommandToSameLoadReceived(void);
static void EventErrorCleared(void);
static void EventInitComplete(void);
static void EventLoadStopped(void);
static void EventMotorError(void);
static void EventParametersLoaded(void);
static void EventParametersMissing(void);
static void EventRelaySwitched(void);
static void EventStopCommandReceived(void);
static void EventTimeoutSwitching(void);

// !! StateEngineCrank cannot update this code if you change the footer !!
// End of StateEngineCrank Auto-Generated Code.
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------



//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef RELAY__INIT
    #define RELAY__INIT()
#endif

#ifndef RELAY__SWITCH_TO_L0
    #define RELAY__SWITCH_TO_L0()
#endif

#ifndef RELAY__SWITCH_TO_L1
    #define RELAY__SWITCH_TO_L1()
#endif

#ifndef RELAY__SWITCH_TO_DEFAULT_LOAD
    #define RELAY__SWITCH_TO_DEFAULT_LOAD() RELAY__SWITCH_TO_L0()
#endif

#define COMMAND_MANAGER_MAX_LOADS    2

typedef struct
{
    sint32 Speed;
    sint32 Acceleration;
} COMMAND_MANAGER_LOAD_DATA_TYPE;

static SRMOTORSWITCH_LOAD_TYPE Current_Load;
static SRMOTORSWITCH_LOAD_TYPE Requested_Load;
static COMMAND_MANAGER_LOAD_DATA_TYPE Load_Target[COMMAND_MANAGER_MAX_LOADS];

static addr_t* ClassA_Wash_Params_Displ;
static addr_t* ClassA_Drain_Params_Displ;
static BOOL_TYPE Command_Manager_Fault_Holder;

static MCI_INJECTION_TYPE Manual_Injection_Requested_Method;
static sint32 Manual_Injection_Requested_Level_x32;
static sint32 Manual_Injection_Requested_Level_Rate_x32;
static sint32 Manual_Injection_Requested_Param_x32;
static sint32 Manual_Injection_Requested_Param_Rate_x32;
static BOOL_TYPE Manual_Injection_Request_Pending;
#if (MCI_FVT_TESTS == ENABLED)
static BOOL_TYPE Fvt_Start_Request_Pending;
#endif
static BOOL_TYPE Deblocking_Request_Pending;
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module CommandManager and its variables
 *
 */
void CommandManager__Initialize(void)
{
    Current_Load = SRMOTORSWITCH_LOAD_UNDEFINED;
    Requested_Load = SRMOTORSWITCH_LOAD_UNDEFINED;
    memset(Load_Target, 0, sizeof(Load_Target));

    Manual_Injection_Request_Pending = FALSE;
#if (MCI_FVT_TESTS == ENABLED)
    Fvt_Start_Request_Pending = FALSE;
#endif
    Deblocking_Request_Pending = FALSE;
    ClassA_Wash_Params_Displ = 0;
    ClassA_Drain_Params_Displ = 0;
    Command_Manager_Fault_Holder = FALSE;

    CommandManagerInitialize();
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
void CommandManager__Background25ms(void)
{
    CommandManagerExecute();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
BOOL_TYPE CommandManager__RunLoad(SRMOTORSWITCH_LOAD_TYPE motor, sint32 velocity, sint32 accel)
{
    BOOL_TYPE res = FALSE;
    sint32 actual_speed;

    if(motor < COMMAND_MANAGER_MAX_LOADS)
    {
        Load_Target[motor].Speed = velocity;
        Load_Target[motor].Acceleration = accel;

        if (velocity != 0)
        {
            if (motor != Current_Load)
            {
                if(Load_Target[Current_Load].Speed == 0)
                {
                    Requested_Load = motor;
                    EventCommandToDifferentLoadReceived();
                }
            }
            else
            {
                // do not accept different sign speed during running
                if (Mci__GetDigital(MOTOR0, MCI_DI_MOTOR_RUNNING))
                {
                    actual_speed = Mci__GetAnalog(MOTOR0, MCI_AI_ACTUAL_SPEED_S16);
                    if ((actual_speed > 0 && velocity > 0) ||
                        (actual_speed < 0 && velocity < 0))
                    {
                        EventCommandToSameLoadReceived();
                    }
                    else
                    {
                        EventStopCommandReceived();
                    }
                }
                else
                {
                    EventCommandToSameLoadReceived();
                }
            }
        }
        else
        {
            if(motor == Current_Load)
            {
                EventStopCommandReceived();
            }
        }
        res = TRUE;
    }

    return res;
}

BOOL_TYPE CommandManager__DeblockingRunLoad(SRMOTORSWITCH_LOAD_TYPE motor, sint16 prm, sint16 velocity, uint16 accel)
{
    BOOL_TYPE res = FALSE;
    sint32 actual_speed;

    if(motor < COMMAND_MANAGER_MAX_LOADS)
    {
        if (motor != Current_Load)
        {
            if(Load_Target[Current_Load].Speed == 0)
            {
                Load_Target[motor].Speed = velocity;
                Load_Target[motor].Acceleration = accel;
                Deblocking_Request_Pending = TRUE;
                Requested_Load = motor;
                EventCommandToDifferentLoadReceived();
            }
        }
        else
        {
            // do not accept deblocking if the motor is running
            actual_speed = Mci__GetAnalog(MOTOR0, MCI_AI_ACTUAL_SPEED_S16);
            if (actual_speed == 0)
            {
                Load_Target[motor].Speed = velocity;
                Load_Target[motor].Acceleration = accel;
                Deblocking_Request_Pending = TRUE;
                EventCommandToSameLoadReceived();
            }
        }
    }

    return res;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
BOOL_TYPE CommandManager__RunManualInjection(SRMOTORSWITCH_LOAD_TYPE motor, MCI_INJECTION_TYPE method, sint32 level_x32, sint32 level_rate_x32, sint32 param_x32, sint32 param_rate_x32)
{
    Requested_Load = motor;
    Manual_Injection_Requested_Method = method;
    Manual_Injection_Requested_Level_x32 = level_x32;
    Manual_Injection_Requested_Level_Rate_x32 = level_rate_x32;
    Manual_Injection_Requested_Param_x32 = param_x32;
    Manual_Injection_Requested_Param_Rate_x32 = param_rate_x32;
    Manual_Injection_Request_Pending = TRUE;

    if (motor != Current_Load)
    {
        Current_Load = motor;
        EventCommandToDifferentLoadReceived();
    }
    else
    {
        EventCommandToSameLoadReceived();
    }

    return TRUE;
}

#if (MCI_FVT_TESTS == ENABLED)
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
MCI_CMD_RESPONSE_TYPE CommandManager__FvtStart(SRMOTORSWITCH_LOAD_TYPE motor)
{
    Requested_Load = motor;
    Fvt_Start_Request_Pending = TRUE;
    MclFvt__SetPending();

    if (motor != Current_Load)
    {
        Current_Load = motor;
        EventCommandToDifferentLoadReceived();
    }
    else
    {
        EventCommandToSameLoadReceived();
    }

    return MCI_CMD_ACCEPTED;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
MCI_CMD_RESPONSE_TYPE CommandManager__FvtStop(SRMOTORSWITCH_LOAD_TYPE motor)
{
    MCI_CMD_RESPONSE_TYPE feedback;

    Fvt_Start_Request_Pending = FALSE;
    feedback = Mci__FvtStop(MOTOR0);
    return feedback;
}

#endif // MCI_FVT_TESTS

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
SRMOTORSWITCH_LOAD_TYPE CommandManager__GetCurrentLoad(void)
{
    return Current_Load;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
SRMOTORSWITCH_LOAD_TYPE CommandManager__GetRequestedLoad(void)
{
    return Requested_Load;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
BOOL_TYPE CommandManager__IsCurrentLoadStopped(SRMOTORSWITCH_LOAD_TYPE load)
{
    BOOL_TYPE res;

    if (Current_Load == load)
    {
        res = (BOOL_TYPE) Mci__GetDigital(MOTOR0, MCI_DI_MOTOR_STOP);
    }
    else
    {
        res = TRUE;
    }

    return res;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
BOOL_TYPE CommandManager__IsCurrentLoadRunning(SRMOTORSWITCH_LOAD_TYPE load)
{
    BOOL_TYPE res;

    if (Current_Load == load)
    {
        res = (BOOL_TYPE) Mci__GetDigital(MOTOR0, MCI_DI_MOTOR_RUNNING);
    }
    else
    {
        res = FALSE;
    }

    return res;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
BOOL_TYPE CommandManager__GetFault(void)
{
    return Command_Manager_Fault_Holder;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
void CommandManager__ClearFault(void)
{
    Command_Manager_Fault_Holder = FALSE;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 */
BOOL_TYPE CommandManager__GetDigital(SRMOTORSWITCH_LOAD_TYPE load, MCI_DI_TYPE read_data)
{
    BOOL_TYPE res;

    if (Current_Load == load)
    {
        res = (BOOL_TYPE) Mci__GetDigital(MOTOR0, read_data);
    }
    else
    {
        if (read_data == MCI_DI_IDLE ||
            read_data == MCI_DI_MOTOR_STOP)
        {
            res = TRUE;
        }
        else
        {
            res = FALSE;
        }
    }

    return res;
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================



//=====================================================================================================================
//  --- Private State Machine Customization Functions -----------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void LoadParameters(void)
{
    if (Command_Manager_Up_Counter <= COMMAND_MANAGER_PARAMETERS_TIMEOUT)
    {
        ClassA_Wash_Params_Displ = MciParametersLoader__GetClassADispl(SF_DISPL_MOTOR_PARAMS_BLAC_WASH);
        ClassA_Drain_Params_Displ = MciParametersLoader__GetClassADispl(SF_DISPL_MOTOR_PARAMS_BLAC_DRAIN);

        if (Requested_Load == SRMOTORSWITCH_LOAD_WASH_PUMP)
        {
            if (ClassA_Wash_Params_Displ)
            {
                Current_Load = Requested_Load;
                Mci__SetParams(ClassA_Wash_Params_Displ);
                if(DeblockingManager__SetParams(DISPL_MCU_DEBLOCKING_WASH))
                {
                    API221MotionCtrl__PostEvent(Requested_Load, API221_EVENT_DEBLOCKING_READY);
                }
                EventParametersLoaded();
            }
        }
        else if (Requested_Load == SRMOTORSWITCH_LOAD_DRAIN_PUMP)
        {
            if (ClassA_Drain_Params_Displ)
            {
                Current_Load = Requested_Load;
                Mci__SetParams(ClassA_Drain_Params_Displ);
                if (DeblockingManager__SetParams(DISPL_MCU_DEBLOCKING_DRAIN))
                {
                    API221MotionCtrl__PostEvent(Requested_Load, API221_EVENT_DEBLOCKING_READY);
                }
                EventParametersLoaded();
            }
        }
    }
    else
    {
        Command_Manager_Fault_Holder = TRUE;
        EventParametersMissing();
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void RunLoad(void)
{

    if (Deblocking_Request_Pending)
    {
        Deblocking_Request_Pending = FALSE;
        COMMAND_MANAGER_LOAD_DATA_TYPE *target_ptr = &Load_Target[Current_Load];

        DeblockingManager__StartSequence(target_ptr->Speed, target_ptr->Acceleration);

    }
    // Manual Injection request?
    else if (Manual_Injection_Request_Pending)
    {
        Manual_Injection_Request_Pending = FALSE;

        Mci__Manual_Injection(MOTOR0,
                              Manual_Injection_Requested_Method,
                              Manual_Injection_Requested_Level_x32,
                              Manual_Injection_Requested_Level_Rate_x32,
                              Manual_Injection_Requested_Param_x32,
                              Manual_Injection_Requested_Param_Rate_x32);
    }
#if (MCI_FVT_TESTS == ENABLED)
    // Fvt request?
    else if (Fvt_Start_Request_Pending)
    {
        Fvt_Start_Request_Pending = FALSE;
        Mci__FvtStart(MOTOR0);
    }
#endif
    // Speed command request
    else
    {
        COMMAND_MANAGER_LOAD_DATA_TYPE *target_ptr = &Load_Target[Current_Load];

        if (target_ptr->Speed == 0)
        {
            Mci__Stop(MOTOR0, target_ptr->Acceleration);
        }
        else
        {
            Mci__Run(MOTOR0, target_ptr->Speed, target_ptr->Acceleration);
            // todo add a log in case the command is rejected
        }
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void StopLoad(void)
{
    Mci__Stop(MOTOR0, DEFAULT_STOPPING_DECEL);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SwitchRelay(void)
{
    SRMotorSwitch__SwitchMotor(Requested_Load);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void CheckForStoppedLoad(void)
{
    if ((McuFaultManager__GetError((MOTOR_ENUM_TYPE)Current_Load, (MCU_ERROR_TYPE)MCI_ERROR_ANY_ERROR_FOUND) != FALSE) ||
        ((SRMotorSwitch__IsCurrentMotorStopped()) && (DeblockingManager__IsNotRunning())))
    {
        EventLoadStopped();
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void WaitForRelaySwitchComplete(void)
{
    if (SRMotorSwitch__GetDrivenMotor() == Requested_Load)
    {
        EventRelaySwitched();
    }
    else if (Command_Manager_Up_Counter >= COMMAND_MANAGER_SWITCH_TIMEOUT)
    {
        EventTimeoutSwitching();
    }
    else
    {
        SRMotorSwitch__SwitchMotor(Requested_Load);
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void WaitForInitialization(void)
{
    if (Mci__GetDigital(MOTOR0, MCI_DI_IDLE) && Mci__GetDigital(MOTOR0, MCI_DI_PARAMETERS_LOADED))
    {
        if (SRMotorSwitch__IsCurrentMotorStopped() || Command_Manager_Up_Counter >= 400)
        {
            EventInitComplete();
        }
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void WaitForCommand(void)
{
    if(McuFaultManager__GetError((MOTOR_ENUM_TYPE)Current_Load, (MCU_ERROR_TYPE)MCI_ERROR_ANY_ERROR_FOUND) == FALSE)
    {
        // If Current load target speed changes
        if((Current_Load < COMMAND_MANAGER_MAX_LOADS) &&
            (Load_Target[Current_Load].Speed != 0))
        {
            EventCommandToSameLoadReceived();
        }
        else if(Requested_Load != Current_Load)
        {
            EventCommandToDifferentLoadReceived();
        }
        else
        {
            // Find if there is another load waiting to start
            for(uint8 index = 0; index < COMMAND_MANAGER_MAX_LOADS; index++)
            {
                if(Load_Target[index].Speed != 0)
                {
                    if(Current_Load == index)
                    {
                        EventCommandToSameLoadReceived();
                    }
                    else
                    {
                        Requested_Load = (SRMOTORSWITCH_LOAD_TYPE) index;
                        EventCommandToDifferentLoadReceived();
                    }
                    break;
                }
            }
        }
    }
    else
    {
        EventMotorError();
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void CheckMotorError(void)
{
    if(McuFaultManager__GetError((MOTOR_ENUM_TYPE)Current_Load, (MCU_ERROR_TYPE)MCI_ERROR_ANY_ERROR_FOUND) == FALSE)
    {
        EventErrorCleared();
    }
}


//=====================================================================================================================
//=== StateEngineCrank (v2.8) Auto-Generated Functions for Command Manager State Machine
//=====================================================================================================================
// !! StateEngineCrank cannot update this code if you change the header !!


//---------------------------------------------------------------------------------------------------------------------
/**
 * The main execution function for the Command Manager state machine.
 * This function should be called periodically while the state machine is running.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void CommandManagerExecute(void)
{
    if (Command_Manager_Up_Counter < 4294967295)
    {
        Command_Manager_Up_Counter++;
    }
    switch(Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_INIT:
            WaitForInitialization();                // Do function.
            break;

        case STATE_COMMAND_MANAGER_STOPPED_LOAD:
            WaitForCommand();                       // Do function.
            break;

        case STATE_COMMAND_MANAGER_RELAY_SWITCH_DELAY:
            WaitForRelaySwitchComplete();           // Do function.
            break;

        case STATE_COMMAND_MANAGER_PARAMETERS_LOADING:
            LoadParameters();                       // Do function.
            break;

        case STATE_COMMAND_MANAGER_FAILURE:
            CheckMotorError();                      // Do function.
            break;

        case STATE_COMMAND_MANAGER_DRIVING_LOAD:
        case STATE_COMMAND_MANAGER_STOPPING_LOAD:
        case STATE_COMMAND_MANAGER_STOPPING_TO_SWITCH:
            CheckForStoppedLoad();                  // Do function.
            break;

        default:
            // There is nothing to do for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * The initialization function for the Command Manager state machine.
 * This function resets the state machine to the initial state.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void CommandManagerInitialize(void)
{
    Command_Manager_State = STATE_COMMAND_MANAGER_INIT;
    Command_Manager_Up_Counter = 0;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Command To Different Load Received Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventCommandToDifferentLoadReceived(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_STOPPED_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_PARAMETERS_LOADING;
            Command_Manager_Up_Counter = 0;
            break;

        case STATE_COMMAND_MANAGER_DRIVING_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPING_TO_SWITCH;
            Command_Manager_Up_Counter = 0;
            StopLoad();                             // Entry Function.
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Command To Same Load Received Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventCommandToSameLoadReceived(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_STOPPED_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_RELAY_SWITCH_DELAY;
            Command_Manager_Up_Counter = 0;
            SwitchRelay();                          // Entry Function.
            break;

        case STATE_COMMAND_MANAGER_DRIVING_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_DRIVING_LOAD;
            Command_Manager_Up_Counter = 0;
            RunLoad();                              // Entry Function.
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Error Cleared Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventErrorCleared(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_FAILURE:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPED_LOAD;
            Command_Manager_Up_Counter = 0;
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Init Complete Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventInitComplete(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_INIT:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPED_LOAD;
            Command_Manager_Up_Counter = 0;
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Load Stopped Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventLoadStopped(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_DRIVING_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPING_LOAD;
            Command_Manager_Up_Counter = 0;
            StopLoad();                             // Entry Function.
            break;

        case STATE_COMMAND_MANAGER_STOPPING_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPED_LOAD;
            Command_Manager_Up_Counter = 0;
            break;

        case STATE_COMMAND_MANAGER_STOPPING_TO_SWITCH:
            Command_Manager_State = STATE_COMMAND_MANAGER_PARAMETERS_LOADING;
            Command_Manager_Up_Counter = 0;
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Motor Error Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventMotorError(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_STOPPED_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_FAILURE;
            Command_Manager_Up_Counter = 0;
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Parameters Loaded Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventParametersLoaded(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_PARAMETERS_LOADING:
            Command_Manager_State = STATE_COMMAND_MANAGER_RELAY_SWITCH_DELAY;
            Command_Manager_Up_Counter = 0;
            SwitchRelay();                          // Entry Function.
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Parameters Missing Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventParametersMissing(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_PARAMETERS_LOADING:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPED_LOAD;
            Command_Manager_Up_Counter = 0;
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Relay Switched Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventRelaySwitched(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_RELAY_SWITCH_DELAY:
            Command_Manager_State = STATE_COMMAND_MANAGER_DRIVING_LOAD;
            Command_Manager_Up_Counter = 0;
            RunLoad();                              // Entry Function.
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Stop Command Received Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventStopCommandReceived(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_DRIVING_LOAD:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPING_LOAD;
            Command_Manager_Up_Counter = 0;
            StopLoad();                             // Entry Function.
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Timeout Switching Event for the Command Manager state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventTimeoutSwitching(void)
{
    switch (Command_Manager_State)
    {
        case STATE_COMMAND_MANAGER_RELAY_SWITCH_DELAY:
            Command_Manager_State = STATE_COMMAND_MANAGER_STOPPED_LOAD;
            Command_Manager_Up_Counter = 0;
            break;

        default:
            // Event is ignored for all other values of Command_Manager_State.
            break;
    }
}


// !! StateEngineCrank cannot update this code if you change the footer !!
// End of StateEngineCrank Auto-Generated Code.
