/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Odometry.h
 *
 * Code generated for Simulink model 'Odometry'.
 *
 * Model version                  : 2.438
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Thu Dec 24 17:12:28 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM 7
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Odometry_h_
#define Odometry_h_
#ifndef Odometry_COMMON_INCLUDES_
#define Odometry_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                                 /* Odometry_COMMON_INCLUDES_ */

#include "Odometry_types.h"
#include "rtGetNaN.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block signals (default storage) */
typedef struct {
  real_T FL_Steer_Module_Angle;        /* '<S30>/Add1' */
  real_T FR_Steer_Module_Angle;        /* '<S31>/Add1' */
  real_T BL_Steer_Module_Angle;        /* '<S32>/Add1' */
  real_T BR_Steer_Module_Angle;        /* '<S33>/Add1' */
  real_T Gyro_Angle_Calibrated_deg;    /* '<S2>/Subtract1' */
  real_T Gyro_Angle_Field_rad;         /* '<S8>/Add1' */
  real_T Product6[2];                  /* '<S4>/Product6' */
  real_T Product6_k[2];                /* '<S3>/Product6' */
  real_T Gyro_Angle_rad;               /* '<S7>/Add1' */
  real_T Odom_Position_X;              /* '<S3>/Accumulator2' */
  real_T Odometry_X_global_est_ft;     /* '<S23>/meters to feet' */
  real_T Odometry_X_global_TEAR_ft;    /* '<S23>/Subtract' */
  real_T Odom_Position_Y;              /* '<S3>/Accumulator' */
  real_T Odometry_Y_global_est_ft;     /* '<S23>/meters to feet1' */
  real_T Odometry_Y_global_TEAR_ft;    /* '<S23>/Subtract1' */
  real_T loop_counter_odometry;        /* '<S1>/Sum' */
} B_Odometry_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T UD_DSTATE;                    /* '<S15>/UD' */
  real_T UD_DSTATE_i;                  /* '<S16>/UD' */
  real_T UD_DSTATE_iy;                 /* '<S17>/UD' */
  real_T UD_DSTATE_f;                  /* '<S18>/UD' */
  real_T TappedDelay_X[4];             /* '<S3>/Tapped Delay' */
  real_T TappedDelay1_X[4];            /* '<S3>/Tapped Delay1' */
  real_T DelayInput1_DSTATE;           /* '<S10>/Delay Input1' */
  real_T UnitDelay1_DSTATE;            /* '<S1>/Unit Delay1' */
  real_T UnitDelay2_DSTATE;            /* '<S1>/Unit Delay2' */
  real_T UnitDelay1_DSTATE_f;          /* '<S2>/Unit Delay1' */
  real_T UD_DSTATE_m;                  /* '<S25>/UD' */
  real_T UD_DSTATE_h;                  /* '<S14>/UD' */
  real_T Accumulator2_DSTATE;          /* '<S3>/Accumulator2' */
  real_T UnitDelay_DSTATE;             /* '<S23>/Unit Delay' */
  real_T Accumulator_DSTATE;           /* '<S3>/Accumulator' */
  real_T UnitDelay1_DSTATE_d;          /* '<S23>/Unit Delay1' */
  uint8_T UnitDelay_DSTATE_dk;         /* '<S2>/Unit Delay' */
  int8_T Accumulator2_PrevResetState;  /* '<S3>/Accumulator2' */
  int8_T Accumulator_PrevResetState;   /* '<S3>/Accumulator' */
} DW_Odometry_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  uint8_T GameState;                   /* '<Root>/GameState' */
  real_T IsBlueAlliance;               /* '<Root>/IsBlueAlliance' */
  real_T Gyro_Angle;                   /* '<Root>/Gyro_Angle' */
  real_T FrontLeft_Drive_Motor_Rev;    /* '<Root>/FrontLeft_Drive_Motor_Rev' */
  real_T FrontRight_Drive_Motor_Rev;   /* '<Root>/FrontRight_Drive_Motor_Rev' */
  real_T BackLeft_Drive_Motor_Rev;     /* '<Root>/BackLeft_Drive_Motor_Rev' */
  real_T BackRight_Drive_Motor_Rev;    /* '<Root>/BackRight_Drive_Motor_Rev' */
  real_T FrontLeft_Steer_Rev;          /* '<Root>/FrontLeft_Steer_Rev' */
  real_T FrontRight_Steer_Rev;         /* '<Root>/FrontRight_Steer_Rev' */
  real_T BackLeft_Steer_Rev;           /* '<Root>/BackLeft_Steer_Rev' */
  real_T BackRight_Steer_Rev;          /* '<Root>/BackRight_Steer_Rev' */
  real_T FrontLeft_Turn_Offset;        /* '<Root>/FrontLeft_Turn_Offset' */
  real_T FrontRight_Turn_Offset;       /* '<Root>/FrontRight_Turn_Offset' */
  real_T BackLeft_Turn_Offset;         /* '<Root>/BackLeft_Turn_Offset' */
  real_T BackRight_Turn_Offset;        /* '<Root>/BackRight_Turn_Offset' */
  real_T FrontLeft_Drive_Motor_Speed; /* '<Root>/FrontLeft_Drive_Motor_Speed' */
  real_T FrontRight_Drive_Motor_Speed;
                                     /* '<Root>/FrontRight_Drive_Motor_Speed' */
  real_T BackLeft_Drive_Motor_Speed;   /* '<Root>/BackLeft_Drive_Motor_Speed' */
  real_T BackRight_Drive_Motor_Speed; /* '<Root>/BackRight_Drive_Motor_Speed' */
  real_T Vision_Gyro_Angle;            /* '<Root>/Vision_Gyro_Angle' */
  boolean_T Vision_Gyro_Angle_Status;  /* '<Root>/Vision_Gyro_Angle_Status' */
  real_T Auto_Initial_Gyro_Angle;      /* '<Root>/Auto_Initial_Gyro_Angle' */
} ExtU_Odometry_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T Gyro_Angle_Field_rad;         /* '<Root>/Gyro_Angle_Field_rad' */
  real_T Gyro_Angle_rad;               /* '<Root>/Gyro_Angle_rad' */
  real_T FL_Steer_Module_Angle;        /* '<Root>/FL_Steer_Module_Angle' */
  real_T FR_Steer_Module_Angle;        /* '<Root>/FR_Steer_Module_Angle' */
  real_T BL_Steer_Module_Angle;        /* '<Root>/BL_Steer_Module_Angle' */
  real_T BR_Steer_Module_Angle;        /* '<Root>/BR_Steer_Module_Angle' */
  real_T Odom_Position_X;              /* '<Root>/Odom_Position_X' */
  real_T Odom_Position_Y;              /* '<Root>/Odom_Position_Y' */
  real_T Odom_Delta_X;                 /* '<Root>/Odom_Delta_X' */
  real_T Odom_Delta_Y;                 /* '<Root>/Odom_Delta_Y' */
  real_T Robot_Velocity_X;             /* '<Root>/Robot_Velocity_X' */
  real_T Robot_Velocity_Y;             /* '<Root>/Robot_Velocity_Y' */
} ExtY_Odometry_T;

/* Real-time Model Data Structure */
struct tag_RTM_Odometry_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_Odometry_T Odometry_B;

/* Block states (default storage) */
extern DW_Odometry_T Odometry_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_Odometry_T Odometry_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_Odometry_T Odometry_Y;

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern real_T Gyro_Calibration_Default;/* Variable: Gyro_Calibration_Default
                                        * Referenced by:
                                        *   '<S2>/Constant7'
                                        *   '<S2>/Unit Delay1'
                                        */
extern real_T Gyro_Calibration_Reset_Flag;/* Variable: Gyro_Calibration_Reset_Flag
                                           * Referenced by: '<S2>/Constant3'
                                           */
extern real_T Odometry_IC_X;           /* Variable: Odometry_IC_X
                                        * Referenced by: '<S1>/Constant'
                                        */
extern real_T Odometry_IC_Y;           /* Variable: Odometry_IC_Y
                                        * Referenced by: '<S1>/Constant1'
                                        */
extern real_T Odometry_Reset_IC;       /* Variable: Odometry_Reset_IC
                                        * Referenced by: '<S3>/Constant'
                                        */
extern real_T Odometry_X_Y_TEAR;       /* Variable: Odometry_X_Y_TEAR
                                        * Referenced by: '<S23>/Constant'
                                        */
extern real_T RobotMaxV_GyroReset;     /* Variable: RobotMaxV_GyroReset
                                        * Referenced by: '<S2>/Constant8'
                                        */

/* Model entry point functions */
extern void Odometry_initialize(void);
extern void Odometry_step(void);
extern void Odometry_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Odometry_T *const Odometry_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S1>/Data Type Conversion' : Eliminate redundant data type conversion
 * Block '<S3>/Signal Copy' : Eliminate redundant signal conversion block
 * Block '<S3>/Signal Copy1' : Eliminate redundant signal conversion block
 * Block '<S3>/Signal Copy2' : Eliminate redundant signal conversion block
 * Block '<S3>/Signal Copy3' : Eliminate redundant signal conversion block
 * Block '<S4>/Signal Copy' : Eliminate redundant signal conversion block
 * Block '<S4>/Signal Copy1' : Eliminate redundant signal conversion block
 * Block '<S4>/Signal Copy2' : Eliminate redundant signal conversion block
 * Block '<S4>/Signal Copy3' : Eliminate redundant signal conversion block
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'Odometry'
 * '<S1>'   : 'Odometry/Odometry'
 * '<S2>'   : 'Odometry/Odometry/Gyro_Angles'
 * '<S3>'   : 'Odometry/Odometry/Odometry'
 * '<S4>'   : 'Odometry/Odometry/Robot Velocity'
 * '<S5>'   : 'Odometry/Odometry/Steer_Module_Offset_Adjustments'
 * '<S6>'   : 'Odometry/Odometry/Gyro_Angles/Active game state is Auto'
 * '<S7>'   : 'Odometry/Odometry/Gyro_Angles/Angle Modulus1'
 * '<S8>'   : 'Odometry/Odometry/Gyro_Angles/Angle Modulus2'
 * '<S9>'   : 'Odometry/Odometry/Gyro_Angles/Degrees to Radians'
 * '<S10>'  : 'Odometry/Odometry/Gyro_Angles/Detect Increase'
 * '<S11>'  : 'Odometry/Odometry/Gyro_Angles/Previous active game state was not Auto'
 * '<S12>'  : 'Odometry/Odometry/Gyro_Angles/Radians to Degrees'
 * '<S13>'  : 'Odometry/Odometry/Gyro_Angles/Radians to Degrees1'
 * '<S14>'  : 'Odometry/Odometry/Odometry/Difference'
 * '<S15>'  : 'Odometry/Odometry/Odometry/Difference1'
 * '<S16>'  : 'Odometry/Odometry/Odometry/Difference3'
 * '<S17>'  : 'Odometry/Odometry/Odometry/Difference4'
 * '<S18>'  : 'Odometry/Odometry/Odometry/Difference5'
 * '<S19>'  : 'Odometry/Odometry/Odometry/Polar to Cartesian'
 * '<S20>'  : 'Odometry/Odometry/Odometry/Polar to Cartesian1'
 * '<S21>'  : 'Odometry/Odometry/Odometry/Polar to Cartesian2'
 * '<S22>'  : 'Odometry/Odometry/Odometry/Polar to Cartesian3'
 * '<S23>'  : 'Odometry/Odometry/Odometry/Tear for validation testing'
 * '<S24>'  : 'Odometry/Odometry/Odometry/Tear for validation testing/Compare To Zero'
 * '<S25>'  : 'Odometry/Odometry/Robot Velocity/Difference'
 * '<S26>'  : 'Odometry/Odometry/Robot Velocity/Polar to Cartesian'
 * '<S27>'  : 'Odometry/Odometry/Robot Velocity/Polar to Cartesian1'
 * '<S28>'  : 'Odometry/Odometry/Robot Velocity/Polar to Cartesian2'
 * '<S29>'  : 'Odometry/Odometry/Robot Velocity/Polar to Cartesian3'
 * '<S30>'  : 'Odometry/Odometry/Steer_Module_Offset_Adjustments/Angle Modulus'
 * '<S31>'  : 'Odometry/Odometry/Steer_Module_Offset_Adjustments/Angle Modulus1'
 * '<S32>'  : 'Odometry/Odometry/Steer_Module_Offset_Adjustments/Angle Modulus2'
 * '<S33>'  : 'Odometry/Odometry/Steer_Module_Offset_Adjustments/Angle Modulus3'
 */
#endif                                 /* Odometry_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
