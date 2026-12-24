//local
#include "include\HIDs.h"

void HIDs::PreStepCallback() {
    // Steer and Drive Joysticks
    Robot_Control_U.Xbox_Driver_Stick_Left_X = -m_DriverXbox.GetLeftY(); 
    Robot_Control_U.Xbox_Driver_Stick_Left_Y = -m_DriverXbox.GetLeftX();

    Robot_Control_U.Xbox_Driver_Stick_Right_X = -m_DriverXbox.GetRightY();
    Robot_Control_U.Xbox_Driver_Stick_Right_Y = -m_DriverXbox.GetRightX();
  
    Robot_Control_U.Xbox_Driver_Bumper_Left = m_DriverXbox.GetLeftBumperButton(); 
    Robot_Control_U.Xbox_Driver_Bumper_Right = m_DriverXbox.GetRightBumperButton();

    Robot_Control_U.Xbox_Driver_Trigger_Left = m_DriverXbox.GetLeftTrigger(); 
    Robot_Control_U.Xbox_Driver_Trigger_Right = m_DriverXbox.GetRightTrigger();

    Robot_Control_U.Xbox_Driver_ButtonY = m_DriverXbox.GetYButton();          
    Robot_Control_U.Xbox_Driver_ButtonX = m_DriverXbox.GetXButton();    
    Robot_Control_U.Xbox_Driver_ButtonB = m_DriverXbox.GetBButton();
    Robot_Control_U.Xbox_Driver_ButtonA = m_DriverXbox.GetAButton();

    // Gamepad
    Robot_Control_U.Gamepad_Stick_Left_X = m_Gamepad.GetAxis(wpi::Gamepad::Axis::LEFT_X);
    Robot_Control_U.Gamepad_Stick_Left_Y = -m_Gamepad.GetAxis(wpi::Gamepad::Axis::LEFT_Y);
       
    Robot_Control_U.Gamepad_Stick_Right_X = m_Gamepad.GetAxis(wpi::Gamepad::Axis::RIGHT_X);
    Robot_Control_U.Gamepad_Stick_Right_Y = -m_Gamepad.GetAxis(wpi::Gamepad::Axis::RIGHT_Y);  

    
    Robot_Control_U.Gamepad_B1_A = m_Gamepad.GetButton(wpi::Gamepad::Button::MISC_1);
    Robot_Control_U.Gamepad_B2_B = m_Gamepad.GetButton(wpi::Gamepad::Button::MISC_2);
    Robot_Control_U.Gamepad_B3_X = m_Gamepad.GetButton(wpi::Gamepad::Button::MISC_3);
    Robot_Control_U.Gamepad_B4_Y = m_Gamepad.GetButton(wpi::Gamepad::Button::MISC_4);    
    Robot_Control_U.Gamepad_LB = m_Gamepad.GetButton(wpi::Gamepad::Button::LEFT_BUMPER);
    Robot_Control_U.Gamepad_RB = m_Gamepad.GetButton(wpi::Gamepad::Button::RIGHT_BUMPER);
    Robot_Control_U.Gamepad_Back = m_Gamepad.GetButton(wpi::Gamepad::Button::BACK);
    Robot_Control_U.Gamepad_Start = m_Gamepad.GetButton(wpi::Gamepad::Button::START);
    
    bool POV_up = m_Gamepad.GetButton(wpi::Gamepad::Button::DPAD_UP);
    bool POV_right = m_Gamepad.GetButton(wpi::Gamepad::Button::DPAD_RIGHT);
    bool POV_down = m_Gamepad.GetButton(wpi::Gamepad::Button::DPAD_DOWN);
    bool POV_left = m_Gamepad.GetButton(wpi::Gamepad::Button::DPAD_LEFT);
    
    if(POV_up && !POV_left && !POV_right) // up
        Robot_Control_U.Gamepad_POV = 0;
    else if(POV_right && !POV_up && !POV_down) // right
        Robot_Control_U.Gamepad_POV = 90;
    else if(POV_down && !POV_left && !POV_right) // down
        Robot_Control_U.Gamepad_POV = 180;
    else if(POV_left && !POV_up && !POV_down) // left
        Robot_Control_U.Gamepad_POV = 270;
    else if(POV_up && POV_right) // up right
        Robot_Control_U.Gamepad_POV = 45;
    else if(POV_down && POV_right) // down right
        Robot_Control_U.Gamepad_POV = 135;
    else if(POV_down && POV_left) // down left
        Robot_Control_U.Gamepad_POV = 225;
    else if(POV_up && POV_left) // up left
        Robot_Control_U.Gamepad_POV = 315;
    else 
        Robot_Control_U.Gamepad_POV = -1;
        
    Robot_Control_U.Gamepad_LT = m_Gamepad.GetAxis(wpi::Gamepad::Axis::LEFT_TRIGGER);
    Robot_Control_U.Gamepad_RT = m_Gamepad.GetAxis(wpi::Gamepad::Axis::RIGHT_TRIGGER);

}

void HIDs::PostStepCallback()
{

}