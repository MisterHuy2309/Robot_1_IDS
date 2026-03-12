#include <stdlib.h>
#include <math.h>
static int Start_Game = 0 , Done_Weapons =0 , State_CB_Giu_VK = 0;
extern int Bit_Chay_Xoay;

//======Task_1.1============///
void Start_Point_Weapons()
{
	int i;
	target_len_xuong = 1314; 
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,900,50,2,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=17000)  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,1350,50,2,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=2000)  {if(BreakFunction()) break; vTaskDelay(1);}
	CONTROL_TOC_DO(0,4,0);	
	Start_Game = 1;	
}
//======Task_1.2============///
void Gap_Vu_Khi()
{
	int i;
	XI_LANH_KEP_TRUOC_ON;
	target_len_xuong	= 2560;
	for(i=0;i<100;i++)	while( CB_XI_LANH_GIU_VU_KHI_SAU == 1 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(4200);
	XI_LANH_KEP_TRUOC_OFF;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(4000);
	XI_LANH_KEP_SAU_ON; 
	vTaskDelay(1200);
	XI_LANH_KEP_TRUOC_ON;
	IMU = 0; //Reset_IMU	
	MAIN_CONTROL(0,900,40,1,1); //chay xoay -900
  for(i=0;i<100;i++) while(Bit_Chay_Xoay == 1)
	{				
		CONTROL_TOC_DO(40,0.05,2);
		if(BreakFunction()) break;
		vTaskDelay(1);                               
	}
	for(i=0;i<100;i++) while(Laze_Ria_Phai_Value < 1500) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,0,0,0);
	CONTROL_TOC_DO(0,3,0);
	Bit_Chay_Xoay = 1;
	Done_Weapons = 1;	
}

//======Task_1.3============///
void Nhich_Xung_LapVK()
{
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,1800,90,2,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=1700)  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,0,2,0);
	CONTROL_TOC_DO(0,3,0);
}
//======Task_1.4============///
void DEN_BAO()
{
	if(TOUCHPAD) DEN_BAO_ON;
	else 				 DEN_BAO_OFF
}
//======Task_1.5============///
void Giu_Vu_Khi()
{
//	int i;
//	DEN_BAO_ON;
//	vTaskDelay(10000);
//	DEN_BAO_OFF;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_len_xuong = 1530;
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1700 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(700);
	DONG_CO_NANG_R1(-2000) , DC_KHOA_NANG(0);
	vTaskDelay(18000);		///fix lai khuc nay 
	DC_KHOA_NANG(-253);
	DONG_CO_NANG_R1(0);
	target_ra_vao = 2690;
	for(i=0;i<100;i++)	while( CB_XI_LANH_GIU_VU_KHI == 1 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	State_CB_Giu_VK = 1;
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(13000);
	XI_LANH_KEP_TRUOC_ON;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter == 2128 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
}
//======Task_1.6============///

//void TU_DONG_CHAY_VT_TRAI_SAN_DO()
//{
//	
//}




//=====Tutorial==============================

			//if(X)Start_Weapons();
			//if(X && Start_Game == 1 && Done_Weapons == 0) Gap_Vu_Khi();
			//if(X && Done_Weapons == 1) Nhich_Xung_LapVK();
			//if(CB_XI_LANH_GIU_VU_KHI == 0) DEN_BAO();
			//if(X && Start == 1 && Done_Weapons == 1 && CB_XI_LANH_GIU_VU_KHI == 0 ) Giu_Vu_Khi();
			
			//if (CB_XI_LANH_GIU_VU_KHI == 1 && VUONG)				TU_DONG_CHAY_VT_TRAI();
			//if (CB_XI_LANH_GIU_VU_KHI == 1 && TAM_GIAC)			TU_DONG_CHAY_VT_GIUA();
			//if (CB_XI_LANH_GIU_VU_KHI == 1 && O)						TU_DONG_CHAY_VT_PHAI();
			
		//=================Khu_Vuc_2=========================	
			//if(CB_XI_LANH_GIU_VU_KHI == 1 && Da_Chay_vi_Tri == 1 && O ) 		Cap_Thanh_Chay_Phai();
			//if(CB_XI_LANH_GIU_VU_KHI == 1 && Da_Chay_vi_Tri == 1 && O ) 		Cap_Thanh_Chay_Trai();
			//if(CB_XI_LANH_GIU_VU_KHI == 1 || State_CB_Giu_VK == 1 && L1)	 	Test_DC_Hut_Trai(253);	
			//if(CB_XI_LANH_GIU_VU_KHI == 1 && R1)	 													Test_DC_Hut_Phai(253);
			//Nang_Ha_Tru_Tu_Dong();		
		  //Nang_Ha_Chinh_Tay(); //L2 + TAM_GIAC - X
			//if(RJOY) MODE_SET_AREA();
			
			//*NOTE LÀM 3 MODE RESET_3_KV
			
	///==EXAMPLE==///		
//void Test_Chay_Xoay()
//{

//	MAIN_CONTROL(0,0,30,1,1);
//  while(Bit_Chay_Xoay == 1)
//		{				
//			CONTROL_TOC_DO(40,0.05,2);
//			if(BreakFunction()) break;
//			vTaskDelay(1);                               
//    }
//	while(IMU<1500) {if(BreakFunction()) break; vTaskDelay(1);}
//		MAIN_CONTROL(0,0,0,0,0);
//		CONTROL_TOC_DO(0,3,0);
//		Bit_Chay_Xoay = 1;                                   
//} 
