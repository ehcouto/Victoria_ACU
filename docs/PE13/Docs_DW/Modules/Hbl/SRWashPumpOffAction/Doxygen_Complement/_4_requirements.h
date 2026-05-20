/**
 * @page page_requirements Requirements
 *
 * @section    Requirements Requirements
 *
 *	<table>
 *	<caption> Requirements traceability </caption>
 *	<tr><th>#	<th >Sw Architecture Requirement	<th>object
 *	<tr><td>1	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_45add0cb51c14fbbb719696c37b838ed?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241662: SRWashPumpOffAction  is a module of HblDish whose task is to make request to SRMotorSafetyMgr to turn off the Wash pump</a>
		<td>SRWashPumpOffAction.c <p>
			SRWashPumpOffAction.h
 *	<tr><td>2	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_3d7a54b00ed14a77ba8ea3966943b7f1?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241666: SRWashPumpOffAction shall ensure data integrity</a>
 *		<td>SRWashPumpOffAction__Initialize() <p>
 *			SRWashPumpOffAction__Handler()
 *	<tr><td>3	<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_75154f73d0d34fcca46e3d9e7ee73781?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241665: SRWashPumpOffAction marks entry/exit points</a>
 *		<td>SRWashPumpOffAction__Initialize() <p>
 *		SRWashPumpOffAction__Handler()<p>
*		SRWashPumpOffAction__Start()<p>
*		SRWashPumpOffAction__Stop()
 *	<tr><td>4	<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_76d6e48c04de4ba7bf29c106075e524c?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241664: SRWashPumpOffAction shall resume its state after warm reset </a>
 *		<td>SRWashPumpOffAction__Initialize()
 *	<tr><td>5	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_e3bc513f045d456d94fe074a5ce9e4e8?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241663: SRWashPumpOffAction shall realize SRACTION_HOOK_TYPE</a>
 *		<td>SRWashPumpOffAction__Initialize()<p>
 *			SRWashPumpOffAction__Handler()<p>
 *			SRWashPumpOffAction__Start()<p>
 *			SRWashPumpOffAction__Stop()<p>
 *			SRWashPumpOffAction__GetStatus()</p>
 *	<tr><td>6	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_3fbe36269b40420094a926bc93ba516d?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241667: Start allows to enable the algorithm: disable the Wash pump with the current priority of the module</a>
 *		<td>SRWashPumpOffAction__Start()
 *	<tr><td>7	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_2501ea1aaf9d49bf962bb2ce461ca245?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241668: Stop allows the module to return to normal operating mode.</a>
 *		<td>SRWashPumpOffAction__Stop()
 *	<tr><td>8	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_59a2986a08704337ba37df04ccd024ea?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241671: If Start is called during normal operating mode (IDLE) algorithm is enabled; otherwise module is not affected.</a>
 *		<td>SRWashPumpOffAction__Start()<p>
 *		SRWashPumpOffAction__Handler()
 *	<tr><td>9	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_b7d5e3b68ee7405ba030ab2d644b991c?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241672: If Stop is called during normal operating mode, module is not affected; otherwise algoritm is terminated.</a>
 *		<td>SRWashPumpOffAction__Stop()<p>
 *		SRWashPumpOffAction__Handler()
  *	<tr><td>10	
		<td class="leftcolumn"><a href="https://rm.whirlpool.oncloudone.com/rm/resources/MB_81b155927dc841a3b54fa4b01ec9d52e?oslc_config.context=https%3A%2F%2Frm.whirlpool.oncloudone.com%2Frm%2Fcm%2Fstream%2F_qZzlsCEkEea1esD_TUzLUg">1241670: During normal operating mode, algorithm is disabled.</a>
 *		<td>SRWashPumpOffAction__Handler()
 *
 */


