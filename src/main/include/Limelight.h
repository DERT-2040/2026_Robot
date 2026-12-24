// #pragma once

// // Local
// #include "Robot_Control_ert_rtw/Robot_Control.h"
// #include "Odometry_ert_rtw/Odometry.h"
// #include "LimelightHelpers.h"
// #include "DertLib/include/Component.h"

// //wpilib
// #include <wpi/nt/NetworkTable.hpp>
// #include <ctre/phoenix6/Pigeon2.hpp>
// #include <wpi/util/Alert.hpp>

// namespace nsLimelight = Constants::Limelight;

// class Limelight : public dlib::Component {
//     public: 
//      Limelight();
//      void PreStepCallback() override;
//      void PostStepCallback() override;
//     private:

//     // Limelight Data Objects
//     LimelightHelpers::PoseEstimate CameraOneLLMeasurement;
//     LimelightHelpers::PoseEstimate CameraTwoLLMeasurement;

//     // Limelight Alerts
//     wpi::Alert CameraOneDisconnectedAlert {"ALARM PANIC", "Limelight One Disconnecred", wpi::Alert::AlertType::kError};
//     //wpi::Alert CameraTwoDisconnectedAlert {"Limelight Two Disconnecred", wpi::Alert::AlertType::kError};  
 
// };