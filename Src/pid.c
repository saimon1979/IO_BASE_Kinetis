/*This file has been prepared for Doxygen automatic documentation generation.*/
/*! \file *********************************************************************
 *
 * \brief General PID implementation for AVR.
 *
 * Discrete PID controller implementation. Set up by giving P/I/D terms
 * to Init_PID(), and uses a struct PID_DATA to store internal values.
 *
 * - File:               pid.c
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

#include "pid.h"
#include "stdint.h"

/*! \brief Initialisation of PID controller parameters.
 *
 *  Initialise the variables used by the PID algorithm.
 *
 *  \param p_factor  Proportional term.
 *  \param i_factor  Integral term.
 *  \param d_factor  Derivate term.
 *  \param pid  Struct with PID status.
 */
void pid_Init(PID_IO_type p_factor, PID_IO_type i_factor, PID_IO_type d_factor, struct PID_DATA *pid)
// Set up PID controller parameters
{
  // Start values for PID controller
  //pid->sumError = 0;
  //pid->lastProcessValue = 0;
  // Tuning constants for PID loop
  pid->P_Factor = (((PID_type)p_factor*(PID_type)SCALING_FACTOR)/1L);
  pid->I_Factor = (((PID_type)i_factor*(PID_type)SCALING_FACTOR)/100L);
  pid->D_Factor = (((PID_type)d_factor*(PID_type)SCALING_FACTOR)/1L);
  // Limits to avoid overflow
  pid->maxError = MAX_PID_TERM / (pid->P_Factor + 1);
  pid->maxSumError = MAX_PID_TERM / (pid->I_Factor + 1);
  pid->maxDeltaError = MAX_PID_TERM / (pid->D_Factor + 1);
}


/*! \brief PID control algorithm.
 *
 *  Calculates output from setpoint, process value and PID status.
 *
 *  \param setPoint  Desired value.
 *  \param processValue  Measured value.
 *  \param pid_st  PID status struct.
 */
PID_IO_type pid_Controller(PID_IO_type setPoint, PID_IO_type processValue, struct PID_DATA *pid_st)
{
  PID_type error, p_term, d_term;
  PID_type i_term=0, ret, temp;

  error = (PID_type)setPoint - (PID_type)processValue;

  // Calculate Pterm and limit error overflow
  if (error > pid_st->maxError){
    p_term = MAX_PID_TERM;
  }
  else if (error < -pid_st->maxError){
    p_term = -MAX_PID_TERM;
  }
  else{
    p_term = pid_st->P_Factor * error;
  }

  //if((error>0)^((setPoint-pid_st->lastProcessValue)>0)) pid_st->sumError=0;	//Mod290611
  // Calculate Iterm and limit integral runaway
  if(pid_st->I_Factor)
	  {
	  temp = pid_st->sumError + error;
	  if(temp > pid_st->maxSumError){
		i_term = MAX_PID_TERM;
		pid_st->sumError = pid_st->maxSumError;
	  }
	  else if(temp < -pid_st->maxSumError){
		i_term = -MAX_PID_TERM;
		pid_st->sumError = -pid_st->maxSumError;
	  }
	  else{
		pid_st->sumError = temp;
		i_term = pid_st->I_Factor * pid_st->sumError;
	  }
  }
  // Calculate Dterm
  temp = (pid_st->lastProcessValue - (PID_type)processValue);
  if (error > pid_st->maxDeltaError){
    d_term = MAX_PID_TERM;
  }
  else if (error < -pid_st->maxDeltaError){
    d_term = -MAX_PID_TERM;
  }
  else{
    d_term = pid_st->D_Factor * temp;
  }

  pid_st->lastProcessValue = (PID_type)processValue;

  ret = (p_term + i_term + d_term) / SCALING_FACTOR;
  if(ret > MAX_PID_IO){
    ret = MAX_PID_IO;
  }
  else if(ret < -MAX_PID_IO){
    ret = -MAX_PID_IO;
  }

  return((PID_IO_type)ret);
}

/*! \brief Resets the integrator.
 *
 *  Calling this function will reset the integrator in the PID regulator.
 */
void pid_Reset_Integrator(pidData_t *pid_st)
{
  pid_st->sumError = 0;
}
