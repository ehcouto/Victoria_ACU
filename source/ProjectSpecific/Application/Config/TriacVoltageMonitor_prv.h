/*
 * TriacVoltageMonitor_prv.h
 *
 *  Created on: 11 mar 2022
 *      Author: WAZNYP
 */

#ifndef SOURCE_PROJECTSPECIFIC_APPLICATION_CONFIG_TRIACVOLTAGEMONITOR_PRV_H_
#define SOURCE_PROJECTSPECIFIC_APPLICATION_CONFIG_TRIACVOLTAGEMONITOR_PRV_H_

//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --



#define TRIAC_V_DIAG_AC_LINE_FEATURE	(DISABLED)

#define GET_ACTUAL_VOLTAGE				TriacVoltage_Data.Dc_Voltage_Sampled

#define AC_LINE_MEASUREMENT_PRESENT		(TRUE)

#define LOW_EDGE_110V_RANGE				(135)//(96)
#define HIGH_EDGE_110V_RANGE			(204)//(144)
#define LOW_EDGE_220V_RANGE				(264)//(176 -249)(187 -264)(196 - 277)
#define HIGH_EDGE_220V_RANGE			(373)//(264)

#endif /* SOURCE_PROJECTSPECIFIC_APPLICATION_CONFIG_TRIACVOLTAGEMONITOR_PRV_H_ */
