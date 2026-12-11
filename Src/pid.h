/*This file has been prepared for Doxygen automatic documentation generation.*/
/*! \file *********************************************************************
 *
 * \brief Header file for pid.c.
 *
 * - File:               pid.h
 * - Compiler:           IAR EWAAVR 4.11A
 * - Supported devices:  All AVR devices can be used.
 * - AppNote:            AVR221 - Discrete PID controller
 *
 * \author               Atmel Corporation: http://www.atmel.com \n
 *                       Support email: avr@atmel.com
 *
 * $Name$
 * $Revision: 456 $
 * $RCSfile$
 * $Date: 2006-02-16 12:46:13 +0100 (to, 16 feb 2006) $
 *****************************************************************************/

#ifndef PID_H
#define PID_H

#include "stdint.h"

#define SCALING_FACTOR  128

#define PID_IO_type int16_t
#define PID_type int32_t

/*! \brief Maximum values
 *
 * Needed to avoid sign/overflow problems
 */
// Maximum value of variables
#define MAX_INT         INT16_MAX
#define MAX_LONG        INT32_MAX
#define MAX_PID_TERM    4194176		//MAX_LONG	INT16_MAX*SCALING_FACTOR
#define MAX_PID_IO      INT16_MAX

// Boolean values
//#define FALSE           0
//#define TRUE            1

/*! \brief PID Status
 *
 * Setpoints and data used by the PID control algorithm
 */
typedef struct PID_DATA{
  //! Last process value, used to find derivative of process value.
  PID_type lastProcessValue;
  //! Summation of errors, used for integrate calculations
  PID_type sumError;
  //! The Proportional tuning constant, multiplied with SCALING_FACTOR
  PID_type P_Factor;
  //! The Integral tuning constant, multiplied with SCALING_FACTOR
  PID_type I_Factor;
  //! The Derivative tuning constant, multiplied with SCALING_FACTOR
  PID_type D_Factor;
  //! Maximum allowed error, avoid overflow
  PID_type maxError;
  //! Maximum allowed sumerror, avoid overflow
  PID_type maxSumError;
  //! Maximum allowed deltaerror, avoid overflow
  PID_type maxDeltaError;
} pidData_t;


void pid_Init(PID_IO_type p_factor, PID_IO_type i_factor, PID_IO_type d_factor, struct PID_DATA *pid);
PID_IO_type pid_Controller(PID_IO_type setPoint, PID_IO_type processValue, struct PID_DATA *pid_st);
void pid_Reset_Integrator(pidData_t *pid_st);

#endif
