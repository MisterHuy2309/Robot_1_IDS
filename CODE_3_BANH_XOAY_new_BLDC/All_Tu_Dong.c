#include <stdlib.h>
#include <math.h>
int State_CB_Giu_VK = 0;
extern int Bit_Chay_Xoay;
int Start_Game = 0;
int Bit_Giu_Tu_Dong;
int Bit_Be_Cua = 0 , Bit_Be_Cua_San_Xanh = 0; 
int Bit_Be_Cua_LOOP = 0;
int State_Mid_Run_Mode_4 = 0 , State_Mid_Run_Mode_4_Blue = 0;
int State_Right_Run_Mode_4 = 0 , State_Right_Run_Mode_4_Blue = 0;
int State_Left_Run_Mode_4 = 0 , State_Left_Run_Mode_4_Blue = 0;
int Use_WEAPONE = 0;
int Bit_Tha_Vu_khi = 1;
extern vs32 nho_IMU;

/// TINH CHINH CAC VI TRI BIEN TRO ///

int TARGET_TAY_LAY_VU_KHI = 1605;


////======Task_1.1============///

void Auto_Be_Cua()
{
	MAIN_CONTROL(nho_IMU+360,1800,350,3,0);
	if(IMU >= 820)
	{
		CONTROL_TOC_DO(0,4,0);
		Bit_Be_Cua = 0;
		//break;
	}
}

void Auto_Be_Cua_San_Xanh()
{
//	RESET_IMU();
	//quet_tay_game();	
	MAIN_CONTROL(nho_IMU-360,1800,350,3,0);
	if(IMU <= -820)
	{
		CONTROL_TOC_DO(0,4,0);
		Bit_Be_Cua_San_Xanh = 0;
		//break;
	}
}


void START_CELL_1()
{
	int i;
	RESET_IMU();
	RESET_ENCODER(2);
	State_Mid_Run_Mode_4 = 1;
	MAIN_CONTROL(0,0,50,2,0); // chay ra Cell 1
	for(i=0;i<100;i++)while(READ_ENCODER_2() < 10000) {if(BreakFunction()) break; vTaskDelay(1);} //Chay ra Ô 1
	CONTROL_TOC_DO(0,3,0);
	//Khoi dong co cau lay R1 
	RESET_ENCODER(2);
	State_Mid_Run_Mode_4 = 0;
}
	

void Test_Cap_Thanh_Nhat()
{
	static vs32 fix_captudongx;
	vs32 Laze_target = 1300;
	vs32 Laze_sai_so = 60;
	MAIN_CONTROL(0,-1190,100,2,0);
	target_len_xuong = 1314; 
	target_ra_vao = 680;
	if(ENCODER_BANH_CHAY >= 87900)
	{
	MAIN_CONTROL(0,-900,100,2,0);
	if(ENCODER_BANH_CHAY >= 164400 )
		{
			Bit_Giu_Tu_Dong = 1;
		}
	}
	else if( Bit_Giu_Tu_Dong == 1)
	{
		MAIN_CONTROL(0,0+fix_captudongx,1100,2,0);
		fix_captudongx = Bam_Thanh_Laser_Trai_Main(1340, 80 , -900);
	}
	else if (ENCODER_BANH_CHAY >= 168135 && Laze_Trai_Value <=1195)
	{
		CONTROL_TOC_DO(0,3,0);
	}
//	static vs32 fix_captudongx;
//	vs32 Laze_target = 1300;
//	vs32 Laze_sai_so = 60;
//	target_len_xuong = 1314; 
//	target_ra_vao = 680;
//	MAIN_CONTROL(0,-1340,500,2,0);
//	if(Laze_Trai_Value >= (Laze_target - Laze_sai_so))
//	{		
//		MAIN_CONTROL(0,-900+fix_captudongx,450,2,0);
//		fix_captudongx = Bam_Thanh_Laser_Trai_Main(1340, 80 , -900);
//	}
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
	int i;
	RESET_IMU();
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,1800,150,2,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=1700)  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,0,2,0);
	CONTROL_TOC_DO(0,3,0);
}
//======Task_1.4============///
void DEN_BAO()
{
	if(TOUCHPAD) DEN_BAO_ON
	else 				 DEN_BAO_OFF
}
//======Task_1.5============///
void Giu_Vu_Khi()
{
	int i;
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
////======Task_1.6============///

//void TU_DONG_CHAY_VT_TRAI_SAN_DO()
//{
//	
//}



void Start_Weapons()
{
	static int Fix_Laze_Trai_San_Do = 0;
	int cnt_ok = 0;
	int i;	
	RESET_IMU();
	Start_Game = 1;
	target_ra_vao = 1900;
  target_len_xuong = 1605;
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-1170,580,1,0);	
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=88000) {if(BreakFunction()) break; vTaskDelay(1);}
//	Fix_Laze_Trai_San_Xanh = Bam_Thanh_Laser_Trai_Main(1135,20,-900);
//	MAIN_CONTROL(0,-Fix_Laze_Trai_San_Xanh,100,2,0);
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-900,580,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=30000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,320,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=31000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,280,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=32000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,210,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=33000) {if(BreakFunction()) break; vTaskDelay(1);} //62500
	MAIN_CONTROL(0,-900,100,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=34200) {if(BreakFunction()) break; vTaskDelay(1);} //62500	
	for(i=0;i<100;i++)	while( CB_XI_LANH_KEP_VU_KHI_TRUOC == 1 ) 
	{
		if(BreakFunction()) 
		break;
		Fix_Laze_Trai_San_Do = Bam_Thanh_Laser_Trai_Main(1122,5,-900);  // 1122 ban dau 5 1178
		MAIN_CONTROL(0, -900 + Fix_Laze_Trai_San_Do, 90, 1, 0);		
		vTaskDelay(1);
	}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,40,1,0);
	for(i=0;i<100;i++)	while( Laze_Trai_Value >=1120) {if(BreakFunction()) break; vTaskDelay(1);}	// Ðay la doan dung //1120 // 1172
	MAIN_CONTROL(0,0,10,1,0);
	CONTROL_TOC_DO(0,2,0);
	
	
	target_ra_vao = 1900;
	target_len_xuong = 2890; 
	XI_LANH_KEP_TRUOC_ON;	
	vTaskDelay(1000);
	XI_LANH_KEP_SAU_OFF;
	SET_TARGET_NANG_HA(1176);
	RESET_IMU();
	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,900,10,2,2);
//	for(i=0;i<100;i++)	while(ENCODER_BANH_CHAY <= 60000) {if(BreakFunction()) break; vTaskDelay(1);} //119600
//	MAIN_CONTROL(0,0,10,1,0);
//	CONTROL_TOC_DO(0,2,0);
	Bit_Be_Cua = 1;	
}



void Start_Weapons_Xanh_Version_2()
{
	static int Fix_Laze_Tong_San_Xanh = 0;
	int cnt_ok = 0;
	int i;	
	RESET_IMU();
	target_len_xuong = TARGET_TAY_LAY_VU_KHI;
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-700,580,1,0);	
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=88000) {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-900,580,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=30000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,320,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=31000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,280,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=32000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,210,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=33000) {if(BreakFunction()) break; vTaskDelay(1);} //62500
	MAIN_CONTROL(0,-900,100,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=34200) {if(BreakFunction()) break; vTaskDelay(1);} //62500	
	for(i=0;i<100;i++)	while( CB_XI_LANH_KEP_VU_KHI_TRUOC == 1 ) 
	{
		if(BreakFunction()) 
		break;
		Fix_Laze_Tong_San_Xanh = Bam_Thanh_Laser_Trai_Main(1122,5,-900);  // 1122 ban dau 5 1178
		MAIN_CONTROL(0, -900 + Fix_Laze_Tong_San_Xanh, 90, 1, 0);		
		vTaskDelay(1);
	}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,40,1,0);
	for(i=0;i<100;i++)	while( Laze_Trai_Value >=1120) {if(BreakFunction()) break; vTaskDelay(1);}	// Ðay la doan dung //1120 // 1172
	
	MAIN_CONTROL(0,0,10,1,0);
	CONTROL_TOC_DO(0,2,0);
	
}




void Start_Weapons_San_Xanh()
{
	static int Fix_Laze_Phai_San_Xanh = 0;
	int cnt_ok = 0;
	int i;	
	RESET_IMU();
	Start_Game = 1;
	target_ra_vao = 1818;
  target_len_xuong = 1600;
	MAIN_CONTROL(0,1140,0,0,0);	
	vTaskDelay(500);
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,1140,580,1,0);	
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=68000) {if(BreakFunction()) break; vTaskDelay(1);}
//	Fix_Laze_Trai_San_Xanh = Bam_Thanh_Laser_Trai_Main(1135,20,-900);
//	MAIN_CONTROL(0,-Fix_Laze_Trai_San_Xanh,100,2,0);
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,900,580,1,0);  //580
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=39000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,900,320,1,0); //320
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=61500) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,900,280,1,0); //280
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=62000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,900,210,1,0); //210
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=63500) {if(BreakFunction()) break; vTaskDelay(1);} //62500
	MAIN_CONTROL(0,900,180,1,0); //110
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=64600) {if(BreakFunction()) break; vTaskDelay(1);} //62500	
	for(i=0;i<100;i++)	while( CB_XI_LANH_KEP_VU_KHI_TRUOC == 1 ) 
	{
		if(BreakFunction()) 
		break;
		Fix_Laze_Phai_San_Xanh = Bam_Thanh_Laser_Phai_Main(1090,5, 900);
		MAIN_CONTROL(0, 900 + Fix_Laze_Phai_San_Xanh, 90, 1, 0);		
		vTaskDelay(1);
	}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,35,1,0);
	for(i=0;i<100;i++)	while( Laze_Phai_Value >=1086) {if(BreakFunction()) break; vTaskDelay(1);}	// Ðay la doan dung
	MAIN_CONTROL(0,0,10,1,0);
	CONTROL_TOC_DO(0,1,0);
	
	target_ra_vao = 1818;
	target_len_xuong = 2890; 
	XI_LANH_KEP_TRUOC_ON;	
	vTaskDelay(1000);
	XI_LANH_KEP_SAU_OFF;
	SET_TARGET_NANG_HA(1176);
	RESET_IMU();
	RESET_ENCODER_CHAY;
	Bit_Be_Cua_San_Xanh = 1;
	
}

//	Bit_Be_Cua = 1 ;
//	while(Bit_Be_Cua == 1)
//	{
//	 Auto_Be_Cua();
//	if(BreakFunction()) 
//	break;
//	}			

void Start_Weapons_San_Do_V2()
{
	int i;
	RESET_IMU();
	Start_Game = 1;
	target_ra_vao = 1818;
  target_len_xuong = 1605;
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-1190,400,2,0);	
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=88200) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,400,2,0);
	RESET_ENCODER_CHAY;
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=78000) {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,80,2,0);
	for(i=0;i<100;i++)	while( Laze_Trai_Value >=1135) 		{if(BreakFunction()) break; vTaskDelay(1);}
	CONTROL_TOC_DO(0,4,0);
	
}


//nhap//
//static int Fix_Laze_Trai_San_Do = 0;
//	int cnt_ok = 0;
//	int i;	
//	RESET_IMU();
//	Start_Game = 1;
//	target_ra_vao = 1818;
//  target_len_xuong = 1605;
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,-1170,580,1,0);	
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=71000) {if(BreakFunction()) break; vTaskDelay(1);}
////	Fix_Laze_Trai_San_Xanh = Bam_Thanh_Laser_Trai_Main(1135,20,-900);
////	MAIN_CONTROL(0,-Fix_Laze_Trai_San_Xanh,100,2,0);
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,-900,580,1,0);
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=60000) {if(BreakFunction()) break; vTaskDelay(1);}
//	MAIN_CONTROL(0,-900,320,1,0);
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=60500) {if(BreakFunction()) break; vTaskDelay(1);}
//	MAIN_CONTROL(0,-900,280,1,0);
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=61000) {if(BreakFunction()) break; vTaskDelay(1);}
//	MAIN_CONTROL(0,-900,210,1,0);
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=61500) {if(BreakFunction()) break; vTaskDelay(1);} //62500
//	MAIN_CONTROL(0,-900,100,1,0);
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=62500) {if(BreakFunction()) break; vTaskDelay(1);} //62500	
//	for(i=0;i<100;i++)	while( CB_XI_LANH_KEP_VU_KHI_TRUOC == 1 ) 
//	{
//		if(BreakFunction()) 
//		break;
//		Fix_Laze_Trai_San_Do = Bam_Thanh_Laser_Trai_Main(1122,4,-900);
//		MAIN_CONTROL(0, -900 + Fix_Laze_Trai_San_Do, 90, 1, 0);		
//		vTaskDelay(1);
//	}
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,0,40,1,0);
//	for(i=0;i<100;i++)	while( Laze_Trai_Value >=1120) {if(BreakFunction()) break; vTaskDelay(1);}	// Ðay la doan dung
//	MAIN_CONTROL(0,0,10,1,0);
//	CONTROL_TOC_DO(0,2,0);
//	
//	
//	target_ra_vao = 1818;
//	target_len_xuong = 2890; 
//	XI_LANH_KEP_TRUOC_ON;	
//	vTaskDelay(1000);
//	XI_LANH_KEP_SAU_OFF;
//	SET_TARGET_NANG_HA(1184);
//	RESET_IMU();
//	MAIN_CONTROL(0,1800,10,2,2);
//	Bit_Chay_Xoay = 1;
//  while(Bit_Chay_Xoay == 1)
//		{				
//			CONTROL_TOC_DO(300,2.5,2);
//			if(BreakFunction()) break;
//			vTaskDelay(1);
//			if(IMU>820){Bit_Chay_Xoay = 0; break;}
//    }
//	RESET_ENCODER_CHAY;
//	RESET_IMU();
//	MAIN_CONTROL(0,1800,280,1,0);
//	for(i=0;i<100;i++)	while(ENCODER_BANH_CHAY <= 20000) {if(BreakFunction()) break; vTaskDelay(1);} //119600	
//	MAIN_CONTROL(0,1800,200,1,0);
//	for(i=0;i<100;i++)	while(ENCODER_BANH_CHAY <= 30000) {if(BreakFunction()) break; vTaskDelay(1);} //119600	
//	MAIN_CONTROL(0,1800,180,1,0);
//	for(i=0;i<100;i++)	while(ENCODER_BANH_CHAY <= 60000) {if(BreakFunction()) break; vTaskDelay(1);} //119600
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,-1350,180,1,0);
//	for(i=0;i<100;i++)	while(Laze_Ria_Phai_Value >= 1138 ) {if(BreakFunction()) break; vTaskDelay(1);} //119600
//	
//	MAIN_CONTROL(0,1800,0,1,0);
//	CONTROL_TOC_DO(0,3,0);


//============SAU_KHI_GHEP_THANH_CONG_MUI_GIAO===============

void Chay_Vi_Tri_Trai()
{	
	int i;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_len_xuong = 1627;
	vTaskDelay(700);
	DONG_CO_NANG_R1(-2000) , DC_KHOA_NANG(0);
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1700 ) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<100;i++)	while( ENCODER_NANG_HA <= 656 )  			{quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	//vTaskDelay(18000); ///
	DC_KHOA_NANG(-150);
	DONG_CO_NANG_R1(0);
	target_ra_vao = 3117;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2900 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(10000);
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 885;
	target_len_xuong = 2563; 
	Start_Game = 2;
}

void Mode_4_VT_Giua_San_2()
{
	int i;
	RESET_IMU();
	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,450,200,2,2);
//	for(i=0;i<100;i++)	while(ENCODER_BANH_CHAY <= 70190) {if(BreakFunction()) break; vTaskDelay(1);} //119600	
	//RESET_IMU();
	MAIN_CONTROL(0,-450,100,2,2);
	Bit_Chay_Xoay = 1;
  while(Bit_Chay_Xoay == 1)
		{				
			CONTROL_TOC_DO(200,3.5,-3);
			if(BreakFunction()) break;
			vTaskDelay(1);
			if(IMU<=-850){Bit_Chay_Xoay = 0; break;}
    }
	RESET_IMU();
	RESET_ENCODER_CHAY;
	Bit_Chay_Xoay = 0;
	MAIN_CONTROL(0,900,300,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 49000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,0,0,0);
	CONTROL_TOC_DO(0,3,0);
	//Bit_Chay_Xoay = 0; 
	State_Mid_Run_Mode_4_Blue = 0;
}


void Mode_4_VT_Giua()
{
	int i;
	RESET_IMU();
	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,450,200,2,2);
//	for(i=0;i<100;i++)	while(ENCODER_BANH_CHAY <= 70190) {if(BreakFunction()) break; vTaskDelay(1);} //119600	
	//RESET_IMU();
	MAIN_CONTROL(0,450,200,2,2);
	Bit_Chay_Xoay = 1;
  while(Bit_Chay_Xoay == 1)
		{				
			CONTROL_TOC_DO(540,3.5,3);
			if(BreakFunction()) break;
			vTaskDelay(1);
			if(IMU>850){Bit_Chay_Xoay = 0; break;}
    }
	RESET_IMU();
	RESET_ENCODER_CHAY;
	Bit_Chay_Xoay = 0;
	MAIN_CONTROL(0,-900,300,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 49000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,0,0,0);
	CONTROL_TOC_DO(0,3,0);
	//Bit_Chay_Xoay = 0; 
	State_Mid_Run_Mode_4 = 0;
}

void Chay_Vi_Tri_Giua_San_Xanh()
{
	int i;
	State_Mid_Run_Mode_4= 1;
	RESET_ENCODER_CHAY;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 1818;
	target_len_xuong = 1850;
	State_Mid_Run_Mode_4 = 1;
	SET_TARGET_NANG_HA(Nang_Giu_Vu_Khi);
	for(i=0;i<50;i++)	while( Bt_Tay_Nang_Ha_Filter >=1860 )  {if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 3975; 
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 3900 )  {if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<50;i++)	while( ENCODER_NANG_HA >= 700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(4000); //
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 3975;
	target_len_xuong = 2554; 
	Start_Game = 2;
	//State_Mid_Run_Mode_4 = 0;	
}


void Chay_Vi_Tri_Giua_San_2()
{
	int i;
	State_Mid_Run_Mode_4_Blue = 1;
	RESET_ENCODER_CHAY;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 980;
	target_len_xuong = 1720;
	State_Mid_Run_Mode_4_Blue = 1;
	SET_TARGET_NANG_HA(Nang_Giu_Vu_Khi);
	for(i=0;i<50;i++)	while( Bt_Tay_Nang_Ha_Filter >=1870 )  {if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 3210;
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 3140 )  {if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<50;i++)	while( ENCODER_NANG_HA >= 380 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(1000); //
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 1010;
	target_len_xuong = 2699; 
	Start_Game = 2;
	//State_Mid_Run_Mode_4 = 0;
}


void Chay_Vi_Tri_Phai_San_Xanh()
{
	int i;
	State_Right_Run_Mode_4 = 1;
	RESET_ENCODER_CHAY;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 1818;
	target_len_xuong = 1850;
	State_Right_Run_Mode_4 = 1;
	SET_TARGET_NANG_HA(656);
	for(i=0;i<50;i++)	while( Bt_Tay_Nang_Ha_Filter >=1860 )  {if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 3975; 
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 3900 )  {if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<50;i++)	while( ENCODER_NANG_HA >= 700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(4000); //
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 3975;
	target_len_xuong = 2554; 
	Start_Game = 2;
	//State_Mid_Run_Mode_4 = 0;	
}


void Chay_Vi_Tri_Phai_San_2()
{
	int i;
	State_Right_Run_Mode_4_Blue = 1;
	RESET_ENCODER_CHAY;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 980;
	target_len_xuong = 1720;
	State_Right_Run_Mode_4 = 1;
	SET_TARGET_NANG_HA(656);
	for(i=0;i<50;i++)	while( Bt_Tay_Nang_Ha_Filter >=1870 )  {if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 3210;
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 3140 )  {if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<50;i++)	while( ENCODER_NANG_HA >= 700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(1000); //
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 1010;
	target_len_xuong = 2699; 
	Start_Game = 2;
	//State_Mid_Run_Mode_4 = 0;
}


void Chay_Vi_Tri_Trai_San_Xanh()
{
	int i;
	State_Left_Run_Mode_4= 1;
	RESET_ENCODER_CHAY;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 1818;
	target_len_xuong = 1850;
	State_Left_Run_Mode_4 = 1;
	SET_TARGET_NANG_HA(656);
	for(i=0;i<50;i++)	while( Bt_Tay_Nang_Ha_Filter >=1860 )  {if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 3975; 
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 3900 )  {if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<50;i++)	while( ENCODER_NANG_HA >= 700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(4000); //
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 3975;
	target_len_xuong = 2554; 
	Start_Game = 2;
	//State_Mid_Run_Mode_4 = 0;	
}


void Chay_Vi_Tri_Trai_San_2()
{
	int i;
	State_Left_Run_Mode_4_Blue = 1;
	RESET_ENCODER_CHAY;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 980;
	target_len_xuong = 1720;
	State_Left_Run_Mode_4_Blue = 1;
	SET_TARGET_NANG_HA(656);
	for(i=0;i<50;i++)	while( Bt_Tay_Nang_Ha_Filter >=1870 )  {if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 3210;
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 3140 )  {if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<50;i++)	while( ENCODER_NANG_HA >= 700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(1000); //
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<50;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 1010;
	target_len_xuong = 2699; 
	Start_Game = 2;
	//State_Mid_Run_Mode_4 = 0;
}


void Mode_4_VT_Phai()
{
	int i;
//	RESET_IMU();
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,10,1,1); //0,0,100,1,1
	Bit_Chay_Xoay = 1;
  while(Bit_Chay_Xoay == 1) //&& State_Right_Run_Mode_4 == 0 //
		{				
			CONTROL_TOC_DO(400,2.0,4); //80 , 1 , 2
			if(BreakFunction()) break;
			vTaskDelay(10); 
			
		if (IMU >= 1700) {
        Bit_Chay_Xoay = 0;
        break;
    }
	}
	Bit_Chay_Xoay = 0;
	RESET_ENCODER_CHAY;
	RESET_IMU();
	MAIN_CONTROL(0,-1350,300,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 10000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-1350,300,1,0);
	for(i=0;i<100;i++)	while( Laze_Ria_Phai_Value >= 1000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,1800,200,1,0);
	for(i=0;i<100;i++)	while( Laze_Ria_Phai_Value <= 2000 )  {if(BreakFunction()) break; vTaskDelay(1);}
//	RESET_ENCODER_CHAY;
////	RESET_IMU();
//	MAIN_CONTROL(0,1800,200,1,0);
//	for(i=0;i<100;i++) while(ENCODER_BANH_CHAY <= 1000) {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-900,300,1,0);
	for(i=0;i<100;i++) while(ENCODER_BANH_CHAY <= 99999) {if(BreakFunction()) break; vTaskDelay(1);}
	
		MAIN_CONTROL(0,0,0,0,0);
		CONTROL_TOC_DO(0,3,0);
//		Bit_Chay_Xoay = 0; 
		State_Right_Run_Mode_4 = 0;
}

void Mode_4_VT_Trai_San_2()
{
	int i;
//	RESET_IMU();
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,10,1,1); //0,0,100,1,1
	Bit_Chay_Xoay = 1;
  while(Bit_Chay_Xoay == 1) //&& State_Right_Run_Mode_4 == 0 //
		{				
			CONTROL_TOC_DO(400,2.0,4); //80 , 1 , 2
			if(BreakFunction()) break;
			vTaskDelay(10); 
			
		if (IMU >= 1700) {
        Bit_Chay_Xoay = 0;
        break;
    }
	}
	Bit_Chay_Xoay = 0;
	RESET_ENCODER_CHAY;
	RESET_IMU();
	MAIN_CONTROL(0,-1350,300,1,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 10000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-1350,300,1,0);
	for(i=0;i<100;i++)	while( Laze_Ria_Phai_Value >= 1000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,1800,200,1,0);
	for(i=0;i<100;i++)	while( Laze_Ria_Phai_Value <= 2000 )  {if(BreakFunction()) break; vTaskDelay(1);}
//	RESET_ENCODER_CHAY;
////	RESET_IMU();
//	MAIN_CONTROL(0,1800,200,1,0);
//	for(i=0;i<100;i++) while(ENCODER_BANH_CHAY <= 1000) {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-900,300,1,0);
	for(i=0;i<100;i++) while(ENCODER_BANH_CHAY <= 99999) {if(BreakFunction()) break; vTaskDelay(1);}
	
		MAIN_CONTROL(0,0,0,0,0);
		CONTROL_TOC_DO(0,3,0);
//		Bit_Chay_Xoay = 0; 
		State_Right_Run_Mode_4_Blue = 0;
}



void Mode_4_VT_Trai()
{
	int i;
	RESET_ENCODER_CHAY;
	RESET_IMU();
	MAIN_CONTROL(0,900,200,1,0);
	for(i=0;i<50;i++)	while( Laze_Ria_Trai_Value >= 800 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,1800,300,0,0);
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,1800,100,1,0);
	for(i=0;i<50;i++)	while( Laze_Ria_Trai_Value <= 2000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,900,200,1,0);
	for(i=0;i<50;i++)	while( ENCODER_BANH_CHAY <= 99999)  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,0,0,0);
	CONTROL_TOC_DO(0,3,0);
	State_Left_Run_Mode_4 = 0;
}


void Mode_4_VT_Phai_San_2()
{
	int i;
	RESET_ENCODER_CHAY;
	RESET_IMU();
	MAIN_CONTROL(0,-900,200,1,0);
	for(i=0;i<50;i++)	while( Laze_Ria_Phai_Value >= 800 )  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,1800,300,0,0);
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,1800,100,1,0);
	for(i=0;i<50;i++)	while( Laze_Ria_Phai_Value <= 2000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-900,200,1,0);
	for(i=0;i<50;i++)	while( ENCODER_BANH_CHAY <= 9999)  {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,0,0,0);
	CONTROL_TOC_DO(0,3,0);
	State_Left_Run_Mode_4_Blue = 0; //State_Left_Run_Mode_4_Blue
}

void Chay_Dat_KFS_KV3(void)
{
	int i;
	RESET_IMU();
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-900,80,1,0);
	while (Laze_Ria_Phai_Value >= 680) {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,550,1,0);
	while (ENCODER_BANH_CHAY <= 215923) {if(BreakFunction()) break; vTaskDelay(1);} //99999
	MAIN_CONTROL(0,430,380,1,0); //666
	while (Laze_Ria_Phai_Value <= 1280) {if(BreakFunction()) break; vTaskDelay(1);}
	SET_TARGET_NANG_HA(865);
	MAIN_CONTROL(0,0,340,1,0);
	while (Laze_Trai_Value >= 2000) {if(BreakFunction()) break; vTaskDelay(1);}  // STOP
	RESET_ENCODER_CHAY;
	//SET_TARGET_NANG_HA(865);
	MAIN_CONTROL(0,0,200,1,0);
	while (ENCODER_BANH_CHAY <= 8000) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,0,200,1,0);
	while (Laze_Trai_Value >= 1500) {if(BreakFunction()) break; vTaskDelay(1);}  // STOP
	CONTROL_TOC_DO(0,3,0);
	MAIN_CONTROL(0,900,0,0,0);		
}



void Chay_Dat_KFS_KV_San_Xanh(void)
{
	int i;
	RESET_IMU();
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,900,80,1,0);
	while (Laze_Ria_Trai_Value >= 680) {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,550,1,0);
	while (ENCODER_BANH_CHAY <= 215923) {if(BreakFunction()) break; vTaskDelay(1);} //99999
	MAIN_CONTROL(0,-400,380,1,0);
	while (Laze_Ria_Trai_Value <= 1280) {if(BreakFunction()) break; vTaskDelay(1);}
	//SET_TARGET_NANG_HA(865);
	MAIN_CONTROL(0,0,340,1,0);
	while (Laze_Phai_Value >= 2000) {if(BreakFunction()) break; vTaskDelay(1);}  // STOP
	SET_TARGET_NANG_HA(865);
	MAIN_CONTROL(0,0,200,1,0);
	while (Laze_Phai_Value >= 1500) {if(BreakFunction()) break; vTaskDelay(1);}  // STOP
	CONTROL_TOC_DO(0,3,0);
	MAIN_CONTROL(0,900,0,0,0);	
}

void Lay_Giao_MR_Nhat(void)
{
	SET_TARGET_NANG_HA(800);
	while (ENCODER_NANG_HA >= 800) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);} //99999
//	target_len_xuong = 1850; 
	target_ra_vao = 4025; //3978
	while (Bt_Tay_Ra_Vao_Filter <= 3930) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);} //99999
	target_len_xuong = 1920; 
	while (Bt_Tay_Nang_Ha_Filter >= 1940) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);} //99999
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(3000);
	XI_LANH_GIU_VU_KHI_TRUOC_OFF;
	target_ra_vao = 2970;
	while (Bt_Tay_Ra_Vao_Filter >= 3290) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);} //99999
	target_len_xuong = 1118;
	while (Bt_Tay_Nang_Ha_Filter >= 1128) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);} //99999
	SET_TARGET_NANG_HA(1256);
	while (ENCODER_NANG_HA >= 1240) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);} //99999
	target_ra_vao = 1900;	
	Use_WEAPONE = 1;
}


void Vut_Giao_MR_Nhat(void)
{
	
	SET_TARGET_NANG_HA(1025);
	while (ENCODER_NANG_HA <= 1020) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);} //99999
	target_ra_vao = 2970;
	Bit_Tha_Vu_khi = 1;
	target_len_xuong = 940; 

	//while (Bt_Tay_Ra_Vao_Filter <= 2810) {if(BreakFunction()) break; vTaskDelay(1);} //99999	
}

void Tha_Vu_Khi(void)
{
	XI_LANH_KEP_TRUOC_OFF;
	vTaskDelay(800);
	target_ra_vao = 1818;
	target_len_xuong = 2830;
	
}




//	RESET_IMU();
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,900,100,1,1);
//  while(Bit_Chay_Xoay == 1)
//		{				
//			CONTROL_TOC_DO(80,1,2);
//			if(BreakFunction()) break;
//			vTaskDelay(1);                               
//    }
//	while(IMU>-900) {if(BreakFunction()) break; vTaskDelay(1);}
//		MAIN_CONTROL(0,0,0,0,0);
//		CONTROL_TOC_DO(0,3,0);
//		Bit_Chay_Xoay = 1;  
//		State_Mid_Run_Mode_4 = 0;
//}

//State_Mid_Run_Mode_4 = 1;
//  if(State_Mid_Run_Mode_4 == 1) Chay_Vi_Tri_Giua_San_Do();





//void Gap_Vu_Khi();
//{
//	int i;
//	XI_LANH_KEP_TRUOC_ON;
//	target_len_xuong	= 2560;
//	target_ra_vao = 730;
//	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter <=2400 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}	
//	vTaskDelay(2000);
//	XI_LANH_KEP_TRUOC_OFF;
//	XI_LANH_KEP_SAU_OFF;
//	vTaskDelay(2500);
//	XI_LANH_KEP_SAU_ON; 
//	vTaskDelay(1200);
//	XI_LANH_KEP_TRUOC_ON;
//	Da_Gap_VK = 1;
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
			
			//*NOTE L�M 3 MODE RESET_3_KV
			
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


/////////===============CHON SAN=========================================
//			|| || || || || || || || || || || || || || || || || ||
//			\/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/ \/
//Vung 1: 		Start_game == 1
//Vung 2: 		Start_game == 2
//Vung 3: 		Start_game == 3
//#######################################################################
//################### 						 ######################################
//###################   SAN XANH   ######################################
//###################							 ######################################
//#######################################################################

void ALL_DIEU_KHIEN_CO_CAU_SAN_XANH(void)
{
//============DIEU KHIEN TAY GAME & CHON MODE GAME CO BAN===================================================================================================
		//quet_tay_game();
		if(gp_get_mode_uart() == 13)     	chuyen_vung();					
	//Reset_All();
		Reset_Co_Cau ();
		if(gp_get_mode_uart() == 13)			Chon_Mode();
		if (CT_HANH_TRINH_HA == 1) 				RESET_ENCODER(2);
		//if (CB_XI_LANH_GIU_VU_KHI_SAU == 0 ) Da_Gap_VK = 1; 
	
////=====================///KHU VUC 1========================================================================================================================
//	
//		if(X && Start_Game ==0 && State_CB_Giu_VK == 0 && !L2 && gp_get_mode_uart() == 13)											Start_Weapons(); //xong tac vu thi start game = 1
//		if(O && Start_Game == 1 && gp_get_mode_uart() == 13 && Da_Gap_VK == 0)   																Gap_Can_Vu_Khi_Smart(); //&& Da_Gap_VK == 0
//		if(O && Start_Game == 1 && CB_XI_LANH_GIU_VU_KHI_SAU == 0 && gp_get_mode_uart() == 13 && Da_Gap_VK ==1 )Gap_Can_Vu_Khi_V2(); //CB_XI_LANH_KEP_VU_KHI_TRUOC
////		if(Bit_Be_Cua == 1)																						 Auto_Be_Cua();
//		if(TAM_GIAC && Start_Game == 1 && State_CB_Giu_VK == 0 && !L2 && gp_get_mode_uart() == 13) 							Nhich_Xung_LapVK();
//		//if(VUONG && Start_Game == 1 && gp_get_mode_uart() == 13 )					 												 							Giu_Vu_Khi_V2(); //Can_Nang_Ha();//Nang_Ha_Delay(); // su kien cuoi cung
//	if(VUONG && Start_Game == 1 && gp_get_mode_uart() == 13 ) Auto_Lap_VK_Version_2();
//		Nhay_Den(); /// X
//		//if(Start_Game == 0 && O) Auto_Be_Cua();
//		if(CB_XI_LANH_GIU_VU_KHI == 0)		State_CB_Giu_VK = 1;
//					
//=====================///KHU VUC 2 TRO DI================================================================================================================
							
//		if((Start_Game == 2 || State_CB_Giu_VK == 1 || L2 && Bit_Giu_Nang == 0) && gp_get_mode_uart() == 13 && Bit_Nang_Ha_Tu_Dong == 0)	Test_nang();
		//if((Start_Game == 2 || State_CB_Giu_VK == 1 || Start_Game ==3) && gp_get_mode_uart() == 13)										Test_DC_Hut_Trai(253);
		//if((Start_Game == 2 || State_CB_Giu_VK == 1 || Start_Game ==3)&& gp_get_mode_uart() == 13)										Test_DC_Hut_Phai(253);
//		if(Start_Game == 2 && RJOY ) Chay_Dat_KFS_KV3();
//		if(Start_Game ==2 && O && Use_WEAPONE == 0 ) Lay_Giao_MR_Nhat();
//		else if(Start_Game ==2 && O && Use_WEAPONE == 1) Vut_Giao_MR_Nhat();
		
		
		//else if ( Start_Game ==2 && O && Use_WEAPONE == 1 && Bit_Tha_Vu_khi == 1) Tha_Vu_Khi();
		
		//if(Start_Game == 2) DIEU_KHIEN_NANG_HA_STEP();
//		if(Start_Game == 2 && O)SET_TARGET_NANG_HA(1000);
//		if(Start_Game == 2 && VUONG)SET_TARGET_NANG_HA(600);
		
////=======================//KHU VUC 3=======================================================================================================================			
//		//if(R1 && TOUCHPAD)		  Bit_Giu_Nang = 1;
//		if((Bit_Giu_Nang == 1 || Bit_Giu_Nang == 2|| Start_Game ==3))	NANG_R2();
////		Chon_Mode_Nang();
////		if(Start_Game ==3 && Bit_Nang_Tu_Dong == 1)    Chay_Vi_Tri_Nang();
////		if(Start_Game ==3 && Bit_Nang_Tu_Dong == 2)    Chay_Vi_Tri_Nang_2();
//		if(Start_Game == 3 && ENCODER_NANG_HA < 600)   Block_Nang();
//		if(Start_Game == 3 && O) XI_LANH_GIU_VU_KHI_TRUOC_OFF;
//		//if(Start_Game == 3 && VUONG) Ha_Vu_Khi();
////		if(Bit_LockNang == 1) XI_LANH_KHOA_R2_ON;
////		if(Bit_LockNang == 0) XI_LANH_KHOA_R2_OFF;
//		
//		//*CHAY VI TRI KHI START_GAME = 4 --> "DEN VANG" 
//		//	if(State_Mid_Run_Mode_4 == 1) Mode_4_VT_Giua(); 
//		 if(Start_Game == 4 && TAM_GIAC)  Chay_Vi_Tri_Giua_San_Xanh(); //Mode_4_VT_Giua();   //Chay_Vi_Tri_Giua_San_Do();
//		 
//		// if(State_Mid_Run_Mode_4 == 1) 		Mode_4_VT_Giua(); 		
//		 if(Start_Game == 4 && VUONG) Chay_Vi_Tri_Trai_San_Xanh(); //Mode_4_VT_Trai();	//Chay_Vi_Tri_Trai_San_Xanh(); //Mode_4_VT_Trai();
//		 if(Start_Game == 4 && O) 		Chay_Vi_Tri_Phai_San_Xanh(); //Mode_4_VT_Phai()
//		
////==========================================================================================================================================================
}












//////Commands ALL Right Here !


////#######################################################################
////################### 						 ######################################
////###################    SAN DO	   ######################################
////###################							 ######################################
////#######################################################################

//void ALL_DIEU_KHIEN_CO_CAU_SAN_DO(void)
//{
//		//quet_tay_game();
//		if(gp_get_mode_uart() == 13)      chuyen_vung();					
//		Reset_Co_Cau();
//		if(gp_get_mode_uart() == 13)			Chon_Mode();
//		if (CT_HANH_TRINH_HA == 1) 				RESET_ENCODER(2);
//	
//	  if(X && Start_Game ==0 && State_CB_Giu_VK == 0 && !L2 && gp_get_mode_uart() == 13)		Start_Weapons_San_Xanh();
//		if(O && Start_Game == 1 && gp_get_mode_uart() == 13 && Da_Gap_VK == 0)   							Gap_Can_Vu_Khi_Smart();
//		if(O && Start_Game == 1 && CB_XI_LANH_GIU_VU_KHI_SAU == 0 && gp_get_mode_uart() == 13 &&  Da_Gap_VK ==1 ) 	Gap_Can_Vu_Khi_V2_San_Xanh();
//		if(VUONG && Start_Game == 1 && gp_get_mode_uart() == 13 )					 												 Giu_Vu_Khi_V2();
//		if(TAM_GIAC && Start_Game == 1 && State_CB_Giu_VK == 0 && !L2 && gp_get_mode_uart() == 13) Nhich_Xung_LapVK();
//		Nhay_Den();
//		if(CB_XI_LANH_GIU_VU_KHI == 0)		State_CB_Giu_VK = 1;
//					
////=====================///KHU VUC 2 TRO DI================================================================================================================
//							
//		if((Start_Game == 2 || State_CB_Giu_VK == 1 || L2 && Bit_Giu_Nang == 0) && gp_get_mode_uart() == 13 && Bit_Nang_Ha_Tu_Dong == 0)	Test_nang();
//		if((Start_Game == 2 || State_CB_Giu_VK == 1 || Start_Game ==3) && gp_get_mode_uart() == 13)										Test_DC_Hut_Trai(253);
//		if((Start_Game == 2 || State_CB_Giu_VK == 1 || Start_Game ==3)&& gp_get_mode_uart() == 13)										Test_DC_Hut_Phai(253);
//		if(Start_Game == 2 && RJOY ) Chay_Dat_KFS_KV_San_Xanh(); /// chua sua
//		if(Start_Game ==2 && O && Use_WEAPONE == 0 ) Lay_Giao_MR_Nhat();
//		else if(Start_Game ==2 && O && Use_WEAPONE == 1) Vut_Giao_MR_Nhat();
//		
//		
//		//if(Start_Game == 2 && RJOY ) Chay_Dat_KFS_KV_San_Do();
//		//if(Start_Game == 2 && O)Bit_Be_Cua_San_Xanh = 1;
////		if(Start_Game == 2 && VUONG)SET_TARGET_NANG_HA(600);
//		
////=======================//KHU VUC 3=======================================================================================================================			
//			if((Bit_Giu_Nang == 1 || Bit_Giu_Nang == 2|| Start_Game ==3))	NANG_R2();
////		Chon_Mode_Nang();
////		if(Start_Game ==3 && Bit_Nang_Tu_Dong == 1)    Chay_Vi_Tri_Nang();
////		if(Start_Game ==3 && Bit_Nang_Tu_Dong == 2)    Chay_Vi_Tri_Nang_2();
//		if(Start_Game == 3 && ENCODER_NANG_HA < 600)   Block_Nang();
//		//if(Start_Game == 3 && VUONG) Ha_Vu_Khi();
//		if(Bit_LockNang == 1) XI_LANH_KHOA_R2_ON;
//		if(Bit_LockNang == 0) XI_LANH_KHOA_R2_OFF;
//		
//		//*CHAY VI TRI KHI START_GAME = 4 --> "DEN VANG" 
//		//	if(State_Mid_Run_Mode_4 == 1) Mode_4_VT_Giua(); 
//		 if(Start_Game == 4 && TAM_GIAC)  Chay_Vi_Tri_Giua_San_2(); //Mode_4_VT_Giua();   //Chay_Vi_Tri_Giua_San_Do();
//		 
//		// if(State_Mid_Run_Mode_4 == 1) 		Mode_4_VT_Giua(); 		
//		 if(Start_Game == 4 && VUONG) Chay_Vi_Tri_Trai_San_2(); //Mode_4_VT_Trai();	//Chay_Vi_Tri_Trai_San_Xanh(); //Mode_4_VT_Trai();
//		 if(Start_Game == 4 && O) 		Chay_Vi_Tri_Phai_San_2(); //Mode_4_VT_Phai()
//		
//		//*CHAY VI TRI KHI START_GAME = 4 --> "DEN VANG" 
//		//	if(State_Mid_Run_Mode_4 == 1) Mode_4_VT_Giua(); 
//		// if(Start_Game == 4 && TAM_GIAC)  Chay_Vi_Tri_Giua_San_Do(); //Mode_4_VT_Giua();   //Chay_Vi_Tri_Giua_San_Do();
//		 
//		// if(State_Mid_Run_Mode_4 == 1) 		Mode_4_VT_Giua(); 		
//		 //if(Start_Game == 4 && VUONG) Chay_Vi_Tri_Trai_San_Do(); //Mode_4_VT_Trai();	//Chay_Vi_Tri_Trai_San_Xanh(); //Mode_4_VT_Trai();
//		 //if(Start_Game == 4 && O) 		Chay_Vi_Tri_Phai_San_Do(); //Mode_4_VT_Phai()

//		
//		
//}