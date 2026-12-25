#pragma once
// #define DISABLE_DEBUG_TRACER


//local
#include "Robot_Control_ert_rtw\Robot_Control.h"
#include "Odometry_ert_rtw\Odometry.h"
#include "DertLib/include/Component.h"
#include "DertLib/include/HighFrequencyComponent.h"
#include "DertLib/include/TalonFX/TalonFXMotorGroup.h"
#include "DertLib/include/SparkMaxMotorGroup.h"
#include "include/HIDs.h"
#include "include/IMU.h"
#include "include/SwerveDrive.h"
#include "include/SimulinkNetworkTables1.h"
#include "include/SimulinkNetworkTables2.h"
// #include "include/Limelight.h"
#include "include/FMSInfo.h"
#include "include/SeasonSpecific.h"

//frc
#include <wpi/framework/TimedRobot.hpp>
#include "wpi/driverstation/MatchState.hpp"
#include "wpi/driverstation/RobotState.hpp"
#include "wpi/driverstation/Alliance.hpp"
#include "wpi/driverstation/MatchType.hpp"

//std
#include <iostream>

class Robot : public wpi::TimedRobot {
 public:
  /** Runs once when robot turns on */
  Robot();
  /** The following code runs once when its mode is enabledd */
  void AutonomousStart() override;
  void TeleopStart()     override;
  void DisabledStart()   override;
  void UtilityStart()       override;
  void SimulationStart() override;

  /** Runs every 20ms regardless of what mode the robot is in */
  void RobotPeriodic()      override;
  void AutonomousPeriodic() override {};
  void TeleopPeriodic()     override {};
  void DisabledPeriodic()   override {};
  void UtilityPeriodic()       override {};
  void SimulationPeriodic() override {};

private:
  /** Transfer data from Odometry outputs to Robot_Control inputs */
  void Odometry_to_Robot_Control_Transfer();

  /** Feedback data from Robot_Control outputs to Odometry inputs */
  void Robot_Control_to_Odometry_Feedback();

  /** Puts all inputs from sensors and HIDs into Simulink */
  void PreStep() {for(auto component : dlib::Component::allCreatedComponents) component->PreStepCallback();}
  
  /** Takes outputs from simulink and pushes their commands to hardware */
  void PostStep() {for(auto component : dlib::Component::allCreatedComponents) component->PostStepCallback();}
  
  void HighFrequencyPreStep() {for(auto component : dlib::HighFrequencyComponent::allCreatedHighFrequencyComponents) component->HighFrequencyPreStepCallback();};

  void HighFrequencyPostStep() {for(auto component : dlib::HighFrequencyComponent::allCreatedHighFrequencyComponents) component->HighFrequencyPreStepCallback();};


  /*
   * Below are the instances of the components used by the robot
   * Everything here should be direct hardware control, only
   * functions that manipulate global variables declared by Simulink
   * are exceptions to this rule.
   */

  /** Monitor code execution time */
  wpi::Tracer m_Tracer{};

  /** Component Object for Human Input Devices */
  HIDs m_HIDs;
  
  /** Component Object for the IMU pigeon2 */
  IMU m_IMU;
  
  /** Component Object for Limelight Vision */
  // Limelight m_Limelight;

  /** Component Object for all Swerve Drive objects such as sensors and motors*/
  SwerveDrive m_SwerveDrive;

  /* Component Object for all season specific objects such as sensors and motors*/
  SeasonSpecific m_SeasonSpecific;
    
  /** Component for all Tunable Parameters created by simulink */
  SimulinkNetworkTables1 m_SimulinkNetworkTables1;
  SimulinkNetworkTables2 m_SimulinkNetworkTables2;

  /** FMSInfo */
  FMSInfo m_FMSInfo;
  
};
