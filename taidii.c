#include"user.h"
/************************************************
;  *    @函数名          : CLR_RAM
;  *    @说明            : 清RAM
;  *    @输入参数        :
;  *    @返回参数        :
;  ***********************************************/
void CLR_RAM()
{
    for (FSR0 = 0; FSR0 < 0xff; FSR0++)
    {
        INDF0 = 0;
    }
    FSR0 = 0xFF;
    INDF0 = 0;
}
/************************************************
;  *    @函数名            : IO_Init
;  *    @说明              : IO初始化
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void IO_Init()
{
   	//设置端口初始值
    IOP0 = 0;
    IOP1 = 0;
    IOP2 = 0;

   	//设置端口输入输出模式      1为输出  0为输入
    OEP0 = 0b11110110; //P03/P00输入
    OEP1 = 0b11100011; //P12/P13/P14输入
    OEP2 = 0xff; //out

   	//设置端口输入上拉使能     1为设置上拉  0不设置为上拉
    PUP0 = 0b00001001;//P03/P00上拉
    PUP1 = 0b00011100;//P12/P13/P14上拉
    PUP2 = 0x00;

   	//设置端口下拉使能          1为设置下拉  0不设置为下拉
    PDP0 = 0x00;
    PDP1 = 0x00;
    PDP2 = 0x00;
}
/************************************************
;  *    @函数名            : TIMER0_INT_Init
;  *    @说明              :
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void TIMER0_INT_Init()
{
    T0CR = 0b00000110;   //CPU,64频   0x06 4mhz/64   16us

    T0CNT = 125-1;//250-1
    T0LOAD =125-1; //1ms
    T0EN = 1;//使能定时器0
    T0IE = 1;//使能中断

   	T_10ms=0;
   	T_1s=0;
   	T_1min=0;
   	T_1h=0;
}
/************************************************
;  *    @函数名            : Sys_Init
;  *    @说明              : 系统初始化
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void Sys_Init()
{
    GIE = 0;
    CLR_RAM();
    IO_Init();
   	TIMER0_INT_Init();
   	
   	fg_count_pwr=1;
   	fg_count_spd=1;
   	fg_count_swh=1;
   	fg_count_tim=1;

   	fg_pwr_exe=1; 

    GIE = 1;
}

/************************************************
;  *    @Function Name       : buz_sing(void)
;  *    @Description         : 蜂鸣器翻转频率
;  *    @IN_Parameter      	 : 
;  *    @Return parameter    :
;  ***********************************************/
void  buz_sing(void)   	   	
{
   	if(fg_buz_alw) 	
   	{
   	   	if(!fg_buz_tog)
   	   	{
   	   	   	fg_buz_tog=1;
   	   	   	p_buz=1;  
   	   	}
   	   	else
   	   	{
   	   	   	fg_buz_tog=0;
   	   	   	p_buz=0;
   	   	}  	   	
   	}
}
/************************************************
;  *    @Function Name       : buz_init(void)
;  *    @Description         : 蜂鸣器初始化
;  *    @IN_Parameter      	 : 
;  *    @Return parameter    :
;  ***********************************************/
void  buz_init(void)
{
   	fg_buz_alw=1;
   	fg_buz_tog=0; 
   	buz_cnt=10;
}

/************************************************
;  *    @Function Name       : buz_ctrl(void)
;  *    @Description         : 蜂鸣器控制函数
;  *    @IN_Parameter      	 : 
;  *    @Return parameter    :
;  ***********************************************/
void  buz_ctrl(void)
{
   	if(fg_buz_itv)
   	{
   	   	fg_buz_itv=0;  	   	//10ms time up
   	   	buz_cnt--;
   	   	if(0==buz_cnt)
   	   	{
   	   	   	buz_cnt=10;
   	   	   	fg_buz_alw=0;  	   	   	   	   	   	   	   	
   	   	   	p_buz=0;   	   	//鸣叫结束
   	   	}  	
   	}
}
/************************************************
;  *    @Function Name       : delay()
;  *    @Description         : 延时处理函数
;  *    @IN_Parameter      	 : 
;  *    @Return parameter    :
;  ***********************************************/
void delay(void)
{
   	if(fg_del_itv==1)
   	{
   	   	fg_del_itv=0;
   	   	if(fg_del_sta==1)
   	   	{
   	   	   	T_1s++;
   	   	   	if(T_1s==100)//1s延时
   	   	   	{
   	   	   	   	  T_1s=0;
       	   	   	   	T_1min++;
   	   	   	   	  p_seg3=0;
           	   	   	if(T_1min==30)//1min延时
           	   	   	{
           	   	   	   	T_1min=0;
   	   	   	   	   	  p_com1=1;
           	   	   	   	T_1h++;
               	   	   	if(T_1h==2)//1h延时
               	   	   	{
   	   	   	   	   	   	  p_seg4=0;
               	   	   	   	T_1h=0;
               	   	   	   	
               	   	   	}
           	   	   	}
   	   	   	}
   	   	}
   	}      	   	   	
}

/************************************************
;  *    @Function Name       : ir_read(void)
;  *    @Description         : 红外读取函数
;  *    @IN_Parameter      	 : 
;  *    @Return parameter    :
;  ***********************************************/
void  ir_read(void)
{  	   	
   	   	ir_cnt++;
   	   	
   	   	ir_buf=IOP0;
   	   	ir_buf&=0B00000010;	   	//取P01端口状态
   	   	
   	   	if(ir_buf^port_buf)
   	   	     {
   	   	   	   	if(p_ir)
   	   	   	   	   	port_buf=0x02;
   	   	   	   	else
   	   	   	   	   	port_buf=0x00; 	   	   
   	   	   	   	   	
   	   	   	   	ir_old=ir_cnt; 	   	//保存当前电平时长
   	   	   	   	ir_cnt=0;
   	   	   	   	
   	   	   	   	if(!fg_ir_head)	   	//码头判断
   	   	   	   	{  	   	
   	   	   	   	   	   	if(!fg_head_tog)
   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	if(p_ir)   	   	//高电平判断9ms高电平时长
   	   	   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	   	   	if((ir_old>=55)&&(ir_old<=90)) 	   	//9ms*70%~9ms*130%=6.3ms~11.7ms=6.3ms/125us~11.7ms/125us=50~93.6
   	   	   	   	   	   	   	   	   	   	{  	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	//红外数据接收信号时间长短与距离成反比,与供电电压成正比
   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	   	//电压默认不变,距离越长,信号越短，反之依然70%~130%容错范围
   	   	   	   	   	   	   	   	   	   	   	   	fg_head_tog=1; 	   	//9ms高电平时长@72
   	   	   	   	   	   	   	   	   	   	}  	
   	   	   	   	   	   	   	   	}
   	   	   	   	   	   	}
   	   	   	   	   	   	else
   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	if(!p_ir)  	   	//低电平判断高电平时长
   	   	   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	   	   	if((ir_old>=28)&&(ir_old<=44)) 	   	//4.5ms*70%~4.5ms*130%=3.15ms/125us~5.85ms/125us=25.2~46.8
   	   	   	   	   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	   	   	   	   	fg_ir_head=1;  	   	//4.5ms低电平时长@36
   	   	   	   	   	   	   	   	   	   	   	   	ir_bit=32; 	   	   	//32bit数据@4byte
   	   	   	   	   	   	   	   	   	   	   	   	ir_data=0; 	   	   	//数据值
   	   	   	   	   	   	   	   	   	   	}  	
   	   	   	   	   	   	   	   	   	   	else
   	   	   	   	   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	   	   	   	   	fg_head_tog=0; 	//
   	   	   	   	   	   	   	   	   	   	}  	
   	   	   	   	   	   	   	   	}
   	   	   	   	   	   	}  	
   	   	   	   	}  	   	
   	   	   	   	else
   	   	   	   	{  	   	//判断数据
   	   	   	   	   	   	
   	   	   	   	   	   	if(!p_ir)  	   	//低电平时长,不判断
   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	if((ir_old>=3)&&(ir_old<=17))  	   	//560us/125us*70%=3.1  	 1700us/125us*130%=17.68
   	   	   	   	   	   	   	   	{  	
   	   	   	   	   	   	   	   	   	   	
   	   	   	   	   	   	   	   	   	   	ir_data<<=1;   	   	//左移一位
   	   	   	   	   	   	   	   	   	   	
   	   	   	   	   	   	   	   	   	   	if(ir_old>=10) 	   	//(0.6ms+1.6ms)us/2/125us=8.8
   	   	   	   	   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	   	   	   	   	ir_data|=1;	//置高电平 	   	
   	   	   	   	   	   	   	   	   	   	}
   	   	   	   	   	   	   	   	   	   	
   	   	   	   	   	   	   	   	   	   	ir_bit--;
   	   	   	   	   	   	   	   	   	   	if(0==ir_bit)
   	   	   	   	   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	   	   	   	   	ir_bit=32;
   	   	   	   	   	   	   	   	   	   	   	   	fg_ir_over=1;  	   	//红外接收完毕,开始计时
   	   	   	   	   	   	   	   	   	   	   	   	fg_ir_head=0;

   	   	   	   	   	   	   	   	   	   	}  	
   	   	   	   	   	   	   	   	}  	
   	   	   	   	   	   	   	   	else
   	   	   	   	   	   	   	   	{
   	   	   	   	   	   	   	   	   	   	//数据接收错误
   	   	   	   	   	   	   	   	   	   	fg_ir_head =0;
   	   	   	   	   	   	   	   	   	   	fg_head_tog=0; 	
   	   	   	   	   	   	   	   	}  	
   	   	   	   	   	   	}
   	   	   	   	}  	   	   	
   	   	}
}
/************************************************
;  *    @Function Name       : ir_deal(void)
;  *    @Description         : 红外处理函数
;  *    @IN_Parameter      	 : 
;  *    @Return parameter    :
;  ***********************************************/

void  ir_deal(void)
{
   	   	if(fg_ir_over)
   	   	{
   	   	   	   	fg_ir_over=0;  	   	//红外接收完毕
   	   	   	   	
   	   	   	   	ir_data0=(ir_data>>16);	   	   	//得高16bit用户码
   	   	   	   	ir_data1=(uint)(ir_data);  	   	//强制转换得低16bit键值码
   	   	   	   	
   	   	   	   	if(0x00ff!=ir_data0)
   	   	   	   	   	return;
   	   	   	   	
   	   	   	   	if(0xa25d==ir_data1)
   	   	   	   	{
   //  	   	   	   	    p_mid=1;       	   	   	//1
   	   	   	   	} 
   	   	}  	
}
/************************************************
;  *    @Function Name       : key_scan(void)
;  *    @Description         : 按键处理函数
;  *    @IN_Parameter      	 : 
;  *    @Return parameter    :
;  ***********************************************/
void  key_scan(void)
{
   	if(!p_k_pwr)//开关键 
    {  	
   	   	buz_init();  
       	if(fg_count_pwr==1)//开机
        {
   	   	   	fg_count_pwr=0;//计数置0 再次按下按键后开机
   	   	   	p_com1=1;
   	   	   	p_com2=0;
   	   	   	p_seg2=1;//中风灯亮
   	   	    fg_pwr_exe=0;//标志位给0
        }
   	   	else//待机  所有指示灯都清0
        {
   	   	   	p_seg1=0;
   	   	   	p_seg2=0;
   	   	   	p_seg3=0;
   	   	   	p_seg4=0;
   	   	   	p_low=0;
   	   	   	p_mid=0;
   	   	   	p_hig=0;
   	   	   	fg_pwr_exe=1;
   	   	   	fg_count_pwr=1;//计数置1 再次按下按键后开机
        }
   	   	while(p_k_pwr==0);
   	}
    if(!(p_k_spd||fg_pwr_exe))//风速键
    {
        buz_init(); 
       	p_seg1=0;
       	p_seg3=0;
       	p_seg4=0;
       	p_low=0;
        p_mid=0;
        p_hig=0;//除开关键指示灯外，其他指示灯全部清0
        switch(fg_count_spd)
        {
           	case 1:p_low=0;p_mid=0;p_hig=1;fg_count_spd++;break;//第一次按下，高速亮，计数加1
           	case 2:p_mid=0;p_hig=0;p_low=1;fg_count_spd++;break;//第二次按下，低速亮，计数加1
           	case 3:p_hig=0;p_low=0;p_mid=1;fg_count_spd=1;break;//第三次按下，中速亮，计数置1
        }
        while(p_k_spd==0);//判断按键是否松开 
    }
    if(!(p_k_swh||fg_pwr_exe))//摇头键 
   	{
   	   	buz_init(); 
   	   	p_seg1=0;
       	p_seg3=0;
   	   	p_seg4=0;
   	   	p_low=0;
   	    p_mid=0;
   	   	p_hig=0;
        if(fg_count_swh==1)
        {
   	   	   	fg_count_pwr=0;//计数置0 再次按下按键后开机
        }
   	   	  else
        {              	   	   	   	
       	       	fg_count_swh=1;
        }
        while(p_k_swh==0);//判断按键是否松开 
    }
    if(!(p_k_tim||fg_pwr_exe))//定时键
    {
   	   	fg_del_sta=1;
   	    buz_init(); 
   	   	p_seg1=0;
   	   	p_seg3=0;
   	   	p_seg4=0;
   	   	p_low=0;
   	   	p_mid=0;
   	   	p_hig=0;//除开关键指示灯外，其他指示灯全部清0
   	   	switch(fg_count_tim)
        {
   	   	   	case 1:p_com2=1;p_com1=0;p_seg3=1;fg_count_tim++;break;         //第一次按下，定时器定时1h，1H亮，计数加1
   	   	   	case 2:p_com2=1;p_com1=0;p_seg3=0;p_seg4=1;fg_count_tim++;break;//第二次按下，定时器定时2h，2H亮，计数加1
   	   	   	case 3:p_com2=1;p_com1=1;p_seg3=0;p_seg4=0;fg_count_tim++;break;//第三次按下，定时器定时3h，计数加1
   	   	   	case 4:p_com1=1;p_com2=0;p_seg3=0;p_seg4=1;fg_count_tim++;break;//第四次按下，定时器定时4h，4H亮，计数加1
   	   	   	case 5:p_com2=0;p_com1=1;p_seg3=0;p_seg4=0;fg_count_tim++;break;//第五次按下，定时器定时5h，计数加1
   	   	   	case 6:p_com2=0;p_com1=1;p_seg3=0;p_seg4=0;fg_count_tim++;break;//第六次按下，定时器定时6h，计数加1
   	   	   	case 7:p_com2=0;p_com1=1;p_seg3=0;p_seg4=0;fg_count_tim++;break;//第七次按下，定时器定时7h，计数加1
   	   	   	case 8:p_com2=0;p_com1=1;p_seg3=0;p_seg4=0;fg_count_tim=1;break;//第八次按下，定时器定时0h，计数置1
        }
   	   	while(p_k_tim==0);//判断按键是否松开  
    }
}
/************************************************
;  *    @函数名            : main
;  *    @说明              :主函数
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void main()  
{  	
   	Sys_Init();	
   	buz_init();    	   	
   	while(1)
   	{
   	   	ir_deal();
       	key_scan();
   	   	buz_ctrl(); 
   	   	delay();
   	}      	
}
/************************************************
;  *    @函数名            : interrupt
;  *    @说明              : 中断函数
;  *    @输入参数          :
;  *    @返回参数          :
;  ***********************************************/
void int_isr(void) __interrupt
{
   	GIE=0;
    if ((T0IF) && (T0IE))
    {
        T0IF = 0;
   	   	T_10ms++;
       	buz_sing();
   	   	ir_read();
   	   	if(T_10ms==5)
   	   	{
   	   	   	T_10ms=0;
   	   	   	fg_buz_itv=1;
   	   	   	fg_del_itv=1;
   	   	}  	   	       	   	
    }
   	GIE=1;
}