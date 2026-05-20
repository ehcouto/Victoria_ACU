/**
 * @page page_requirements Requirements
 *
 * @section    Requirements Requirements
 *
 *	<table>
 *	<caption> Requirements traceability </caption>
 *	<tr><th>#	<th >Sw Architecture Requirement	<th>object
 *	<tr><td>1	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_1a925bfa54f54265820ac26e65fe0fcf?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241748: SRWashPumpDoorOpenCheck is a module of HblDish that monitors whether Wash Pump is working and the door is open through Low level input.</a>
		<td>SRWashPumpDoorOpenCheck.c <p>
			SRWashPumpDoorOpenCheck.h
 *	<tr><td>2	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_561bb2048fd9496cabd7637bbcd356f4?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241748: SRWashPumpDoorOpenCheck shall ensure data integrity</a>
 *		<td>SRWashPumpDoorOpenCheck__Initialize() <p>
 *			SRWashPumpDoorOpenCheck__Handler()
 *	<tr><td>3
 *		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_dd0b2a6d2a9741118b3f66281fcbe363?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241754: SRWashPumpDoorOpenCheck marks entry/exit points: initialization marks entry point; Handler marks entry/exit point</a>
 *		<td>SRWashPumpDoorOpenCheck__Initialize() <p>
 *			SRWashPumpDoorOpenCheck__Handler()
 *	<tr><td>4
 *		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_a5c72116b4f44c619f032815dea9a80c?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241747: SRWashPumpDoorOpenCheck shall realize SRCHECK_HOOK_TYPE interface </a>
 *		<td>SRWashPumpDoorOpenCheck__Initialize() <p>
 *			SRWashPumpDoorOpenCheck__Handler() <p>
 *			SRWashPumpDoorOpenCheck__IssueCmd() <p>
 *			SRWashPumpDoorOpenCheck__GetStatus() <p>
 *			SRWashPumpDoorOpenCheck__GetTimer()
 *	<tr><td>5	<td><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_8ca29b0e77d9413fad96722de77b9692?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241755:  </a>
			<div>The entry point of the module initializes the state of the module after reset depending on the type of the reset:</div>
			<ul>
				<li>after cold reset the module is initialized in normal operating mode (idle);
				<li>after warm reset module state is resumed, unless integrity check fails.
			</ul>
 *		<td>SRWashPumpDoorOpenCheck__Initialize()
 *	<tr><td>6	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_cdf29e55c62f416483d1b1b79c5056da?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241756: Depending on the WashPumpDoorOpenCheck behavior and on the state machine state, SRWashPumpDoorOpenCheck generates the event to enter or exit safe state.</a>
 *		<td>SRWashPumpDoorOpenCheck.c <p>
			SRWashPumpDoorOpenCheck.h

 *
 */


