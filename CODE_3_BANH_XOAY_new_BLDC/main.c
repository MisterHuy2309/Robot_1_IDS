#include "stm32f4xx.h"
#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "FreeRTOS.h"
#include "task.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

#include "LID_HMI.h" 
#include "doc_tay_game.h"

#include "config.h"

#include "CODE_DK_3_BANH_XOAY.c"
#include "2025_TanCong.c"
#include "Quet_Nut.c"
                // Device header
										
#include "2025_CoCau_Robot.c"
#include "2025_CacHamKhac.c"
#include "All_Tu_Dong.c"

//#include "All_Function_Auto_2026.c"


///////////////////////////////////////////////
void DATA_SPEED_RUN_LOOP();

int main(void)
{ 
	
	
	
	//SystemInit();
/*
	H�M OUTPUT:
	-	GPIO_ToggleBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin) 											�AO TRANG THAI CUA CHAN
	-	GPIO_WriteBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, BitAction BitVal)       GHI TRANG THAI 0 HOAC 1 RA CHAN
	-	GPIO_ResetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)												GHI MUC 0 RA CHAN
	- GPIO_SetBits(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)													GHI MUC 1 RA CHAN
	HAM INPUT:
	-	GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)                 DOC TRANG THAI CUA NGO VAO
*/	
  Config_out_mode();//khai b�o ngo ra cua mot chan bat ky	
	Config_in_mode();//khai bao ngo v�o cua mot chan bat ky
/*
	C� 5 BO TIMER DE DOC ENCODER BANG TIMER
	HAM DOC ENCODER:
	- ENCODER = READ_ENCODER(TIMER)
	HAM RESET ENCODER:
	-	RESET_ENCODER(u8 TIMER)
*/
	Config_encoder_timer1();//doc encoder timer 1,  timer 2, timer 3, timer 5 
	Config_encoder_timer2_timer3();//doc encoder timer 1,  timer 2, timer 3, timer 5 
	Config_encoder_timer4();//cai dat timer4 o che do dieu xung
	Config_encoder_timer5();//doc encoder timer 1,  timer 2, timer 3, timer 5 
/*
	ADC C� 14 KENH , 4 KENH CUOI CUA LAZE _ADC1_Value[X]
	LAZE_1=_ADC1_Value[11]
	LAZE_2=_ADC1_Value[12]
	LAZE_3=_ADC1_Value[13]
	LAZE_4=_ADC1_Value[14]
*/
	Config_ADC1_DMA();//su dung  khi doc tin hieu laze hay cac t�n hieu ADC<3,3v	
/*
	TIMER 6 VAF TIMER 7 KHONG DUOC KET NOI NGOAI VI NEN DUOC SU DUNG LAM BO DINH THOI

*/
  Config_int_time6();//phuc vu cho chuong trinh hoat dong song song voi he thong v?i chu ky 1ms
	//Config_int_time7();//su dung de doc sieu am, tang giam bien, ch�ng nhieu, v� c�c chuong tr�nh hoat dong khong song song voi he thong
/*
	5 BO UART SU DUNG BO DMA DE GIAO TIEP VOI NGOAI VI
	UART1 XUAT RA GIA TRI: IMU
	UART2 DIEU KHIEN MACH DRIVER
	UART3 GIAO TIEP HC05 GAMEPAD GP_BTN[0]-->GP_BTN[7] 
	UART4 DU PHONG
	UART5 GIAO TIEP MAN HINH HMI
*/
	TIM_Cmd(TIM6,DISABLE);
	//TIM_Cmd(TIM7,DISABLE);
	
	UART1_DMA_RX(115200);	//usart giao tiep voi laban
	UART3_DMA_RX(115200);///usart giao tiep de doc gamepad 
	//UART6_DMA_RX(115200);	//SU DUNG DE GIAO TIEP MACH DO LAI
	UART5_DMA_TX_RX(921600);///GIAO TIEP MAN HINH HMI
	UART2_DMA_TX(115200);///DIEU KHIEN DONG CO
	 //ngat_ngoai();
	 
	delay_ms(10);
	TIM_Cmd(TIM6,ENABLE);
	//TIM_Cmd(TIM7,ENABLE);
	delay_ms(10);
	START_IMU();// RESET IMU VE 0
  MAIN_CONTROL(0,0,0,1,0);
  delay_ms(100);
//-------------------------------------------------	
  DAI_RTOS_V1();//KHOI TAO HE DIEU HANH RTOS
//-------------------------------------------------	
}
//XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX HAM MAIN BAO GOM 4 TIEU TRINH XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
/*
													CAC TIEU TRINH HOAT DONG THEO DONG HO THOI GIAN CUA BO SYTEMTICK

			SW XANH DO PIN B1 
			LED XANH DO PIN C15
			LED TRANG THAI PIN D7
*/
//XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX TIEU TRINH 1 XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
static void Task_Main(void *pvParameters) {
		for(;;) {
				GP_Mode_Gate(); 
				//All_ADC_Laser_Value();
				Tinh_Toan_ADC();
				//HAM_PID_NANG_HA(TARGET_ENCODER_NANG_HA);
				if(Bit_Nang_Ha_Tu_Dong == 1)HAM_CHAY_VI_TRI_NANG_HA(TARGET_ENCODER_NANG_HA);
				//if(State_Nang_Tru == 1)VT_ENCODER(TARGET_ENCODER_NANG_HA);
				Vi_Tri_DC_Tay_Len_Xuong(target_len_xuong);
				Vi_Tri_DC_Tay_Ra_Vao(target_ra_vao);
			if(Reset_Tay == 1)
			{
					target_ra_vao = 1900;
					target_len_xuong = 2870; 
				if(target_ra_vao <= 1900) {Reset_Tay =0;}
				if(target_len_xuong <= 2830)  {Reset_Tay =0;}				
			}						
							
    } 
			vTaskDelay(1);	 		
}		

//XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX TIEU TRINH 2 XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
static void Task_HMI(void *pvParameters) { 
		for(;;) {				
				HMI_RUN_LOOP(91);//CANG GIAM SO DONG HIEN THI THI TOC DO QUET CANG NHANH
				vTaskDelay(10);// NEU GIAM TOC DO THI DE BI TREO MAN HINH					
		}
}

//XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX TIEU TRINH 3 XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
static void Task_Control_1(void *pvParameters) {   
		for(;;) {	
				//DONG_CO_NANG_R1(-1000);
			//State_Mid_Run_Mode_4 = 1;
				if(gp_get_mode_uart() == 13 && State_Mid_Run_Mode_4 == 0 && State_Right_Run_Mode_4 == 0 && State_Left_Run_Mode_4 == 0 && State_Right_Run_Mode_4_Blue == 0 && State_Mid_Run_Mode_4_Blue == 0 && State_Left_Run_Mode_4_Blue == 0)quet_tay_game();			
//				
		
//				if(State_Mid_Run_Mode_4 == 1 ) Start_Weapons(); //Mode_4_VT_Giua();			
				if(gp_get_mode_uart() == 13 && San_Xanh == 1 && San_Do == 0 )
				{
						ALL_DIEU_KHIEN_CO_CAU_SAN_XANH();	
//					if(Bit_Be_Cua == 1) Auto_Be_Cua();
					//if(TAM_GIAC) MAIN_CONTROL (0,900,100,1,0);																														
				}
				 else if (gp_get_mode_uart() == 13 && San_Do == 1 &&  San_Xanh == 0)
				{
//					ALL_DIEU_KHIEN_CO_CAU_SAN_DO();
//					if(Bit_Be_Cua_San_Xanh == 1)Auto_Be_Cua_San_Xanh();
				}
			else if (State_Mid_Run_Mode_4 == 0 && State_Right_Run_Mode_4 == 0 && State_Left_Run_Mode_4 == 0 && State_Right_Run_Mode_4_Blue == 0 && State_Mid_Run_Mode_4_Blue == 0 && State_Left_Run_Mode_4_Blue == 0) {CONTROL_TOC_DO(0,4,0);}
			
			vTaskDelay(1);	
	} 
			
}
  
//XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX TIEU TRINH 4 XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX
static void Task_Control_2(void *pvParameters) {  
		for(;;) {
			//if(State_Mid_Run_Mode_4 == 1 ) Start_Weapons();
			
//			if(State_Mid_Run_Mode_4 == 1) Mode_4_VT_Giua();	
//			else if(State_Right_Run_Mode_4 == 1) Mode_4_VT_Phai();
//			else if (State_Left_Run_Mode_4 == 1) Mode_4_VT_Trai(); //ok
////			
//			else if (State_Mid_Run_Mode_4_Blue == 1)Mode_4_VT_Giua_San_2();
//			else if (State_Left_Run_Mode_4_Blue == 1) Mode_4_VT_Trai_San_2();
//			else if (State_Right_Run_Mode_4_Blue == 1) Mode_4_VT_Phai_San_2();
			
			
			//if(State_Mid_Run_Mode_4_Blue) Mode_4_VT_Giua_San_Xanh();
			//if(State_Right_Run_Mode_4_Blue) Mode_4_VT_Phai_San_Xanh();
			//if(State_Left_Run_Mode_4_Blue) Mode_4_VT_Trai_San_Xanh();
			
			vTaskDelay(2);	
			//MAIN_CONTROL(0,900,900,1,0);
			//if(State_Mid_Run_Mode_4 == 1 ) MAIN_CONTROL(0,900,900,1,0); //Mode_4_VT_Giua();  //START_CELL_1();	
//			if(State_Mid_Run_Mode_4 == 1 ) Mode_4_VT_Giua();
			//if(TAM_GIAC) MAIN_CONTROL (0,900,100,1,0);		
																								 
		}			
}






	//=================Khu_Vuc_1=========================	
			//if(X)Start_Weapons();
			//if(X && Start == 1 && Done_Weapons == 0) Gap_Vu_Khi();
			//if(X && Done_Weapons == 1) Nhich_Xung_LapVK();
			//if(TOUCHPAD && CB_XI_LANH_GIU_VU_KHI == 0) DEN_BAO();
			//if(X && Start == 1 && Done_Weapons == 1 && CB_XI_LANH_GIU_VU_KHI == 0 ) Giu_Vu_Khi();
			
			//if (CB_XI_LANH_GIU_VU_KHI == 1 && VUONG)				TU_DONG_CHAY_VT_TRAI();
			//if (CB_XI_LANH_GIU_VU_KHI == 1 && TAM_GIAC)			TU_DONG_CHAY_VT_GIUA();
			//if (CB_XI_LANH_GIU_VU_KHI == 1 && O)					TU_DONG_CHAY_VT_PHAI();
			
		//=================Khu_Vuc_2=========================	
			//if(CB_XI_LANH_GIU_VU_KHI == 1 && Da_Chay_vi_Tri == 1 && O ) Cap_Thanh_Chay_Phai();
			//if(CB_XI_LANH_GIU_VU_KHI == 1 && Da_Chay_vi_Tri == 1 && O ) Cap_Thanh_Chay_Trai();
			//if(CB_XI_LANH_GIU_VU_KHI == 1 && L1)	 	Test_DC_Hut_Trai(253);	
			//if(CB_XI_LANH_GIU_VU_KHI == 1 && R1)	 	Test_DC_Hut_Phai(253);
			//Nang_Ha_Tru_Tu_Dong();		
		  //Nang_Ha_Chinh_Tay(); //L2 + TAM_GIAC - X
			//if(RJOY) MODE_SET_AREA();
			
			//------------------------------------------------- CAC HAM TEST CO CAU----------------------------------
			
			//					if(!L2 && X && Da_Gap_VK == 0 && State_Lay_Giu_VK == 0)Chay_Tu_Dong();
////					//MAIN_CONTROL(0,0,200,2,0);
//////				if(O) XI_LANH_KHOA_R2_ON;
////				  if(VUONG) XI_LANH_KHOA_R2_OFF;
//					if(O && CB_XI_LANH_KEP_VU_KHI_TRUOC == 0)Gap_Can_Vu_Khi();
//					if(CB_XI_LANH_KEP_VU_KHI_TRUOC == 0) State_Lay_Giu_VK = 0;
//					if(VUONG) Nang_Ha_Delay();	
//				//if(O)Giu_Thanh_Phai();
////				if(VUONG)	Giu_Thanh_Trai();
////				if(O)	Chay_Ngang_Cap_Thanh_2Laze(-900 , 1260, 1255);
////					if(TAM_GIAC)Chay_Tu_Dong_Cap_Thanh();
////					if(X)Test_Chay_Xoay();
//					//if(TAM_GIAC) Test_Chay_Xoay();
					//if(TAM_GIAC) Test_Xoay();
//					Test_nang();	
//					//Test_Nang_ha();
//					Test_DC_Hut_Trai(253);
//					Test_DC_Hut_Phai(253);
	//if(TAM_GIAC)Test_Xoay();
	//if(Start_Game == 2 && O)SET_TARGET_NANG_HA(600);
	//if(Start_Game == 2 && O)	Cap_thanh_chay_Phai();
//	if(Start_Game ==2 && VUONG)	Cap_thanh_chay_Trai();
			
			//---------------------------------------------------
			
			
			
			
//				if (gp_get_mode_uart() == 13) {			
//						Chay_Vi_Tri();					
//						if (HOME_FLAG == 0) {Co_Cau_Thu();}	
//				}		  	
							
				
				//------------------------------------			
//																	  GPIO_ToggleBits(GPIOB, GPIO_Pin_15);	 //chan 16
//                                    GPIO_ToggleBits(GPIOA, GPIO_Pin_8);	 	 // chan 15
//                                  GPIO_ToggleBits(GPIOB, GPIO_Pin_14);		 // chan 14
//                                  GPIO_ToggleBits(GPIOD, GPIO_Pin_14);	 // chan 13
//                                    GPIO_ToggleBits(GPIOB, GPIO_Pin_13);
//                                    GPIO_ToggleBits(GPIOD, GPIO_Pin_11);
//                                 GPIO_ToggleBits(GPIOB, GPIO_Pin_12);
//                                    GPIO_ToggleBits(GPIOD, GPIO_Pin_10);
//                              
//                                    GPIO_ToggleBits(GPIOB, GPIO_Pin_11);
//                                    GPIO_ToggleBits(GPIOA, GPIO_Pin_11);
//                                    GPIO_ToggleBits(GPIOB, GPIO_Pin_10);
//                                    GPIO_ToggleBits(GPIOA, GPIO_Pin_12);
//                                    GPIO_ToggleBits(GPIOD, GPIO_Pin_15);
//                                    GPIO_ToggleBits(GPIOB, GPIO_Pin_6);
//                                    GPIO_ToggleBits(GPIOB, GPIO_Pin_0);
//                                    GPIO_ToggleBits(GPIOB, GPIO_Pin_7);
//                                  vTaskDelay(10000);
//

//																		GPIO_WriteBit(GPIOB, GPIO_Pin_15, 1);	 //chan 16
//                                    GPIO_WriteBit(GPIOA, GPIO_Pin_8, 1);	 	 // chan 15
//                                    GPIO_WriteBit(GPIOB, GPIO_Pin_14, 1);		 // chan 14
//                                    GPIO_WriteBit(GPIOD, GPIO_Pin_14, 1);	 // chan 13
//                                    GPIO_WriteBit(GPIOB, GPIO_Pin_13, 1);
//                                    GPIO_WriteBit(GPIOD, GPIO_Pin_11, 1);
//                                    GPIO_WriteBit(GPIOB, GPIO_Pin_12, 1);
//                                    GPIO_WriteBit(GPIOD, GPIO_Pin_10, 1); // chan 9
//                              
//                                    GPIO_WriteBit(GPIOB, GPIO_Pin_11, 1);
//                                    GPIO_WriteBit(GPIOA, GPIO_Pin_11, 1);
//                                    GPIO_WriteBit(GPIOB, GPIO_Pin_10, 1);
//                                    GPIO_WriteBit(GPIOA, GPIO_Pin_12, 1);
//                                    GPIO_WriteBit(GPIOD, GPIO_Pin_15, 1);
//                                    GPIO_WriteBit(GPIOB, GPIO_Pin_6, 1);
//                                    GPIO_WriteBit(GPIOB, GPIO_Pin_0, 1);
 //                                   GPIO_WriteBit(GPIOB, GPIO_Pin_7, 1);
//			vTaskDelay(10000);	

