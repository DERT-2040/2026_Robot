#include "include/Limelight.h"
#include <wpi/nt/NetworkTableInstance.hpp>
#include <wpi/nt/NetworkTable.hpp>
#include <wpi/nt/NetworkTableEntry.hpp>

Limelight::Limelight()
: CameraOne{
        nsLimelight::CameraOneCreateInfo.LimelightName,
        wpi::units::length::meter_t{nsLimelight::CameraOneCreateInfo.ForwardOffset},
        wpi::units::length::meter_t{nsLimelight::CameraOneCreateInfo.SideOffset},
        wpi::units::length::meter_t{nsLimelight::CameraOneCreateInfo.HeightOffset},
        wpi::units::angle::degree_t{nsLimelight::CameraOneCreateInfo.Roll},
        wpi::units::angle::degree_t{nsLimelight::CameraOneCreateInfo.Pitch},
        wpi::units::angle::degree_t{nsLimelight::CameraOneCreateInfo.Yaw}
    }
, CameraTwo {
        nsLimelight::CameraTwoCreateInfo.LimelightName,
        wpi::units::length::meter_t{nsLimelight::CameraTwoCreateInfo.ForwardOffset},
        wpi::units::length::meter_t{nsLimelight::CameraTwoCreateInfo.SideOffset},
        wpi::units::length::meter_t{nsLimelight::CameraTwoCreateInfo.HeightOffset},
        wpi::units::angle::degree_t{nsLimelight::CameraTwoCreateInfo.Roll},
        wpi::units::angle::degree_t{nsLimelight::CameraTwoCreateInfo.Pitch},
        wpi::units::angle::degree_t{nsLimelight::CameraTwoCreateInfo.Yaw}
    }
{}

void Limelight::PreStepCallback() {
    /////////////////////////////////
    // SET ALERT IF NOT CONNECTED
    /////////////////////////////////
    // CameraOneDisconnectedAlert.Set(!wpi::nt::NetworkTableInstance::GetDefault().GetTable(nsLimelight::CameraOneCreateInfo.LimelightName)->ContainsKey("cl"));
    //CameraTwoDisconnectedAlert.Set(!nt::NetworkTableInstance::GetDefault().GetTable(LimelightNameSpace::CameraTwoCreateInfo.LimelightName)->ContainsKey("cl"));

    /////////////////////////////////
    // GET THE CURRENT PIPELINE AND SET THE PIPELINE IF NEEDED
    /////////////////////////////////
    // Get the current pipeline
    double Current_Pipeline = CameraOne.GetLatestResults().pipelineIndex;

    // Check if current pipeline is different than desired pipeline
    if(Current_Pipeline != Robot_Control_Y.Vision_Desired_Pipeline)
    {
        // Set the pipeline if the current pipeline is different than desired pipeline
        CameraOne.SetPipelineIndex(int(Robot_Control_Y.Vision_Desired_Pipeline));

        // Get the current pipeline (double check after setting it above)
        Current_Pipeline = CameraOne.GetLatestResults().pipelineIndex;
    }

    // Set current pipeline to a Simulink input so control action is taken based on current pipeline (instead of desired pipeline)
    Robot_Control_U.Vision_Current_Pipeline = Current_Pipeline;

    /////////////////////////////////
    // APRIL TAG PIPELINE
    /////////////////////////////////
    if (Current_Pipeline == 0)
    {
        // Gyro angle that has been adjusted to the field coordinate system (convert from radians to degrees)
        wpi::units::degree_t adjustedGyro = wpi::units::degree_t{Odometry_Y.Gyro_Angle_Field_rad*180/3.14159265358979323846};
        wpi::units::degree_t zeroDeg{0};
        wpi::units::degrees_per_second_t dzeroDeg{0};
        //Sets Robot Oriention (MT2 Requirement)
        CameraOne.SetRobotOrientation(adjustedGyro, dzeroDeg, zeroDeg, dzeroDeg, zeroDeg, dzeroDeg);
        CameraTwo.SetRobotOrientation(adjustedGyro, dzeroDeg, zeroDeg, dzeroDeg, zeroDeg, dzeroDeg);

        //Updates Pose
        auto CameraOneResults = CameraOne.GetLatestResults();
        auto CameraTwoResults = CameraTwo.GetLatestResults();

        wpi::math::Pose3d CameraOnePose = CameraOneResults.GetRobotPose(wpi::limelight::PoseEstimateType::MT1_WPIBLUE);
        wpi::math::Pose3d CameraTwoPose = CameraTwoResults.GetRobotPose(wpi::limelight::PoseEstimateType::MT1_WPIBLUE);

        // Limelight Values for Scoring & Selection
        double CameraOneLLAvgTagArea = CameraOneResults.avgTagAreaPercent; 
        double CameraOneLLAvgTagDist = (CameraOneResults.avgTagDistance).value(); 
        double CameraOneLLTagCount   = CameraOneResults.reportedTagCount; 

        double CameraTwoLLAvgTagArea = CameraTwoResults.avgTagAreaPercent;
        double CameraTwoLLAvgTagDist = (CameraTwoResults.avgTagDistance).value();
        double CameraTwoLLTagCount   = CameraTwoResults.reportedTagCount;
        
        // Set tag area threshold for trusting POSE and resetting gyro angle
        double TagAreaTrustThreshold = 0.3;

        if (CameraOneLLAvgTagArea <= TagAreaTrustThreshold) CameraOneLLTagCount = 0;
        if (CameraTwoLLAvgTagArea <= TagAreaTrustThreshold) CameraTwoLLTagCount = 0;


        // Pass Tag Count into Simulink if tag area is large enough to trust POSE
        double TrustedTagCount = 0;
        if (CameraOneLLAvgTagArea > TagAreaTrustThreshold) {
            TrustedTagCount = TrustedTagCount + CameraOneLLTagCount;
        }
        if (CameraTwoLLAvgTagArea > TagAreaTrustThreshold) {
            TrustedTagCount = TrustedTagCount + CameraTwoLLTagCount;
        }   
        Robot_Control_U.Vision_Num_Tags_Detected = TrustedTagCount;

        // Logic to evaluate which Limelight has "better" tags currently, based on amount of Tag on screen and tag distance
        // Sets input values based on that

        int CameraOneLLScore = 0;
        int CameraTwoLLScore = 0;

        if (CameraOneLLAvgTagArea > CameraTwoLLAvgTagArea) {
            CameraOneLLScore++;
        } else if (CameraOneLLAvgTagArea < CameraTwoLLAvgTagArea) {
            CameraTwoLLScore++;
        }
        if (CameraOneLLAvgTagDist < CameraTwoLLAvgTagDist) {
            CameraOneLLScore++;
        } else if (CameraOneLLAvgTagDist > CameraTwoLLAvgTagDist) {
            CameraTwoLLScore++;
        }
        if (CameraOneLLTagCount == CameraTwoLLTagCount) {
            if (CameraOneLLScore > CameraTwoLLScore) { 
                Robot_Control_U.Vision_RobotPoseFieldSpace_X = CameraOnePose.X().value();
                Robot_Control_U.Vision_RobotPoseFieldSpace_Y = CameraOnePose.Y().value(); ;
                Odometry_U.Vision_Gyro_Angle = CameraOnePose.Rotation().Z().convert<wpi::units::angle::degree>().value(); //Get the robot's orientation from the Limelight's pose estimation in degrees
                Odometry_U.Vision_Gyro_Angle_Status = !((CameraOneLLAvgTagArea > TagAreaTrustThreshold) && (CameraOneLLTagCount > 0));
            } else if (CameraTwoLLScore > CameraOneLLScore) {
                Robot_Control_U.Vision_RobotPoseFieldSpace_X = CameraTwoPose.X().value();
                Robot_Control_U.Vision_RobotPoseFieldSpace_Y = CameraTwoPose.Y().value();
                Odometry_U.Vision_Gyro_Angle = CameraTwoPose.Rotation().Z().convert<wpi::units::angle::degree>().value(); //Get the robot's orientation from the Limelight's pose estimation in degrees
                Odometry_U.Vision_Gyro_Angle_Status = !((CameraTwoLLAvgTagArea > TagAreaTrustThreshold) && (CameraTwoLLTagCount > 0));                
            } else if (CameraTwoLLScore == CameraOneLLScore) {
                Robot_Control_U.Vision_RobotPoseFieldSpace_X = (CameraTwoPose.X().value() + CameraOnePose.X().value())/2;
                Robot_Control_U.Vision_RobotPoseFieldSpace_Y = (CameraTwoPose.Y().value() + CameraOnePose.Y().value())/2;
                Odometry_U.Vision_Gyro_Angle = (CameraOnePose.Rotation().Z().convert<wpi::units::angle::degree>().value()+CameraTwoPose.Rotation().Z().convert<wpi::units::angle::degree>().value())/2; //Get the robot's orientation from the Limelight's pose estimation in degrees
                Odometry_U.Vision_Gyro_Angle_Status = !(((CameraOneLLAvgTagArea > TagAreaTrustThreshold) && (CameraOneLLTagCount > 0)) || ((CameraTwoLLAvgTagArea > TagAreaTrustThreshold) && (CameraTwoLLTagCount > 0)));                
            }
        } else if (CameraOneLLTagCount > CameraTwoLLTagCount) {
                Robot_Control_U.Vision_RobotPoseFieldSpace_X = CameraOnePose.X().value();
                Robot_Control_U.Vision_RobotPoseFieldSpace_Y = CameraOnePose.Y().value();
                Odometry_U.Vision_Gyro_Angle = CameraOnePose.Rotation().Z().convert<wpi::units::angle::degree>().value(); //Get the robot's orientation from the Limelight's pose estimation in degrees
                Odometry_U.Vision_Gyro_Angle_Status = !((CameraOneLLAvgTagArea > TagAreaTrustThreshold) && (CameraOneLLTagCount > 0));                
        } else if (CameraOneLLTagCount < CameraTwoLLTagCount) {
                Robot_Control_U.Vision_RobotPoseFieldSpace_X = CameraTwoPose.X().value();
                Robot_Control_U.Vision_RobotPoseFieldSpace_Y = CameraTwoPose.Y().value();
                Odometry_U.Vision_Gyro_Angle = CameraTwoPose.Rotation().Z().convert<wpi::units::angle::degree>().value(); //Get the robot's orientation from the Limelight's pose estimation in degrees
                Odometry_U.Vision_Gyro_Angle_Status = !((CameraTwoLLAvgTagArea > TagAreaTrustThreshold) && (CameraTwoLLTagCount > 0));                  
        }
        
        // Provide gyro angle reset value and status to Odometry to consider resetting the field coordinate gyro angle
        //Odometry_U.Vision_Gyro_Angle = CameraOneLLMeasurement.pose.Rotation().Degrees().value(); //Get the robot's orientation from the Limelight's pose estimation in degrees
        //Odometry_U.Vision_Gyro_Angle_Status = !((CameraOneLLAvgTagArea > TagAreaTrustThreshold) && (CameraOneLLTagCount > 0));

        // Robot Pose Relative to Tag
        auto targets = CameraOne.GetLatestResults().fiducialTargets;

        if (targets.size() >= 1) {
            auto pose = targets.at(0).targetPoseRobotSpace;
            Robot_Control_U.Vision_c1_AprilTag_Valid   = 1;
            Robot_Control_U.Vision_c1_AprilTag_X_m     = pose.X().value();
            Robot_Control_U.Vision_c1_AprilTag_Y_m     = pose.Y().value();
            Robot_Control_U.Vision_c1_AprilTag_Yaw_deg = pose.Rotation().Z().convert<wpi::units::angle::degree>().value();
        } else {
            Robot_Control_U.Vision_c1_AprilTag_Valid   = 0;
            Robot_Control_U.Vision_c1_AprilTag_X_m     = 0;
            Robot_Control_U.Vision_c1_AprilTag_Y_m     = 0;
            Robot_Control_U.Vision_c1_AprilTag_Yaw_deg = 0;
        }

        // Set object detection estimates to 0 since not detecting objects
        Robot_Control_U.Vision_c1_Object_Valid    = 0;
        Robot_Control_U.Vision_c1_Object_Area_pct = 0;
        Robot_Control_U.Vision_c1_Object_Hor_deg  = 0;
        Robot_Control_U.Vision_c1_Object_Ver_deg  = 0;

    /////////////////////////////////
    // OBJECT DETECTION PIPELINE
    /////////////////////////////////
    } else if (Current_Pipeline == 1)
    {
        // Set April tag data to 0
        Robot_Control_U.Vision_Num_Tags_Detected     = 0;
        Robot_Control_U.Vision_RobotPoseFieldSpace_X = 0;
        Robot_Control_U.Vision_RobotPoseFieldSpace_Y = 0;
        
        Robot_Control_U.Vision_c1_AprilTag_Valid   = 0;
        Robot_Control_U.Vision_c1_AprilTag_X_m     = 0;
        Robot_Control_U.Vision_c1_AprilTag_Y_m     = 0;
        Robot_Control_U.Vision_c1_AprilTag_Yaw_deg = 0;

        wpi::limelight::LimelightResults results = CameraOne.GetLatestResults();
        
        // Get object detection data
        if (results.HasTarget())
        {        
            
            Robot_Control_U.Vision_c1_Object_Valid    = 1;
            Robot_Control_U.Vision_c1_Object_Hor_deg  = (results.tx).value();
            Robot_Control_U.Vision_c1_Object_Ver_deg  = (results.ty).value();
            Robot_Control_U.Vision_c1_Object_Area_pct = results.targetAreaPercent;
        } else {
            Robot_Control_U.Vision_c1_Object_Valid    = 0;
            Robot_Control_U.Vision_c1_Object_Area_pct = 0;
            Robot_Control_U.Vision_c1_Object_Hor_deg  = 0;
            Robot_Control_U.Vision_c1_Object_Ver_deg  = 0;
        }

    /////////////////////////////////
    // UNEXPECTED PIPELINE
    /////////////////////////////////    

    } else {
        Robot_Control_U.Vision_Num_Tags_Detected = 0;        
        Robot_Control_U.Vision_RobotPoseFieldSpace_X = 0;
        Robot_Control_U.Vision_RobotPoseFieldSpace_Y = 0;

        Robot_Control_U.Vision_c1_AprilTag_Valid = 0;
        Robot_Control_U.Vision_c1_AprilTag_X_m = 0;
        Robot_Control_U.Vision_c1_AprilTag_Y_m = 0;
        Robot_Control_U.Vision_c1_AprilTag_Yaw_deg = 0;

        Robot_Control_U.Vision_c1_Object_Valid = 0;
        Robot_Control_U.Vision_c1_Object_Area_pct = 0;
        Robot_Control_U.Vision_c1_Object_Hor_deg = 0;
        Robot_Control_U.Vision_c1_Object_Ver_deg = 0;
    }
}

void Limelight::PostStepCallback() {}


