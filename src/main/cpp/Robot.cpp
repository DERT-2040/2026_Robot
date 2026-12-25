//local
#include "include/Robot.h"

Robot::Robot()
{
  Robot_Control_U.GameState = -1;

  Robot_Control_initialize();
  Odometry_initialize();

  AddPeriodic([&](){
    static size_t HighFrequencyCount = 0;
    if(HighFrequencyCount != 0)
    {
      HighFrequencyPreStep();
      Odometry_step();
      HighFrequencyPostStep();
    }
    if(HighFrequencyCount == 2)
    {
      for (auto group : dlib::TalonFX::TalonFXMotorGroup::allTalonFXMotorGroups)
      {
        group->UpdateMotorCANConnectionAlerts();
      }
      
      for (auto group : dlib::SparkMaxMotorGroup::allSparkMaxMotorGroups)
      {
        group->UpdateMotorCANConnectionAlerts();
      }
    }
    if(HighFrequencyCount == 4)
      HighFrequencyCount = 0;
    else
      HighFrequencyCount++;
  },
  4_ms,
  0_ms);
}
void Robot::DisabledStart()   {Robot_Control_U.GameState = 0; Odometry_U.GameState = 0;}
void Robot::AutonomousStart() {Robot_Control_U.GameState = 1; Odometry_U.GameState = 1;}
void Robot::TeleopStart()     {Robot_Control_U.GameState = 2; Odometry_U.GameState = 2;}
void Robot::UtilityStart()       {Robot_Control_U.GameState = 3; Odometry_U.GameState = 3;}
void Robot::SimulationStart() {Robot_Control_U.GameState = 4; Odometry_U.GameState = 4;}

void Robot::RobotPeriodic() 
{  
  Robot_Control_to_Odometry_Feedback();
  
  HighFrequencyPreStep();
  Odometry_step();      //Step the model
  HighFrequencyPostStep();

  Odometry_to_Robot_Control_Transfer();

  PreStep();
  Robot_Control_step(); //Step the model
  PostStep();
}

void Robot::Odometry_to_Robot_Control_Transfer()
{
  // These are outputs from Odometry being transfered to Robot_Control inputs
  Robot_Control_U.Gyro_Angle_Field_rad  = Odometry_Y.Gyro_Angle_Field_rad;
  Robot_Control_U.Gyro_Angle_rad        = Odometry_Y.Gyro_Angle_rad;
  Robot_Control_U.FL_Steer_Module_Angle = Odometry_Y.FL_Steer_Module_Angle;
  Robot_Control_U.FR_Steer_Module_Angle = Odometry_Y.FR_Steer_Module_Angle;
  Robot_Control_U.BL_Steer_Module_Angle = Odometry_Y.BL_Steer_Module_Angle;
  Robot_Control_U.BR_Steer_Module_Angle = Odometry_Y.BR_Steer_Module_Angle;
  Robot_Control_U.Odom_Position_X       = Odometry_Y.Odom_Position_X;
  Robot_Control_U.Odom_Position_Y       = Odometry_Y.Odom_Position_Y;
  Robot_Control_U.Odom_Delta_X          = Odometry_Y.Odom_Delta_X;
  Robot_Control_U.Odom_Delta_Y          = Odometry_Y.Odom_Delta_Y;
  Robot_Control_U.Robot_Velocity_X      = Odometry_Y.Robot_Velocity_X;
  Robot_Control_U.Robot_Velocity_Y      = Odometry_Y.Robot_Velocity_Y;
  // These are common inputs to Odometry and Robot_Control
  Robot_Control_U.FrontLeft_Drive_Motor_Speed  = Odometry_U.FrontLeft_Drive_Motor_Speed;
  Robot_Control_U.FrontRight_Drive_Motor_Speed = Odometry_U.FrontRight_Drive_Motor_Speed;
  Robot_Control_U.BackLeft_Drive_Motor_Speed   = Odometry_U.BackLeft_Drive_Motor_Speed;
  Robot_Control_U.BackRight_Drive_Motor_Speed  = Odometry_U.BackRight_Drive_Motor_Speed;  
}

void Robot::Robot_Control_to_Odometry_Feedback()
{
  Odometry_U.Auto_Initial_Gyro_Angle = Robot_Control_Y.Auto_Initial_Gyro_Angle;
}

#ifndef RUNNING_WPILIB_TESTS
int main() 
{
  return wpi::StartRobot<Robot>();
}
#endif