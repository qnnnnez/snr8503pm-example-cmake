/*******************************************************************************
 * 版权所有 (C)2015, SNANER SEMICONDUCTOR Co.ltd
 *
 * 文件名称： Main.c
 * 文件标识：
 * 内容摘要： 工程主代码
 * 其它说明： 无
 * 当前版本： V 1.0
 * 作    者：   Li
 * 完成日期： 2020年8月5日
 *
 * 修改记录1：
 * 修改日期：2020年8月16日
 * 版 本 号：V 1.0
 * 修 改 人：  Li
 * 修改内容：创建
 *
 *******************************************************************************/
#include "main.h"
#include "PID.h"
#include "MC_Drive.h"
#include "SpeedRamp.h"
#include "motor_structure.h"
#include "M1_StateMachine.h"
#include "UR_Ctrl.h"


/*******************************************************************************
 函数名称：    int main(void)
 功能描述：    主程序入口
 输入参数：    无
 输出参数：    无
 返 回 值：    无
 其它说明：
 修改日期      版本号          修改人            修改内容
 -----------------------------------------------------------------------------
 2020/8/5      V1.0             Li          创建
 *******************************************************************************/

int main(void)
{
  SoftDelay(20000);      /* 延时等待硬件初始化稳定 20000--2.68ms*/  //  
  SoftDelay(20000);      /* 延时等待硬件初始化稳定 20000--2.68ms*/  //  	
	Hardware_init();			 /* 硬件初始化 */
	
	Init_Parameter();

	InitPI();
	sys_init();            /* 系统初始化 */

	MosTest();
	LED_ON
	
	////电位器门限低值，门限高值，输出最大值，输入最大值
	InitNormalization(VSP_START_VALUE,VSP_MAX_VALUE,MIN_PWM_DUTY,MAX_PWM_DUTY,&RP);
	InitNormalization(VSP_START_VALUE,VSP_MAX_VALUE,MOTOR_SPEED_MIN_RPM,MOTOR_SPEED_MAX_RPM,&SPEED_Cmd);
		
	// read CWCCW
	CWCCW_PowerOn();		
	
	for (;;)
	{
			Task_Scheduler();
	}
}


/*******************************************************************************
 函数名称：    void Task_Scheduler(void)
 功能描述：    按时间片任务调度函数
 修改日期      版本号          修改人            修改内容
 -----------------------------------------------------------------------------
 2022/5/30      V1.0                     创建
 *******************************************************************************/
void Task_Scheduler(void)
{
    if(User_sys.struTaskScheduler.bTimeCnt1ms >= SLOWLOOP_1ms_CNT_LOAD)
    {   
			/* 1毫秒事件，任务调度 */
			User_sys.struTaskScheduler.bTimeCnt1ms = 0;
			
			// Speed command Input
			Motor_1M1st.USER.u16VSP_filt_value = procHander((u16) User_sys.BLDC_SensorlessCtr.nSpeed_ADC);		/* Speed command */
			VSP_Control_Motor();		/* Speed command to RPM */ 		
			
			// 电压保护检测
			Vol_protect();											
			
			// 堵转检测
			Motor_Block_Protect();
			
			// 限最大电流
			Current_Limit();
							
			/* 分级限流保护 */
			OVER_current_protect(); 
			
			// MOS 温度保护
			MOS_TEMP_protect();
			
			/* 电机转向设定 */
			CWCCW_ReadIO();			
			
			/*  Statemachine */
			sM1_STATE[e1M1_MainState]();			
			
		  //ICP_Loader();	 	
    }  

    if( User_sys.struTaskScheduler.nTimeCnt10ms >= SLOWLOOP_10ms_CNT_LOAD )
    {   /* 10毫秒事件，任务调度 */
        User_sys.struTaskScheduler.nTimeCnt10ms = 0;
			
		/* 电机LED指示 */
		Motor_LED_DISP();

		u8 old_cwccw = CWCCW_bIOInput;
		CWCCW_ReadIO();
		u8 new_cwccw = CWCCW_bIOInput;
		if (old_cwccw != new_cwccw) {
			// 电机转向改变
			// 进入停机状态，等待 1s 时间，这段时间内要屏蔽电位器的值
			Motor_1M1st.USER.cwccw_wait_cnt = 100;    // 这个代码块10ms运行一次，所以这里计数100次，就是1s时间
		}

		if (Motor_1M1st.USER.cwccw_wait_cnt > 0) {
			// 倒计时等待
			--Motor_1M1st.USER.cwccw_wait_cnt;
			if (Motor_1M1st.USER.cwccw_wait_cnt == 0) {
				// 等待时间结束，重置正反转变量
				variable_reset();
			}
		}
	}
		
    if( User_sys.struTaskScheduler.nTimeCnt100ms >= SLOWLOOP_100ms_CNT_LOAD )
		{
			User_sys.struTaskScheduler.nTimeCnt100ms = 0;
		}			
		#if (UART0_FUNCTION == ENABLE_FUNCTION)
		UartDealRX();
		UartDealTX();
		#endif
}



/************************ (C) COPYRIGHT SNANER SEMICONDUCTOR **********************/
/* ------------------------------END OF FILE------------------------------------ */
