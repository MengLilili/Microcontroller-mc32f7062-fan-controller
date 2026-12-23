/******************************************************************************
;  *   	@型号	   	   	   	  : MC32F7062
;  *   	@创建日期             : 2021.04.13
;  *   	@公司/作者 	   	   	  : SINOMCU-FAE
;  *   	@晟矽微技术支持       : 2048615934
;  *   	@晟矽微官网           : http://www.sinomcu.com/
;  *   	@版权                 : 2021 SINOMCU公司版权所有.
;  *---------------------- 建议 ---------------------------------
;  *   	   	   	   	变量定义时使用全局变量	               	
******************************************************************************/
#ifndef USER
#define USER

#include "mc32-common.h"
#include "mc32F7062.h"

#define uchar     unsigned char
#define uint      unsigned int
#define u32       unsigned long int

/************************************************
   	   	   	IO   Define    	  Flag
************************************************/


#define    	p_swh            P11D//摇头灯
#define    	p_hig      	   	 P04D//高速灯
#define    	p_mid          	 P05D//中速灯
#define    	p_low          	 P06D//低速灯

     
#define    	p_k_pwr        	 P12D//开关键     	
#define    	p_k_tim        	 P13D//定时键
#define    	p_k_swh        	 P14D//摇头键
#define    	p_k_cls          P00D//风类键
#define    	p_k_spd        	 P03D//风速键


#define    	p_buz      	     P01D 
#define    	p_ir      	      P20D     

  
#define    	p_seg1         	 P16D // 
#define    	p_seg2         	 P15D //
#define    	p_seg3         	 P07D //
#define    	p_seg4         	 P02D //
#define    	p_com1         	 P21D //
#define    	p_com2         	 P17D //


/************************************************
   	   	   	  Define       	  Flag
************************************************/

uchar       fg_pwr_exe;  
   	   	   	
uchar      	fg_del_itv; 
uchar      	fg_del_sta; 
   	
uchar      	fg_buz_itv;
uchar       fg_buz_alw;
uchar      	fg_buz_tog;
uchar       buz_cnt;   

uchar      	fg_ir_head;     	   
uchar      	fg_ir_over;     	   	
uchar      	fg_ir_have; 
uchar       ir_buf;
uchar       port_buf;
uchar       ir_cnt;
uchar       ir_old;
uchar       ir_bit;
u32         ir_data;  	   	//32bit@4个字节

uint        ir_data0;
uint        ir_data1;
uint        ir_value;
uchar       ir_num;
uchar       ir_have;
uchar       ir_nohave;    	   	   	   

uchar      	fg_head_tog;    	   	   	  

//---每个按键按下的次数---
uchar      	fg_count_pwr;      	         
uchar      	fg_count_tim;      	   	   	   	   	 
uchar      	fg_count_swh;      	   	   	   	 
uchar      	fg_count_cls;  	   	   	
uchar      	fg_count_spd;      	   	

/************************************************
   	   	   	  Define       	  参数
************************************************/

uchar    T_10ms;//1ms
uint     T_1s;
uchar    T_1min;
uchar    T_1h;
uchar    T_2h;




//===============Global Function===============
void CLR_RAM(void);
void IO_Init(void);
void TIMER0_INT_Init(void);
void Sys_Init(void);
void delay(void);
void led(void);
void ir_read(void);
void ir_deal(void);



#endif

/**************************** end of file *********************************************/