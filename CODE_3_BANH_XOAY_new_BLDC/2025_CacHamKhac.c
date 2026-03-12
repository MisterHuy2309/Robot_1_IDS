#include <stdlib.h>
#include <math.h>
vu16 laser_truoc, laser_trai , laser_phai , Laser_Lap_Vu_Khi_Duoi; 
vs32 NanghaR2;
int Bt_Tay_Nang_Ha_Filter = 0 , Bt_Tay_Ra_Vao_Filter = 0; 
int Laze_Trai_Value,Laze_Phai_Value , Laze_Ria_Trai_Value , Laze_Ria_Phai_Value;
int Reset_Tay = 1;
int target_len_xuong = -1;
int target_ra_vao = -1;
int TARGET_ENCODER_NANG_HA;
int startbitchoc = 0;
int Bit_Giu_KFS_Trai = 0 , Bit_Giu_KFS_Phai = 0;
int Cam_KFS_Trai = 1 , Cam_KFS_Phai = 0;
int L1_truoc = 0;
int Da_Kich_Hoat_Trai = 0;
int Touchpad_truoc = 0;
int Cho_Phep_Thu_Trai = 0 , Dang_Giu_ToHop_Trai = 0;
vs32 Check_fix_laze, Check_fix_Trai, Check_fix_Phai , Check_IMU_fix ,nho_IMU ;
int Da_Kich_Hoat_Phai = 0;
int Dang_Giu_ToHop_Phai = 0;
int R1_truoc = 0;
int Bit_Chay_Xoay = 0;
int Da_Gap_VK = 0;
int State_Lay_Giu_VK = 0 , Done_Weapons = 0;
extern int Start_Game;
int Bit_Giu_Nang = 0;
int Bit_Tu_Dong_Chay_Lap_Giao = 0;
int Bit_LockNang = 0;
int Bit_Nang_Tu_Dong = 0 , Bit_Nang_Ha_Tu_Dong = 0 , State_Nang_Tru = 0;
vs32 View_SPEED_NANG;
vu8 View_huong_chay;
int bit_ha =0, bit_nang =0;
int Nang_Giu_Vu_Khi = 320;

extern int Bit_Be_Cua , Bit_Be_Cua_San_Xanh , State_Mid_Run_Mode_4_Blue , State_Left_Run_Mode_4_Blue , State_Right_Run_Mode_4_Blue;
//========== ALL_DEFINE_FILTER_ADC_VALUE==================
//==BIEN_TRO==
#define BT_TAY_RA_VAO										_ADC1_Value[2]	
#define BT_TAY_LEN_XUONG	 							_ADC1_Value[1] 
//==LASER==

#define LAZE_TRAI												_ADC1_Value[11]
#define LAZE_PHAI												_ADC1_Value[10]
#define LAZE_RIA_TRAI										_ADC1_Value[12]
#define LAZE_RIA_PHAI										_ADC1_Value[13]



void Tinh_Toan_ADC(void)
{	
	//==Khai_Bao_Cuc_Bo_Bien_Tro & Laser==
	static unsigned int BT_TAY_RA_VAO_CONTROLL = 0, 		BT_RA_VAO_SUM = 0;
	static unsigned int BT_TAY_LEN_XUONG_CONTROLL = 0, 	BT_TAY_LEN_XUONG_SUM = 0;
	// Laser
	static unsigned int LAZE_TRAI_CONTROLL = 0, 				LAZE_TRAI_SUM = 0;
	static unsigned int LAZE_PHAI_CONTROLL = 0, 				LAZE_PHAI_SUM = 0;
	static unsigned int LAZE_RIA_TRAI_CONTROLL = 0, 		LAZE_RIA_TRAI_SUM = 0;
	static unsigned int LAZE_RIA_PHAI_CONTROLL = 0, 		LAZE_RIA_PHAI_SUM = 0;
	
	
	//=================CALCULATOR ADC VALUES =================
	if (BT_TAY_RA_VAO_CONTROLL++ < 200)
	{
		BT_RA_VAO_SUM += BT_TAY_RA_VAO;
	}
	else
	{
		Bt_Tay_Nang_Ha_Filter = BT_RA_VAO_SUM / 200;
		BT_TAY_RA_VAO_CONTROLL = 0;
		BT_RA_VAO_SUM = 0;
	}
	
	if (BT_TAY_LEN_XUONG_CONTROLL++ < 200)
	{
		BT_TAY_LEN_XUONG_SUM += BT_TAY_LEN_XUONG;
	}
	else
	{
		Bt_Tay_Ra_Vao_Filter = BT_TAY_LEN_XUONG_SUM / 200;
		BT_TAY_LEN_XUONG_CONTROLL = 0;
		BT_TAY_LEN_XUONG_SUM = 0;
	}
	
	//==== Laser ======
	
	if (LAZE_TRAI_CONTROLL++ < 700)
	{
		LAZE_TRAI_SUM += LAZE_TRAI;
	}
	else
	{
		Laze_Trai_Value = LAZE_TRAI_SUM / 700;
		LAZE_TRAI_CONTROLL = 0;
		LAZE_TRAI_SUM = 0;
	}
	
	if (LAZE_PHAI_CONTROLL++ < 700)
	{
		LAZE_PHAI_SUM += LAZE_PHAI;
	}
	else
	{
		Laze_Phai_Value = LAZE_PHAI_SUM / 700;
		LAZE_PHAI_CONTROLL = 0;
		LAZE_PHAI_SUM = 0;
	}
	
	////==== LAZE RIA ===========
	if (LAZE_RIA_TRAI_CONTROLL++ < 700)
	{
		LAZE_RIA_TRAI_SUM += LAZE_RIA_TRAI;
	}
	else
	{
		Laze_Ria_Trai_Value = LAZE_RIA_TRAI_SUM / 700;
		LAZE_RIA_TRAI_CONTROLL = 0;
		LAZE_RIA_TRAI_SUM = 0;
	}
	
	if (LAZE_RIA_PHAI_CONTROLL++ < 700)
	{
		LAZE_RIA_PHAI_SUM += LAZE_RIA_PHAI;
	}
	else
	{
		Laze_Ria_Phai_Value = LAZE_RIA_PHAI_SUM / 700;
		LAZE_RIA_PHAI_CONTROLL = 0;
		LAZE_RIA_PHAI_SUM = 0;
	}
	
}



/////==== CONTROLL_BIEN_TRO_DONG_CO==========

//--TAY_LEN_XUONG

vs32 Min_BT_Tay_Len_Xuong = 900;  //1450
vs32 Max_BT_Tay_Len_Xuong = 2999;

vs32 SPEED_MAX_LEN    = 170; // t?c d? t?i da khi L�N
vs32 SPEED_MIN_LEN    = 15;

vs32 SPEED_MAX_XUONG  = 170; // t?c d? t?i da khi XU?NG
vs32 SPEED_MIN_XUONG  = 10;

vs32 DEAD_ZONE = 8;          // sai s? cho ph�p
vs32 DIST_GIAM_TOC = 210;    // kho?ng b?t d?u gi?m t?c
vs32 ACC_STEP = 5;           // bu?c tang/gi?m t?c
vs32 BLOCK_DC_TAY_NANG_HA = 13;   // =10 gi? l?c | =0 d?ng t? do
int TocDoDC_Tay_Nang_Ha , TocDoDC_Tay_Ra_Vao;
static vs32 speed_now = 0;   // t?c d? hi?n t?i (gi? gi?a c�c v�ng)




void Vi_Tri_DC_Tay_Len_Xuong(int target)
{
    static int target_hold = -1;
    static int active = 0;
    static int last_dir = 0;

    int error, dist, speed_target, feedback, dir;
    vs32 SPEED_MAX, SPEED_MIN;

    /* ===== NH?N TARGET M?I ===== */
    if (target != -1 && target != target_hold)
    {
        if (target < Min_BT_Tay_Len_Xuong) target = Min_BT_Tay_Len_Xuong;
        if (target > Max_BT_Tay_Len_Xuong) target = Max_BT_Tay_Len_Xuong;

        target_hold = target;
        active = 1;
        speed_now = 0;
        last_dir = 0;
    }

    /* ===== KH�NG C� L?NH ? KH�NG L�M G� ===== */
    if (!active) return;

    /* ===== FEEDBACK ===== */
    feedback = Bt_Tay_Nang_Ha_Filter;
    error = target_hold - feedback;
    dist  = abs(error);

    /* ===== �� T?I V? TR� ===== */
    if (dist <= DEAD_ZONE)
    {
        DC_TAY_LEN_XUONG(0);
        speed_now = 0;
        TocDoDC_Tay_Nang_Ha = 5; /// Toc Giu Tay
        active = 0;          // <<< QUAN TR?NG: K?T TH�C L?NH
        return;
    }

    /* ===== X�C �?NH CHI?U ===== */
    dir = (error > 0) ? +1 : -1;

    if (dir != last_dir)
    {
        speed_now = 0;
        last_dir = dir;
    }

    /* ===== CH?N BI�N ===== */
    if ((feedback <= Min_BT_Tay_Len_Xuong && dir < 0) ||
        (feedback >= Max_BT_Tay_Len_Xuong && dir > 0))
    {
        DC_TAY_LEN_XUONG(0);
        speed_now = 0;
        active = 0;
        return;
    }

    /* ===== SPEED THEO CHI?U ===== */
    if (dir > 0)
    {
        SPEED_MAX = SPEED_MAX_LEN;
        SPEED_MIN = SPEED_MIN_LEN;
    }
    else
    {
        SPEED_MAX = SPEED_MAX_XUONG;
        SPEED_MIN = SPEED_MIN_XUONG;
    }

    /* ===== SPEED TARGET ===== */
    if (dist >= DIST_GIAM_TOC)
        speed_target = SPEED_MAX;
    else
        speed_target = (dist * SPEED_MAX) / DIST_GIAM_TOC;

    if (speed_target < SPEED_MIN)
        speed_target = SPEED_MIN;

    /* ===== GIA T?C ===== */
    if (speed_now < speed_target)
        speed_now += ACC_STEP;
    else if (speed_now > speed_target)
        speed_now -= ACC_STEP;

    /* ===== XU?T MOTOR ===== */
    DC_TAY_LEN_XUONG(-dir * speed_now);
    TocDoDC_Tay_Nang_Ha = speed_now;
}






//============================================================
///--TAY_RA_VAO
vs32 Min_BT_Tay_Ra_Vao = 1800;
vs32 Max_BT_Tay_Ra_Vao = 4080;

vs32 SPEED_MAX_LEN_RA_VAO   = 250;
vs32 SPEED_MIN_LEN_RA_VAO   = 25;

vs32 SPEED_MAX_XUONG_RA_VAO = 250;
vs32 SPEED_MIN_XUONG_RA_VAO = 30;

vs32 DEAD_ZONE_RA_VAO     = 8;
vs32 DIST_GIAM_TOC_RA_VAO = 250;
vs32 ACC_STEP_RA_VAO      = 4;

vs32 speed_now_ra_vao = 0;
int  TocDoDC_Tay_Ra_Vao = 0;


void Vi_Tri_DC_Tay_Ra_Vao(int target)
{
    static int target_hold = -1;
    static int active = 0;
    static int last_dir = 0;

    int error, dist, speed_target, feedback, dir;
    vs32 speed_max, speed_min;

    /* ===== NH?N TARGET M?I ===== */
    if (target != -1 && target != target_hold)
    {
        if (target < Min_BT_Tay_Ra_Vao) target = Min_BT_Tay_Ra_Vao;
        if (target > Max_BT_Tay_Ra_Vao) target = Max_BT_Tay_Ra_Vao;

        target_hold = target;
        active = 1;
        speed_now_ra_vao = 0;
        last_dir = 0;
    }

    /* ===== KH�NG C� L?NH ? KH�NG L�M G� ===== */
    if (!active) return;

    /* ===== FEEDBACK ===== */
    feedback = Bt_Tay_Ra_Vao_Filter;
    error = target_hold - feedback;
    dist  = abs(error);

    /* ===== �� T?I V? TR� ===== */
    if (dist <= DEAD_ZONE_RA_VAO)
    {
        DONG_CO_TAY_RA_VAO(0);
        speed_now_ra_vao = 0;
        TocDoDC_Tay_Ra_Vao = 0;
        active = 0;                 // <<< K?T TH�C L?NH
        return;
    }

    /* ===== X�C �?NH CHI?U ===== */
    dir = (error > 0) ? +1 : -1;    // +1: ra | -1: v�o

    if (dir != last_dir)
    {
        speed_now_ra_vao = 0;
        last_dir = dir;
    }
    /* ===== CH?N BI�N ===== */
    if ((feedback <= Min_BT_Tay_Ra_Vao && dir < 0) ||
        (feedback >= Max_BT_Tay_Ra_Vao && dir > 0))
    {
        DONG_CO_TAY_RA_VAO(0);
        speed_now_ra_vao = 0;
        active = 0;
        return;
    }
    /* ===== SPEED THEO CHI?U ===== */
    if (dir > 0)    // RA
    {
        speed_max = SPEED_MAX_LEN_RA_VAO;
        speed_min = SPEED_MIN_LEN_RA_VAO;
    }
    else            // V�O
    {
        speed_max = SPEED_MAX_XUONG_RA_VAO;
        speed_min = SPEED_MIN_XUONG_RA_VAO;
    }

    /* ===== SPEED TARGET ===== */
    if (dist >= DIST_GIAM_TOC_RA_VAO)
        speed_target = speed_max;
    else
        speed_target = (dist * speed_max) / DIST_GIAM_TOC_RA_VAO;

    if (speed_target < speed_min)
        speed_target = speed_min;

    /* ===== GIA T?C ===== */
    if (speed_now_ra_vao < speed_target)
        speed_now_ra_vao += ACC_STEP_RA_VAO;
    else if (speed_now_ra_vao > speed_target)
        speed_now_ra_vao -= ACC_STEP_RA_VAO;

    /* ===== XU?T MOTOR ===== */
    DONG_CO_TAY_RA_VAO(-dir * speed_now_ra_vao);
    TocDoDC_Tay_Ra_Vao = speed_now_ra_vao;
}



void HAM_PID_NANG_HA(int32_t target_encoder)
{
    /* ================= CONSTANT ================= */
    const int32_t ENCODER_MIN = 0;
    const int32_t ENCODER_MAX = 3775;

    const int32_t STOP_ZONE   = 90;   // v�ng ch?p nh?n (kh�ng PID)
    const int32_t OVER_SHOOT  = 5;    // cho ch?y du 5 xung
    const int32_t SLOW_ZONE   = 80;

    const int32_t SPEED_FAST_UP = -4100;
    const int32_t SPEED_SLOW_UP = -3600;
    const int32_t SPEED_HA      = 400;

    const float KP = 2.3f;
    const float KD = 1.4f;

    /* ================= STATIC =================== */
    static int32_t last_error = 0;
    static uint8_t last_ct_ha = 0;

    /* ================= VARIABLE ================= */
    int32_t encoder = ENCODER_NANG_HA;
    int32_t error, abs_err;
    int32_t speed;

    /* ================= CLAMP TARGET ============== */
    if (target_encoder > ENCODER_MAX) target_encoder = ENCODER_MAX;
    if (target_encoder < ENCODER_MIN) target_encoder = ENCODER_MIN;

    /* ========== RESET ENCODER KHI CHAM CT HA ===== */
    if (CT_HANH_TRINH_HA && !last_ct_ha)
    {
        RESET_ENCODER_2;
    }
    last_ct_ha = CT_HANH_TRINH_HA;

    /* ============ VE HOME KHI TARGET = 0 ========= */
    if (target_encoder == 0)
    {
        if (!CT_HANH_TRINH_HA)
        {
            DC_KHOA_NANG(0);
            DONG_CO_NANG_R1(SPEED_HA);
            last_error = 0;
            return;
        }
        else
        {
            RESET_ENCODER_2;
            DONG_CO_NANG_R1(0);
            DC_KHOA_NANG(0);
            last_error = 0;
            return;
        }
    }

    /* ================= TINH SAI SO =============== */
    error   = target_encoder - encoder;
    abs_err = (error >= 0) ? error : -error;

    /* ============ MAT CAM BIEN =================== */
    if (CB_NANG_TRAI == 0 || CB_NANG_PHAI == 0)
    {
        DONG_CO_NANG_R1(0);
        DC_KHOA_NANG(-125);
        last_error = abs_err;
        return;
    }

    /* ============ DA CHAY DU + OVER SHOOT ========= */
    if (encoder >= (target_encoder + OVER_SHOOT))
    {
        DONG_CO_NANG_R1(0);     // nh? motor n�ng
        DC_KHOA_NANG(-125);    // kh�a co
        last_error = 0;
        return;
    }

    /* ============ DEN GAN � KHONG KEO LAI ========= */
    if (abs_err <= STOP_ZONE)
    {
        DONG_CO_NANG_R1(0);     // KH�NG gi? l?c
        DC_KHOA_NANG(-125);    // kh�a gi?
        last_error = abs_err;
        return;
    }

    /* ============ RA NGOAI STOP ZONE ============== */
    DC_KHOA_NANG(0);          // m? kh�a khi c?n ch?y

    /* ================= PID ======================= */
    if (error > 0)   // ===== NANG =====
    {
        if (abs_err > SLOW_ZONE)
        {
            speed = SPEED_FAST_UP;
        }
        else
        {
            speed = -(KP * abs_err + KD * (abs_err - last_error));

            if (speed < SPEED_FAST_UP) speed = SPEED_FAST_UP;
            if (speed > SPEED_SLOW_UP) speed = SPEED_SLOW_UP;
        }
        DONG_CO_NANG_R1(speed);
    }
    else             // ===== HA =====
    {
        DONG_CO_NANG_R1(SPEED_HA);
    }

    last_error = abs_err;
}


int8_t HAM_CHAY_VI_TRI_NANG_HA(int32_t target_encoder)
{
    const int32_t ENCODER_MIN = 0;
    const int32_t ENCODER_MAX = 3775;

    const int32_t STOP_ZONE  = 10;
    const int32_t SPEED_NANG = -5500;
    const int32_t SPEED_HA   = 1000;

    int32_t encoder;
    int32_t error;
    int8_t  chieu_nang = 0;   // -1: h? | 0: d?ng | 1: n�ng

    // ===== CH? CH?Y KHI C� L?NH =====
    if (Bit_Nang_Ha_Tu_Dong == 0)
    {
        DONG_CO_NANG_R1(0);
        return 0;
    }

    // ===== GI?I H?N TARGET =====
    if (target_encoder > ENCODER_MAX)      target_encoder = ENCODER_MAX;
    else if (target_encoder < ENCODER_MIN) target_encoder = ENCODER_MIN;

    encoder = ENCODER_NANG_HA;
    error   = target_encoder - encoder;

    // ===== �� T?I V? TR� =====
    if (abs(error) <= STOP_ZONE)
    {
        DONG_CO_NANG_R1(0);
        DC_KHOA_NANG(-125);
        Bit_Nang_Ha_Tu_Dong = 0;
        return 0;
    }

    // ===== X�C �?NH HU?NG M?I L?N =====
    if (error > STOP_ZONE)
        chieu_nang = 1;        // n�ng
    else if (error < -STOP_ZONE)
        chieu_nang = -1;       // h?
    else
        chieu_nang = 0;

    // ===== CH?Y MOTOR =====
    if (chieu_nang == 1)
    {
        DONG_CO_NANG_R1(SPEED_NANG);
        DC_KHOA_NANG(0);
    }
    else if (chieu_nang == -1)
    {
        DONG_CO_NANG_R1(SPEED_HA);
        DC_KHOA_NANG(0);
    }
    else
    {
        DONG_CO_NANG_R1(0);
    }

    View_SPEED_NANG = (chieu_nang == 1) ? SPEED_NANG : SPEED_HA;
    View_huong_chay = chieu_nang;

    return chieu_nang;   // <<< -1 / 0 / 1
}






void SET_TARGET_NANG_HA(int32_t target)
{
    TARGET_ENCODER_NANG_HA = target;
    Bit_Nang_Ha_Tu_Dong = 1;
    //chieu_nang = 0;  
}




int8_t HAM_CHAY_VI_TRI_TAY_PHAI_PID(vs32 target_encoder)
{
    const vs32 ENCODER_MIN = 0;
    const vs32 ENCODER_MAX = 4000;

    const vs32 STOP_ZONE = 5;

    const vs32 SPEED_MAX = 3500;
    const vs32 SPEED_MIN = 200;

    float KP = 2.0;
    float KI = 0.02;
    float KD = 1.2;

    static float integral = 0;
    static vs32 last_error = 0;

    vs32 encoder;
    vs32 error;
    vs32 output;
    vs32 derivative;

    int8_t huong = 0;

    // =========================
    // ĐỌC ENCODER
    // =========================
    encoder = ENCODER_TAY_PHAI;

    // =========================
    // GIỚI HẠN TARGET
    // =========================
    if(target_encoder > ENCODER_MAX) target_encoder = ENCODER_MAX;
    if(target_encoder < ENCODER_MIN) target_encoder = ENCODER_MIN;

    error = target_encoder - encoder;

    // =========================
    // BẢO VỆ CẢM BIẾN
    // CB_TAY_PHAI == 0 -> đã chạm
    // =========================

    if((CB_TAY_PHAI == 0) && (error > 0))
    {
        DC_TAY_PHAI(0);
        return 0;
    }

    if((CB_TAY_PHAI == 0) && (error < 0))
    {
        DC_TAY_PHAI(0);
        return 0;
    }

    // =========================
    // TỚI VỊ TRÍ
    // =========================
    if(abs(error) <= STOP_ZONE)
    {
        DC_TAY_PHAI(0);
        integral = 0;
        last_error = 0;
        return 0;
    }

    // =========================
    // PID
    // =========================
    integral += error;

    if(integral > 2000)  integral = 2000;
    if(integral < -2000) integral = -2000;

    derivative = error - last_error;

    output = (vs32)(KP * error + KI * integral + KD * derivative);

    last_error = error;

    // =========================
    // GIỚI HẠN TỐC ĐỘ
    // =========================
    if(output > SPEED_MAX)  output = SPEED_MAX;
    if(output < -SPEED_MAX) output = -SPEED_MAX;

    if(abs(output) < SPEED_MIN)
    {
        if(output > 0) output = SPEED_MIN;
        else output = -SPEED_MIN;
    }

    // =========================
    // CHẠY MOTOR
    // =========================
    DC_TAY_PHAI(output);

    if(output > 0) huong = 1;
    else huong = -1;

    return huong;
}





// ===== THAM SO =====
// Laze_Phai_Value : gi� tr? laser ph?i

// Laze_Trai_Value : gi� tr? laser tr�i

vs32 Bam_Thanh_Laser_Trai_Main(vs32 lazer_stable, vs32 num_dead, vs32 huong_chay)
{
    vs32 error, fix;

    error = Laze_Trai_Value - lazer_stable;
    if (abs(error) <= num_dead) return 0;

    fix = abs(error) * 1;
    if (fix > 1200) fix = 1200;

    if (huong_chay > 0)
        return (error > 0) ? -fix : +fix;
    else
        return (error > 0) ? +fix : -fix;
}

vs32 Bam_Thanh_Laser_Phai_Main(vs32 lazer_stable, vs32 num_dead, vs32 huong_chay)
{
    vs32 error, fix;

    error = Laze_Phai_Value - lazer_stable;
    if (abs(error) <= num_dead) return 0;

    fix = abs(error) * 1;
    if (fix > 1200) fix = 1200;

    if (huong_chay > 0)
        return (error > 0) ? -fix : +fix;
    else
        return (error > 0) ? +fix : -fix;
}



vs32 Ghep_Thanh_Laser_2Ben(int lazer_stable, int num_dead)
{
    vs32 error;
    vs32 fix;

    // error > 0 : lech phai
    // error < 0 : lech tr�i
    error = (Laze_Phai_Value - Laze_Trai_Value) - lazer_stable;

    if (abs(error) <= num_dead)
        return 0;

    fix = abs(error) * 15;

    if (fix > 600) fix = 600;

    if (error > 0)
        return +fix;
    else
        return -fix;
}


vs32 Bam_Thanh_Laser_2Ben(vs32 lazer_stable, vs32 deadband, vs32 huong_chay)
{
    vs32 error_dist;
    vs32 error_angle;

    vs32 fix_dist;
    vs32 fix_angle;

    vs32 laser_avg;
    vs32 laser_diff;

    vs32 fix;  

    laser_avg  = (Laze_Trai_Value + Laze_Phai_Value) / 2;
    laser_diff = (Laze_Trai_Value - Laze_Phai_Value);

    // giữ khoảng cách
    error_dist = laser_avg - lazer_stable;

    if(abs(error_dist) <= deadband) error_dist = 0;

    fix_dist = error_dist * 1;

    if(fix_dist > 1200) fix_dist = 1200;
    if(fix_dist < -1200) fix_dist = -1200;

    // giữ song song
    fix_angle = laser_diff * 2;

    if(fix_angle > 600) fix_angle = 600;
    if(fix_angle < -600) fix_angle = -600;

    fix = fix_dist + fix_angle;

    if(huong_chay > 0)
        return -fix;
    else
        return fix;
}





//==========================================


//==== CONTROLL_NANG_HA_TRU_ROBOT_1=======================

#define SPEED_RUN        40     // toc do choy xa
#define SPEED_NEAR        8     // toc do khi rat gan
#define ERROR_STOP        5     // sai so cho ph�p
#define ERROR_NEAR       100    // v�ng giam toc (encoder)
//s32 Nang_Target = 0;      // vi tr� can toi (encoder)
vs32 Nang_Encoder = 0;
//=========================================================

#define N_CAL 36


static const int mm_vals[] = {
      5,  10,  15,  20,  25,  30,  35,  40,  45,  50,
     55,  60,  65,  70,  75,  80,  85,  90,  95, 100,
    105, 110, 115, 120, 125, 130, 135, 140, 145, 150,
    155, 160, 165, 170, 175, 180
};

static const int adc_vals[] = {
     646,  732,  797,  856,  928,  992, 1052, 1123, 1185, 1246,
    1305, 1365, 1423, 1492, 1538, 1597, 1656, 1690, 1746, 1795,
    1842, 1880, 1924, 1954, 1998, 2036, 2072, 2101, 2132, 2152,
    2183, 2210, 2234, 2255, 2277, 2318
};

int adc_to_mm(int adc_raw)
{
		int i;
    // Gi?i h?n ngo�i b?ng
    if(adc_raw <= adc_vals[0]) return mm_vals[0];
    if(adc_raw >= adc_vals[N_CAL-1]) return mm_vals[N_CAL-1];

    // N?i suy tuy?n t�nh
    for(i = 0; i < N_CAL-1; i++)
    {
        if(adc_raw >= adc_vals[i] && adc_raw <= adc_vals[i+1])
        {
            float t = (float)(adc_raw - adc_vals[i]) /
                      (float)(adc_vals[i+1] - adc_vals[i]);

            return mm_vals[i] + (int)(t * (mm_vals[i+1] - mm_vals[i]) + 0.5f);
        }
    }

    return mm_vals[0]; // fallback
}

/// ------------ Ham Quy Doi Tham So Laser ra cm --------------- ////
void update_laser_truoc(void)
{
    int raw = _ADC1_Filtered[10];
    laser_truoc = adc_to_mm(raw);
}
void update_laser_phai(void)
{
	int Larse_Phai = _ADC1_Filtered[11];
	laser_phai = adc_to_mm(Larse_Phai);
}
void update_laser_trai(void)
{
	int Larse_Trai = _ADC1_Filtered[12];
	laser_trai = adc_to_mm(Larse_Trai);
}
void update_laser_lap_vu_khi(void)
{
	int Larse_Vu_Khi_Duoi = _ADC1_Filtered[13];
	Laser_Lap_Vu_Khi_Duoi = adc_to_mm(Larse_Vu_Khi_Duoi);
}

void All_ADC_Laser_Value(void)
{
	update_laser_truoc();
	update_laser_phai();
	update_laser_trai();
}





//================= Function: CHUYEN DOI CAC CHE DO VA RESET TAT CA TRANG THAI ===================================================================
void Chon_Che_Do() {
		if (gp_get_mode_uart() == 13) {
				if (HOME == 4 && PREV_HOME != 4) {HOME_FLAG ++;}
				PREV_HOME = HOME;
				if (HOME_FLAG >= 2) {HOME_FLAG = 0;}
		} else {HOME_FLAG = 0;}
}

void RESET_ALL_TRANGTHAI() {
		static bool home_pressed_flag = false;
		if (HOME == 4) {
				if (home_pressed_flag == false) {
						touchpad_flag = 0; prev_TOUCHPAD = 0;
					
						CONTROL_TOC_DO(0, 3, 0); xilanh_ban_kep; xilanh_thu_kep; vi_tri = 0;
						cho_phep_chay = false;				
										
						home_pressed_flag = true; 				
				}
		} else {home_pressed_flag = false;}
		
		if (gp_get_mode_uart() == 0) {
				touchpad_flag = 0; prev_TOUCHPAD = 0;	
			
				CONTROL_TOC_DO(0, 3, 0); xilanh_ban_kep; xilanh_thu_kep; Laser_off; vi_tri = 0; 
				cho_phep_chay = false;			
		}
}

/////////////////////////////////////////////////////////////////////////////////////////////

///

static vs32 clamp_vs32(vs32 v, vs32 lo, vs32 hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}


// ---------------------------------------------------------
// Nang Ha R1 
// ---------------------------------------------------------
vs32 ConTroll_Speed (vs32 target, vs32 current, float speed, vs32 cham_cap_2, float ty_le_giam_toc)
{
   
    vs32  khoang_cach;
    vs32  delta;
    float t;
    float delta_f;

    if (speed < 0.0f) speed = -speed;
    if (ty_le_giam_toc <= 0.0f) ty_le_giam_toc = 0.05f;
    if (ty_le_giam_toc > 1.0f)  ty_le_giam_toc = 1.0f;

    khoang_cach = abs(target - current);
    if (khoang_cach == 0)
    return clamp_vs32(current, 0, 30200);

    t = 1.0f;
    if (khoang_cach < cham_cap_2)
        t = (float)khoang_cach / (float)cham_cap_2;

    delta_f = speed * (ty_le_giam_toc +
              (1.0f - ty_le_giam_toc) * t);

    if (delta_f > speed) delta_f = speed;

    delta = (vs32)ceilf(delta_f);
    if (delta < 1) delta = 1;

    if (khoang_cach <= delta)
        current = target;
    else if (current < target)
        current += delta;
    else
        current -= delta;

    return clamp_vs32(current, 0, 30200); /// Gioi han nang ha R1
}




//void Nang_Ha_R2(void)
//{
//    if (TAM_GIAC) 
//    {
//        NanghaR2 = ConTroll_Speed(30200,NanghaR2,10.0f,4200,0.1f);
//        DC_Nang_Ha_R2(NanghaR2);
//    }
//    else if (X)     
//    {
//        NanghaR2 = ConTroll_Speed(0,NanghaR2,10.0f,4200,0.1f);
//        DC_Nang_Ha_R2(NanghaR2);			
//    }
//}

//void Bam_Thanh_Laze_Phai_Truoc(vs32 LazeCapThanh)
//{
//	float Fix_Angle;
//	Fix_Angle = 
//	//MAIN_CONTROL(vs32 _mat_robot,vs32 _huong_chay,vs32 _toc_do,float _gia_toc,float _chay_va_xoay)
//	MAIN_CONTROL(0,900,10,2,0);
//}

//// Chuong Trinh Con Test 

void Cap_Thanh_Lap_Vu_Khi_Trai(vs32 num_Laze_trai , vs32 Tham_So_Cap_Thanh_Trai)
{
	int Fix_Cap_Thanh_Trai;
	Fix_Cap_Thanh_Trai = abs(laser_trai - num_Laze_trai)*5;
	
	if(laser_trai - num_Laze_trai > Tham_So_Cap_Thanh_Trai)
	{
		MAIN_CONTROL(0+Fix_Cap_Thanh_Trai , 0 , 10, 2 , 0 );
	}
	else if(laser_trai - num_Laze_trai < Tham_So_Cap_Thanh_Trai)
	{
		MAIN_CONTROL(0-Fix_Cap_Thanh_Trai , 0 , 10, 2 , 0 );
	}
	else 
		MAIN_CONTROL(0 , 0 , 10, 2 , 0 );
}

void Lap_Mui_Giao()
{
	//Nang_Co_Cau_Len 8000 xung;
	Cap_Thanh_Lap_Vu_Khi_Trai(10 , 20);
}

//void Xoay_nong (void)
//{
//	if (R1 && O && (target_BT_Xoay < Max_BT_Xoay)){
//		bit_xoayTay = 1; 
//		if(L1) Mor_CamRotate = 70;
//		else Mor_CamRotate = 20;
//		Mor_CamRotate_next;
//		target_BT_Xoay = BienTroXoayValue;
//	}
//	else if (R1 && SQUARE && (target_BT_Xoay > Min_BT_Xoay)){
//		bit_xoayTay = 1;
//		if(L1) Mor_CamRotate = 70;
//		else Mor_CamRotate = 20;
//		Mor_CamRotate_back;
//		target_BT_Xoay = BienTroXoayValue;
//	}
//	else bit_xoayTay = 0;
//}



//void Controll_BT_Tay()
//{
//	if (BT_Tay_Ra_Vao < Min_BT_Tay_Ra_Vao)
//		BT_Tay_Ra_Vao = Min_BT_Tay_Ra_Vao;
//	if (BT_Tay_Ra_Vao > Max_BT_Tay_Ra_Vao)
//		BT_Tay_Ra_Vao = Max_BT_Tay_Ra_Vao;

//	if (abs(_ADC1_Filtered[13] - BT_Tay_Ra_Vao) > 2 )
//	{
//		if (_ADC1_Filtered[13] > BT_Tay_Ra_Vao)
//			DONG_CO_TAY_RA;
//		else
//			DONG_CO_TAY_VAO;

//		speed_temp = abs(_ADC1_Filtered[13] - BT_Tay_Ra_Vao)*5;
//		if (speed_temp > 250) // 250
//			speed_temp = 250;
//		if (speed_temp < 10)  // 200
//			speed_temp = 10;

//		DONG_CO_TAY_RA_VAO = speed_temp;
//	}
//	else  DONG_CO_TAY_RA_VAO = 8 ;
//}


//void Controll_BT_Tay_Ra_Vao()
//{
//if (BT_Tay_Ra_Vao < Min_BT_Tay_Ra_Vao)
//		BT_Tay_Ra_Vao = Min_BT_Tay_Ra_Vao;
//	if (BT_Tay_Ra_Vao > Max_BT_Tay_Ra_Vao)
//		BT_Tay_Ra_Vao = Max_BT_Tay_Ra_Vao;

//	if (abs(Bt_Tay_Ra_Vao_Filter - BT_Tay_Ra_Vao) > 1 )
//	{
//		speed_temp = (abs(Bt_Tay_Ra_Vao_Filter - BT_Tay_Ra_Vao))*5;
//		if (Bt_Tay_Ra_Vao_Filter > BT_Tay_Ra_Vao)
//		{
//			DONG_CO_TAY_RA;
//			if (speed_temp > 100) 
//				speed_temp = 100; 	
//			if (speed_temp < 40)  
//					speed_temp = 40;
//		}
//		else 
//		{
//			DONG_CO_TAY_VAO;
//			if (speed_temp > 100) 
//				speed_temp = 100;
//			if (speed_temp < 40)  
//				speed_temp = 40;
//		}
//		DONG_CO_TAY_RA_VAO = speed_temp; 
//	}
//	else DONG_CO_TAY_RA_VAO = 0;
//}



//void Controll_BT_Tay_Len_Xuong()
//{
//if (BT_Tay_Len_Xuong < Min_BT_Tay_Len_Xuong)
//		BT_Tay_Len_Xuong = Min_BT_Tay_Len_Xuong;
//	if (BT_Tay_Len_Xuong > Max_BT_Tay_Len_Xuong)
//		BT_Tay_Len_Xuong = Max_BT_Tay_Len_Xuong;

//	if (abs(Bt_Tay_Nang_Ha_Filter - BT_Tay_Len_Xuong) > 1 )
//	{
//		speed_temp = (abs(Bt_Tay_Nang_Ha_Filter - BT_Tay_Len_Xuong))*5;
//		if (Bt_Tay_Nang_Ha_Filter > BT_Tay_Len_Xuong)
//		{
//			DC_TAY_LEN;
//			if (speed_temp > 50) 
//				speed_temp = 50; 	
//			if (speed_temp < 10)  
//					speed_temp = 10;
//		}
//		else 
//		{
//			DC_TAY_XUONG;
//			if (speed_temp > 50) 
//				speed_temp = 50;
//			if (speed_temp < 10)  
//				speed_temp = 10;
//		}
//		DC_TAY_LEN_XUONG = speed_temp; 
//	}
//	else DC_TAY_LEN_XUONG = 0;
//}


//int Max_BT_Tay_Len_Xuong = 500;
//int Min_BT_Tay_Len_Xuong = 50;
//int BT_Tay_Len_Xuong;

//int speed_temp = 0;
//int Max_BT_Tay_Ra_Vao = 500;
//int Min_BT_Tay_Ra_Vao = 50;
//int BT_Tay_Ra_Vao;

//void Controll_BT_Tay_Len_Xuong_2()
//{
//    int error;   

//    if (BT_Tay_Len_Xuong < Min_BT_Tay_Len_Xuong)
//        BT_Tay_Len_Xuong = Min_BT_Tay_Len_Xuong;
//    if (BT_Tay_Len_Xuong > Max_BT_Tay_Len_Xuong)
//        BT_Tay_Len_Xuong = Max_BT_Tay_Len_Xuong;

//    error = abs(_ADC1_Filtered[13] - BT_Tay_Len_Xuong);   

//    if (error > 1 )
//    {
//        speed_temp = error * 5;

//        // ===== TH�M V�NG GIaM ToC =====
//        if (error <= 6)               // rat gan ngu?ng
//            speed_temp = error * 3;   // giam cham hon
//        if (_ADC1_Filtered[13] > BT_Tay_Len_Xuong)
//        {
//            DC_TAY_LEN;
//            if (speed_temp > 100)
//                speed_temp = 100;
//            if (speed_temp < 50)
//                speed_temp = 20;
//        }
//        else
//        {
//            DC_TAY_XUONG;
//            if (speed_temp > 100)
//                speed_temp = 100;
//            if (speed_temp < 50)
//                speed_temp = 20;
//        }

//        DC_TAY_LEN_XUONG = speed_temp;
//    }
//    else
//        DC_TAY_LEN_XUONG = 0;
//}



////void Nang_Ha_R2(void)
////{
////    if (TAM_GIAC) 
////    {
////        NanghaR2 = ConTroll_Speed(30200,NanghaR2,10.0f,4200,0.1f);
////        DC_Nang_Ha_R2(NanghaR2);
////    }
////    else if (X)     
////    {
////        NanghaR2 = ConTroll_Speed(0,NanghaR2,10.0f,4200,0.1f);
////        DC_Nang_Ha_R2(NanghaR2);			
////    }
////}

////void Bam_Thanh_Laze_Phai_Truoc(vs32 LazeCapThanh)
////{
////	float Fix_Angle;
////	Fix_Angle = 
////	//MAIN_CONTROL(vs32 _mat_robot,vs32 _huong_chay,vs32 _toc_do,float _gia_toc,float _chay_va_xoay)
////	MAIN_CONTROL(0,900,10,2,0);
////}



//void DieuKhien_Nang_Encoder(vs32 target)
//{
//    vs32 error;
//    int speed;

//    // ==== �OC ENCODER ====
//    Nang_Encoder = READ_ENCODER_3();
//    error = target - Nang_Encoder;

//    // ==== H�NH TR�NH DUOI ====
//    if (CT_HANH_TRINH_HA == 1)
//    {
//        RESET_ENCODER(3);
//        DONG_CO_NANG = 0;
//        DC_KHOA_NANG(0);	
//        return;
//    }

//    // ==== H�NH TR�NH TR�N ====
//    if (CB_NANG_PHAI && CB_NANG_TRAI && error > 0)
//    {
//        DONG_CO_NANG = 8;
//        DC_KHOA_NANG(20000);
//        return;
//    }

//    // ==== �� TOI VI TR� ====
//    if (abs(error) <= ERROR_STOP)
//    {
//        DONG_CO_NANG = SPEED_NEAR;
//        DC_KHOA_NANG(20000);
//        return;
//    }

//    // ==== CHON CHIEU ====
//    if (error > 0)
//        DONG_CO_NANG_LEN;
//    else
//        DONG_CO_NANG_XUONG;

//    // ==== �ANG CHAY - MO KH�A DC ====
//    DC_KHOA_NANG(0);

//    // ==== GIAM TOC DAN ====
//    error = abs(error);

//    if (error > ERROR_NEAR)
//    {
//        speed = SPEED_RUN;   // ch?y d?u
//    }
//    else
//    {
//        // gi?m tuy?n t�nh t? 40 ? 8
//        speed = SPEED_NEAR + (error * (SPEED_RUN - SPEED_NEAR)) / ERROR_NEAR;
//    }

//    if (speed < SPEED_NEAR) speed = SPEED_NEAR;

//    DONG_CO_NANG = speed;
//}


/////===TEST_DEFAULT_CONFIG

//void Test_Dc_Tay_UP_Down(int speedtest , int speed_giu)
//{
//	if(TAM_GIAC) DC_TAY_LEN,  DC_TAY_LEN_XUONG = speedtest ; 
//	else if(X) 	DC_TAY_XUONG,  DC_TAY_LEN_XUONG = speedtest ; 
//	else DC_TAY_LEN_XUONG = speed_giu;
//}

//void Test_Dc_Tay_Right_Left(int speedtest , int speed_giu)
//{
//	if(!R1 && VUONG) 		DONG_CO_TAY_RA,  DONG_CO_TAY_RA_VAO = speedtest ; 
//	else if(!R1 && O) 	DONG_CO_TAY_VAO,  DONG_CO_TAY_RA_VAO = speedtest ; 
//	else DONG_CO_TAY_RA_VAO = speed_giu;
//}

//void Test_Lay_KFS(int num_hold)
//{
//    if (R1 && VUONG)
//    {
//        DC_HUT_TRAI = num_hold;
//        XI_LANH_TAY_TRAI_SAU_RA;
//        XI_LANH_TAY_TRAI_TRUOC_RA;
//    }
//    else if (R1 && O)
//    {
//        DC_HUT_PHAI = num_hold;
//        XI_LANH_TAY_PHAI_SAU_RA;
//        XI_LANH_TAY_PHAI_TRUOC_RA;
//    }
//    else
//    {
//        DC_HUT_TRAI = 0;
//        XI_LANH_TAY_TRAI_SAU_VAO;
//        XI_LANH_TAY_TRAI_TRUOC_VAO;
//        XI_LANH_TAY_PHAI_SAU_VAO;
//        XI_LANH_TAY_PHAI_TRUOC_VAO;
//    }

//    if (OPTIONS)
//    {
//        XI_LANH_TRAI_NHA_FFS_ON;
//        XI_LANH_PHAI_NHA_FFS_ON;
//    }
//}


//void Test_Nang_Ha (int Toc_nang ,  int Toc_giu)
//{
//	if(TAM_GIAC) 	DONG_CO_NANG_LEN ,	DONG_CO_NANG = Toc_nang;
//	else if (X)		DONG_CO_NANG_XUONG ,DONG_CO_NANG = Toc_nang;
//	else 					DONG_CO_NANG = Toc_giu;
//}

//void Test_Cap_Thanh_Chay_Trai()
//{
//	 if(L1&&!TOI&&!TRAI&&!PHAI&&!LUI){MAIN_CONTROL(0,-900,30,2,0);}
//}

///LO TRINH CODE ROBOT_1==========

//TAM GIAC TU DONG CHAY RA LAY CAN VU KHI GIAO

// L1: *CHAY KHU VUC 2 - KET HOP VOI HAM CAP THANH (GIU L1 DE DI CHUYEN HUONG TRAI)
// R1: *CHAY KHU VUC 2 - KET HOP VOI HAM CAP THANH (GIU R1 DE DI CHUYEN HUONG PHAI)

// L2: *FULL XI LANH TR�I + DC HUT TRAI --- else THU XI LANH VE, DUNG DONG CO HUT 
// R2: *FULL XI LANH PHAI + DC HUT PHAI --- else THU XI LANH VE, DUNG DONG CO HUT

// DE THA KFS SAU KHI GIU CUA R1--- GIU R2 HOAC L2 VA BAM TOUCHPAD DE NHA KFS
// VUONG: *VIET 1 HAM NANG HA TU DONG DUA VAO CAM BIEN, LAZE DE NANG HA TU DONG, BAT TAT NANG HA TU DONG



///===KHU_VUC_1====
// X:        CHAY TU DONG TOI VI TRI VA TU DONG DIEU KHIEN TAY LAP MUI GIAO
// X lan 2:  GAP MUI GIAO CHO DEN KHI CB MUI GIAO SAU NHAN THI MOI CHAY XOAY THEO HUONG 900 
// TOUCHPAD: NHAY DEN CHO R2 NHA VU KHI
//

// TAM GIAC: CHAY RA VI TRI O SO 2 "VT GIUA" ( XOAY MAT VAO THANH) VUA LAP VU KHI VU KHI VUA CHAY 
// O: 			 CHAY VI TRI TRAI ( XOAY MAT VAO THANH)         ///
// VUONG: 	 CHAY VI TRI PHAI ( XOAY MAT VAO THANH)					///
//=================

//===KHU_VUC_2======
// CB_GIU_VU_KHI == 0 CO SE THAY DOI NUT TAY GAME
// GIU NUT O CAP THANH TRUOC // CHAY PHAI
// GIU NUT VUONG CAP THANH THANH TRUOC // CHAY TRAI 
// L1 && R1 && TOUCHPAD CO CHE KEO THA KFS

// TAM_GIAC && X NANG_HA_TRU THEO TARGET
// X LEO DOC TU DONG 



void Test_nang()
{		
	if(!L2 && TAM_GIAC && CB_NANG_PHAI == 1 && CB_NANG_TRAI == 1)	  		DONG_CO_NANG_R1(-5000),DC_KHOA_NANG(0); // Tang_Toc_Nang
	else if( L2 && TAM_GIAC && CB_NANG_PHAI == 1 && CB_NANG_TRAI == 1)  DONG_CO_NANG_R1(-1000),DC_KHOA_NANG(0); //Giam_Toc_Nang
	
	else if (!L2 && X && CT_HANH_TRINH_HA !=1 )													DONG_CO_NANG_R1(3000), DC_KHOA_NANG(0); // Tang_toc //3000
	else if( L2 && X && CT_HANH_TRINH_HA !=1 ) 													DONG_CO_NANG_R1(800), DC_KHOA_NANG(0); // Giam_Toc //800
	
	else if(CT_HANH_TRINH_HA == 1) 																			DC_KHOA_NANG(0) ,DONG_CO_NANG_R1(0);
	else 																																DONG_CO_NANG_R1(0) , DC_KHOA_NANG(-100);	
}

void NANG_R2()
{		
	if(TAM_GIAC && CB_NANG_PHAI == 1 && CB_NANG_TRAI == 1)		DONG_CO_NANG_R1(-5000),DC_KHOA_NANG(0);
	else if(X && CT_HANH_TRINH_HA !=1 ) 											DONG_CO_NANG_R1(800), DC_KHOA_NANG(0);
	else if(CT_HANH_TRINH_HA == 1) 														DC_KHOA_NANG(0) ,DONG_CO_NANG_R1(0) ;
	else 																											DONG_CO_NANG_R1(0) , DC_KHOA_NANG(-253);	
}


////DC HUT 

//void Test_DC_Hut(int max_toc)
//{
//    if (L1)
//		{
//				DC_HUT_TRAI(max_toc);
//				XI_LANH_TAY_TRAI_TRUOC_RA;
//				XI_LANH_TAY_TRAI_SAU_RA;
//				Bit_Giu_KFS_Trai = 1;
//				if(L1 && TOUCHPAD) Bit_Giu_KFS_Trai = 0;
//		}		
//    else
//			{
//			DC_HUT_TRAI(0);
//			Cam_KFS_Trai = 1;
//			XI_LANH_TAY_TRAI_TRUOC_VAO;
//			XI_LANH_TAY_TRAI_SAU_VAO;
//			}
//		
//		if (R1) 
//		{
//				DC_HUT_PHAI(max_toc);
//				XI_LANH_TAY_PHAI_TRUOC_RA;
//				//XI_LANH_TAY_PHAI_SAU_RA;
//				Bit_Giu_KFS_Phai = 1;
//				if(L1 && TOUCHPAD) Bit_Giu_KFS_Phai = 0;
//		}
//		else 
//			{
//			DC_HUT_PHAI(0);
//			XI_LANH_TAY_PHAI_TRUOC_VAO;
//			//XI_LANH_TAY_PHAI_SAU_VAO;
//			}
//		
//		if 			(Bit_Giu_KFS_Trai == 1 && Cam_KFS_Trai == 1)	DC_HUT_TRAI	(100);
//		if 			(Bit_Giu_KFS_Phai == 1) DC_HUT_PHAI(100);
//    
//}


//void Test_DC_Hut_Trai(int max_toc)
//{
//    /* ===== K�CH HO?T GI? T? H?P ===== */ //VUONG
//    if (L1 && VUONG)
//    {
//        Dang_Giu_ToHop_Trai = 1;

//        DC_HUT_TRAI(0);
//        XI_LANH_TAY_TRAI_TRUOC_RA;
//        XI_LANH_TAY_TRAI_SAU_RA;
//        XI_LANH_TRAI_NHA_FFS_ON;

//        Da_Kich_Hoat_Trai = 0;
//        L1_truoc = L1;
//        return;
//    }

//    /* ===== �ANG GI? TOUCHPAD (D� �� BU�NG L1) ===== */
//    if (Dang_Giu_ToHop_Trai && VUONG)
//    {
//        DC_HUT_TRAI(0);   // an to�n
//        XI_LANH_TAY_TRAI_TRUOC_RA;
//        XI_LANH_TAY_TRAI_SAU_RA;
//        return;
//    }

//    /* ===== NH? TOUCHPAD ? THU H?T ===== */
//    if (Dang_Giu_ToHop_Trai && !VUONG)
//    {
//        Dang_Giu_ToHop_Trai = 0;

//        DC_HUT_TRAI(0);
//        XI_LANH_TAY_TRAI_TRUOC_VAO;
//        XI_LANH_TAY_TRAI_SAU_VAO;
//        XI_LANH_TRAI_NHA_FFS_OFF;
//        return;
//    }

//    /* ===== �I?U KHI?N B�NH THU?NG ===== */
//    if (L1)
//    {
//        DC_HUT_TRAI(max_toc);
//        XI_LANH_TAY_TRAI_TRUOC_RA;
//        XI_LANH_TAY_TRAI_SAU_RA;
//        Da_Kich_Hoat_Trai = 1;
//    }
//    else
//    {
//        if (Da_Kich_Hoat_Trai)
//            DC_HUT_TRAI(120);
//        else
//            DC_HUT_TRAI(0);

//        XI_LANH_TAY_TRAI_TRUOC_VAO;
//        XI_LANH_TAY_TRAI_SAU_VAO;
//        XI_LANH_TRAI_NHA_FFS_OFF;
//    }

//    L1_truoc = L1;
//}


//void Test_DC_Hut_Phai(int max_toc)
//{
//    if (R1 && VUONG)
//    {
//        Dang_Giu_ToHop_Phai = 1;

//        DC_HUT_PHAI(0);
//        XI_LANH_TAY_PHAI_TRUOC_RA;
//        //XI_LANH_TAY_PHAI_SAU_RA;
//        XI_LANH_PHAI_NHA_FFS_ON;

//        Da_Kich_Hoat_Phai = 0;
//        R1_truoc = R1;
//        return;
//    }

//    if (Dang_Giu_ToHop_Phai && VUONG)
//    {
//        DC_HUT_PHAI(0);
//        XI_LANH_TAY_PHAI_TRUOC_RA;
//        //XI_LANH_TAY_PHAI_SAU_RA;
//        return;
//    }

//    if (Dang_Giu_ToHop_Phai && !VUONG)
//    {
//        Dang_Giu_ToHop_Phai = 0;

//        DC_HUT_PHAI(0);
//        XI_LANH_TAY_PHAI_TRUOC_VAO;
//        //XI_LANH_TAY_PHAI_SAU_VAO;
//        XI_LANH_PHAI_NHA_FFS_OFF;
//        return;
//    }

//    /* ===== �I?U KHI?N B�NH THU?NG ===== */
//    if (R1)
//    {
//        DC_HUT_PHAI(max_toc);
//        XI_LANH_TAY_PHAI_TRUOC_RA;
////        XI_LANH_TAY_PHAI_SAU_RA;
//        Da_Kich_Hoat_Phai = 1;
//    }
//    else
//    {
//        if (Da_Kich_Hoat_Phai)
//            DC_HUT_PHAI(120);
//        else
//            DC_HUT_PHAI(0);

//        XI_LANH_TAY_PHAI_TRUOC_VAO;
//        //XI_LANH_TAY_PHAI_SAU_VAO;
//        XI_LANH_PHAI_NHA_FFS_OFF;
//    }

//    R1_truoc = R1;
//}


void DIEU_KHIEN_TAY_PHAI_R1()
{
    static vs32 target = 0;
    static int giu_tay = 0;   // giữ tay ở ngoài khi dùng SQUARE

    // =========================
    // GIỮ R1 → CHẠY RA
    // =========================
    if(R1)
    {
        target = 1000;

        // nếu đang kẹp và bấm SQUARE → mở kẹp
        if(VUONG)
        {
            XI_LANH_PHAI_KEP_FFS_OFF;
            giu_tay = 1;
        }
    }

    // =========================
    // THẢ R1
    // =========================
    else
    {
        if(giu_tay && VUONG)
        {
            target = 1000;
        }
        else
        {
            target = 0;
            giu_tay = 0;
        }
    }

    // =========================
    // ĐIỀU KHIỂN VỊ TRÍ TAY
    // =========================
    HAM_CHAY_VI_TRI_TAY_PHAI_PID(target);

    // =========================
    // LOGIC KẸP KHI RA NGOÀI
    // =========================
    if(!R1)
    {
        if(CB_KFS_TAY_PHAI == 0)
        {
            XI_LANH_PHAI_KEP_FFS_ON;
        }
        else
        {
            XI_LANH_PHAI_KEP_FFS_OFF;
        }
    }

    // =========================
    // LOGIC KHI THU VỀ
    // =========================
    if(target == 0)
    {
        if(CB_CHECK_KFS_PHAI == 1)
        {
            XI_LANH_PHAI_KEP_FFS_OFF;
        }
        else
        {
            XI_LANH_PHAI_KEP_FFS_ON;
        }
    }
}



void DIEU_KHIEN_TAY_PHAI_R1_Version2()
{
    static vs32 target = 0;
    static int giu_tay = 0;
    static int da_nang_nhe = 0;

    // =========================
    // GIỮ R1 → TAY RA
    // =========================
    if(R1)
    {
        target = 1000;

        // R1 + VUONG → chỉ mở kẹp
        if(VUONG)
        {
            XI_LANH_PHAI_KEP_FFS_OFF;
            giu_tay = 1;
        }
    }

    // =========================
    // THẢ R1
    // =========================
    else
    {
        if(giu_tay && VUONG)
        {
            // vẫn giữ tay ngoài
            target = 1000;
        }
        else
        {
            target = 0;
            giu_tay = 0;
        }
    }

    // =========================
    // CHẠY TAY
    // =========================
    HAM_CHAY_VI_TRI_TAY_PHAI_PID(target);

    // =========================
    // LOGIC KẸP
    // =========================
    if(!R1)
    {
        if(CB_KFS_TAY_PHAI == 0)
				{
            XI_LANH_PHAI_KEP_FFS_ON;
				}
        else
            XI_LANH_PHAI_KEP_FFS_OFF;
    }

    // =========================
    // THAY CB_CHECK_KFS_PHAI
    // bằng encoder tay < 500
    // =========================
    if(target == 0)
    {
        if(ENCODER_TAY_PHAI < 500 && CB_KFS_TAY_PHAI == 1)
        {
            XI_LANH_PHAI_KEP_FFS_OFF;
        }
    }

    // =========================
    // NÂNG NHẸ KHI THU TAY
    // =========================
    if(target == 0 && da_nang_nhe == 0)
    {
        if(CB_KFS_TAY_PHAI == 0)
        {
            SET_TARGET_NANG_HA(ENCODER_NANG_HA + 100);
        }

        da_nang_nhe = 1;
    }

    // reset trạng thái khi tay ra
    if(target == 1000)
    {
        da_nang_nhe = 0;
    }
}





void Test_Den_Pha()
{
	if(TOUCHPAD) {DEN_BAO_ON;}
	else{
		DEN_BAO_OFF;
	}
}

//if(CB_Tay_Kep == 1 && X)
void Gap_Can_Vu_Khi()
{
	int i;
	XI_LANH_KEP_TRUOC_ON;
	target_ra_vao = 990;
	target_len_xuong = 2699; 
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter <=2400 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}	
	vTaskDelay(2000);
	XI_LANH_KEP_TRUOC_OFF;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(2500);
	XI_LANH_KEP_SAU_ON; 
	vTaskDelay(1200);
	XI_LANH_KEP_TRUOC_ON;
//	RESET_ENCODER_CHAY;
//	MAIN_CONTROL(0,1800,100,2,0); //836
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 10000 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
//	CONTROL_TOC_DO(0,3,0);
//	Start_Game = 1;
//	Bit_Be_Cua = 1;
	//Da_Gap_VK = 1;
	//Done_Weapons = 0;
	//=== chua hieu doan nay ===
//	RESET_ENCODER_CHAY;
//	IMU_BE_CUA = IMU+360;
//	MAIN_CONTROL(900+360,1800,100,2,0);
//	IMU_BE_CUA = IMU;
//	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 70000) {if(BreakFunction()) break; vTaskDelay(1);}
//	Bit_Chay_Xoay =1;	
//	CONTROL_TOC_DO(0,4,0);
}

// int Da_Gap_VK = 0;
void Gap_Can_Vu_Khi_Smart()
{	
	if(CB_XI_LANH_KEP_VU_KHI_TRUOC == 0 && CB_XI_LANH_GIU_VU_KHI_SAU == 1 )
	{
		target_ra_vao = 1900;
		target_len_xuong = 2890; 
		XI_LANH_KEP_TRUOC_ON;	
		XI_LANH_KEP_SAU_OFF;
	}
	
	
//	target_ra_vao = 990;
//	target_len_xuong = 2699;
//	if(CB_XI_LANH_KEP_VU_KHI_TRUOC == 0 && CB_XI_LANH_GIU_VU_KHI_SAU == 1 )
//	{
//		target_ra_vao = 990;
//		target_len_xuong = 2699;
//		XI_LANH_KEP_TRUOC_ON;
//		if(Bt_Tay_Nang_Ha_Filter >= 2570 && CB_XI_LANH_KEP_VU_KHI_TRUOC == 0)
//        {
//            Da_Gap_VK = 1; 
//        }
//        else if(Bt_Tay_Nang_Ha_Filter >= 2570 && CB_XI_LANH_KEP_VU_KHI_TRUOC == 1)   // cai nay la nang len 
//        {
//            Da_Gap_VK = 0; 
//        }
//	}
//	else if( CB_XI_LANH_KEP_VU_KHI_TRUOC == 1 && CB_XI_LANH_GIU_VU_KHI_SAU == 1 && Da_Gap_VK == 0 )  //Bt_Tay_Nang_Ha_Filter <= 2670
//	{
//		target_len_xuong = 1440;
//		XI_LANH_KEP_TRUOC_OFF ;				// cai nay la ha xuong 
//     
//	}
}

void Gap_Can_Vu_Khi_V2()
{
	int i;
	RESET_IMU();
	XI_LANH_KEP_TRUOC_ON;
	target_ra_vao = 1900;
  target_len_xuong = 2875; 
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter <=2870 )  {if(BreakFunction()) break; vTaskDelay(1);}
	SET_TARGET_NANG_HA(1184);
	//vTaskDelay(2000);
	XI_LANH_KEP_TRUOC_OFF;
	XI_LANH_KEP_SAU_OFF;
	for(i=0;i<100;i++)	while( CB_KEP_VU_KHI_SAU == 1 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(3200);
	XI_LANH_KEP_SAU_ON; 
//	vTaskDelay(1200);
	XI_LANH_KEP_TRUOC_ON;
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,1800,100,2,0); //836
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 10000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	CONTROL_TOC_DO(0,3,0);
	//RESET_IMU();
	Start_Game = 1;
	Bit_Be_Cua = 1;	
}

void Gap_Can_Vu_Khi_V2_San_Xanh()
{
	int i;
	XI_LANH_KEP_TRUOC_ON;
	target_ra_vao = 1900;
  target_len_xuong = 2875; 
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter <=2870 )  {if(BreakFunction()) break; vTaskDelay(1);}
	SET_TARGET_NANG_HA(1184);
	//vTaskDelay(2000);
	XI_LANH_KEP_TRUOC_OFF;
	XI_LANH_KEP_SAU_OFF;
	for(i=0;i<100;i++)	while( CB_KEP_VU_KHI_SAU == 1 )  {if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(3200);
	XI_LANH_KEP_SAU_ON; 
//	vTaskDelay(1200);
	XI_LANH_KEP_TRUOC_ON;
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,1800,100,2,0); //836
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 10000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	CONTROL_TOC_DO(0,3,0);
	//RESET_IMU();
	Start_Game = 1;
	Bit_Be_Cua_San_Xanh = 1;	
}


void Nang_Ha_Delay (void)
{
	int i;
	DEN_BAO_ON;
	vTaskDelay(10000);
	DEN_BAO_OFF;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_len_xuong = 1530;
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1700 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(700);
	DONG_CO_NANG_R1(-2000) , DC_KHOA_NANG(0);
	vTaskDelay(18000); ///
	DC_KHOA_NANG(-253);
	DONG_CO_NANG_R1(0);
	target_ra_vao = 2826;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2800 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(11000);
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 730;
	target_len_xuong = 2560;
	Bit_Chay_Xoay = 1;
	MAIN_CONTROL(0,0,100,1,1);
	IMU=0;
	RESET_ENCODER_CHAY;
  while(Bit_Chay_Xoay == 1)
		{				
			CONTROL_TOC_DO(80,1.2,2);
			if(BreakFunction()) break;
			vTaskDelay(1);                               
    }
	for(i=0;i<100;i++) while(ENCODER_BANH_CHAY <= 10000) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
		MAIN_CONTROL(0,0,0,0,0);
		CONTROL_TOC_DO(0,3,0);
		Bit_Chay_Xoay = 0;   
		State_Lay_Giu_VK = 0;
		Start_Game = 2;
//	vTaskDelay(5000);
//	XI_LANH_KEP_TRUOC_ON;
	
}

void Can_Nang_Ha()
{
	int i;
//	DEN_BAO_ON;
//	vTaskDelay(10000);
//	DEN_BAO_OFF;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 980;
	target_len_xuong = 1720;
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1870 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(700);
	DONG_CO_NANG_R1(-2000) , DC_KHOA_NANG(0);
	for(i=0;i<100;i++)	while( ENCODER_NANG_HA <= 656 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	//vTaskDelay(18000); ///
	DC_KHOA_NANG(-150);
	DONG_CO_NANG_R1(0);
	target_ra_vao = 3210;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 3140 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(10000);
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 1010;
	target_len_xuong = 2699; 
	Start_Game = 2;
}


void Giu_Vu_Khi_V2()
{
	int i;
	XI_LANH_KEP_SAU_OFF;
	vTaskDelay(800);
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(700);
	target_ra_vao = 1900;
	target_len_xuong = 1930; //target_len_xuong = 2830; 
	SET_TARGET_NANG_HA(Nang_Giu_Vu_Khi); //656
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1980 ) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 4050;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 4000 ) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}	
	for(i=0;i<100;i++)	while( ENCODER_NANG_HA >= 380 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	vTaskDelay(200);
	XI_LANH_GIU_VU_KHI_TRUOC_ON;
	vTaskDelay(10000);
	XI_LANH_KEP_TRUOC_OFF;
	target_len_xuong = 2123;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2760 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
	target_ra_vao = 4020;
	//target_ra_vao = 1010;
	target_len_xuong = 2554; 
	Start_Game = 2;
}


void Auto_Lap_VK()
{
	int adc;
	int cnt = 0;
	int stable_cnt = 0;
	int speed = 20;
	int dao_dong_cnt = 0;

	int Laze_Num = 200;
	int DeadZone = 6;     // vùng chết chống rung

	RESET_ENCODER_CHAY;

	// =============================
	// 1. CHẠY NHANH TÌM LASER
	// =============================

	MAIN_CONTROL(0,900,80,1,0);

	while(cnt < 5)
	{
		if(_ADC1_Value[0] > Laze_Num)
			cnt++;
		else
			cnt = 0;

		if(BreakFunction()) goto EXIT;

		vTaskDelay(1);
	}

	// =============================
	// 2. BẮT ĐẦU CĂN LASER
	// =============================

	while(1)
	{
		adc = _ADC1_Value[0];

		// lệch phải
		if(adc < (Laze_Num - DeadZone))
		{
			MAIN_CONTROL(0,-900,speed,1,0);
			dao_dong_cnt++;
			stable_cnt = 0;
		}

		// lệch trái
		else if(adc > (Laze_Num + DeadZone))
		{
			MAIN_CONTROL(0,900,speed,1,0);
			dao_dong_cnt++;
			stable_cnt++;
		}

		// nằm trong vùng chuẩn
		else
		{
			MAIN_CONTROL(0,0,0,1,0);
			stable_cnt++;
		}

		// =============================
		// GIẢM TỐC KHI DAO ĐỘNG
		// =============================

		if(dao_dong_cnt > 40)
		{
			if(speed > 5)
				speed--;

			dao_dong_cnt = 0;
		}

		// =============================
		// NẾU ỔN ĐỊNH THÌ THOÁT
		// =============================

		if(stable_cnt > 800)   // ~0.8s
			break;

		if(BreakFunction()) break;

		vTaskDelay(1);
	}

EXIT:

	MAIN_CONTROL(0,0,0,2,0);
	CONTROL_TOC_DO(0,4,0);
}

void Auto_Lap_VK_Version_2()
{
    int adc;

    int Laze_Num = 200;
    int DeadZone = 10;

    int speed = 80;
    int stable_time = 0;

    int dir = 900;

    RESET_ENCODER_CHAY;

    //=============================
    // 1. CHẠY TÌM LASER
    //=============================

    MAIN_CONTROL(0,900,speed,1,0);

    while(1)
    {
        adc = _ADC1_Value[0];

        if(adc > Laze_Num)
            break;

        if(BreakFunction()) goto EXIT;

        vTaskDelay(1);
    }

    //=============================
    // 2. GIẢM TỐC DÒ
    //=============================

    speed = 5;

    //=============================
    // 3. DÒ LASER
    //=============================

    while(1)
    {
        adc = _ADC1_Value[0];

        if(adc < (Laze_Num - DeadZone))
            dir = -900;

        else if(adc > (Laze_Num + DeadZone))
            dir = 900;

        MAIN_CONTROL(0,dir,speed,1,0);

        // giảm tốc từ 5 → 3
        if(speed > 3)
            speed--;

        // kiểm tra ổn định
        if(adc > Laze_Num)
            stable_time++;
        else
            stable_time = 0;

        if(speed <= 3 && stable_time > 2000)
            break;

        if(BreakFunction()) goto EXIT;

        vTaskDelay(1);
    }

EXIT:

    MAIN_CONTROL(0,0,0,2,0);
    CONTROL_TOC_DO(0,4,0);
}




void Chot_Vu_Khi()
{
	int i;
	DONG_CO_NANG_R1(-3000);
	for(i=0;i<100;i++)	while( ENCODER_NANG_HA <= 800) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	DONG_CO_NANG_R1(0);
	DC_KHOA_NANG(-150);
	DONG_CO_NANG_R1(0);
	target_ra_vao = 2826;
	target_len_xuong = 1530;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2800 ) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(6000);
	XI_LANH_GIU_VU_KHI_TRUOC_OFF;
	target_ra_vao = 2600;
	for(i=0;i<100;i++)	while( Bt_Tay_Ra_Vao_Filter <= 2704) {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	target_len_xuong = 2551;
	target_ra_vao = 2826;
}






void Chay_Tu_Dong(void)
{
	//void MAIN_CONTROL(vs32 _mat_robot,vs32 _huong_chay,vs32 _toc_do,float _gia_toc,float _chay_va_xoay)
	int i;
	target_ra_vao = 730;
	target_len_xuong = 1314;
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,-1190,100,2,0);	
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=88200) {if(BreakFunction()) break; vTaskDelay(1);}
	MAIN_CONTROL(0,-900,100,2,0);
	RESET_ENCODER_CHAY;
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=78470) {if(BreakFunction()) break; vTaskDelay(1);}
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,0,100,2,0);
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <=1000) {if(BreakFunction()) break; vTaskDelay(1);}
	CONTROL_TOC_DO(0,4,0);
}

void Reset_All()
{
	if(OPTIONS) {State_Mid_Run_Mode_4 = 0;}
	if(OPTIONS && Start_Game == 1)
	{
		Da_Gap_VK = 0; 
		Bit_Chay_Xoay = 0;
		target_ra_vao = 1000;
		target_len_xuong = 1440;
		XI_LANH_KEP_TRUOC_OFF;	
		XI_LANH_KEP_SAU_OFF;
		XI_LANH_KHOA_R2_OFF;
		Bit_Be_Cua = 0;
		Bit_Be_Cua_San_Xanh = 0;
		CONTROL_TOC_DO(0,4,0);
	}
	else if(OPTIONS && Start_Game == 1 && Da_Gap_VK == 1 )
	{
		XI_LANH_KEP_TRUOC_OFF;	
		XI_LANH_KEP_SAU_OFF;
	}
	else if(OPTIONS && Start_Game == 1 && ENCODER_NANG_HA <= 10 )
	{
		target_ra_vao = 1000;
		target_len_xuong = 1440;
		XI_LANH_KEP_TRUOC_OFF;	
		XI_LANH_KEP_SAU_OFF;
		XI_LANH_KHOA_R2_OFF;
		Bit_Be_Cua = 0;
		CONTROL_TOC_DO(0,4,0);
		//chieu_chay = 0;
	}
	
	
	else if(OPTIONS && Start_Game == 2)
	{
		target_ra_vao = 1000;
		target_len_xuong = 2699;  //target_len_xuong = 2699; 
	}
	else if (OPTIONS && State_Lay_Giu_VK == 0)
	{
		Bit_Chay_Xoay = 0;
		target_ra_vao = 1000;
		target_len_xuong = 2699; 
		XI_LANH_KEP_TRUOC_OFF;	
		XI_LANH_KEP_SAU_OFF;
	}
	else if (OPTIONS && Start_Game == 3)
	{
		XI_LANH_KHOA_R2_OFF;
	}
		
}


void Reset_Co_Cau ()
{
	if (Start_Game == 1)
{
    // Trường hợp ĐÃ GIỮ VŨ KHÍ SAU
    if (OPTIONS && CB_XI_LANH_GIU_VU_KHI_SAU == 1 && CB_XI_LANH_KEP_VU_KHI_TRUOC == 1)
    {
        Da_Gap_VK = 0; 
        Bit_Chay_Xoay = 0;
        target_ra_vao = 1900;
				target_len_xuong = 1605;

        XI_LANH_KEP_TRUOC_OFF;	
        XI_LANH_KEP_SAU_OFF;
        XI_LANH_KHOA_R2_OFF;
				Bit_Be_Cua_San_Xanh = 0;
        Bit_Be_Cua = 0;
				State_Mid_Run_Mode_4_Blue = 0;
				State_Left_Run_Mode_4_Blue = 0;
				State_Right_Run_Mode_4_Blue = 0;
        //CONTROL_TOC_DO(0,4,0);
				//return;
    }
    // Trường hợp CHƯA GIỮ VŨ KHÍ SAU → chỉ xử lý HOLD nút
    else if (CB_XI_LANH_KEP_VU_KHI_TRUOC == 0 && Bt_Tay_Nang_Ha_Filter >=2840 )
    {
        if (OPTIONS)   // giữ nút
        {
            XI_LANH_KEP_TRUOC_OFF;	
            XI_LANH_KEP_SAU_OFF;
						Bit_Be_Cua = 0;
					Bit_Chay_Xoay = 0;
					Bit_Be_Cua_San_Xanh = 0;
        }
        else           
        {
            XI_LANH_KEP_TRUOC_ON;	
            XI_LANH_KEP_SAU_ON;
						Bit_Be_Cua_San_Xanh = 0;
        }
    }
}

else if (OPTIONS && (Start_Game == 2 || Start_Game == 3) )
{
		XI_LANH_KEP_TRUOC_OFF;
		target_ra_vao = 1900;
		target_len_xuong = 2830;
		Bit_Be_Cua_San_Xanh = 0;
		Bit_Be_Cua = 0;	
	
}


	
}



void Su_Dung_VK()
{
	int i;
	target_len_xuong = 1500; 
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_ON;
	vTaskDelay(8000);
	XI_LANH_GIU_VU_KHI_TRUOC_OFF;
	target_len_xuong = 2500;
	target_ra_vao = 2534;
	startbitchoc = 1;
}

void Bo_Vu_Khi()
{
	int i;
	target_len_xuong = 713;
	for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	target_ra_vao = 1610;
	//for(i=0;i<100;i++)	while( Bt_Tay_Nang_Ha_Filter >=1700 )  {if(BreakFunction()) break; vTaskDelay(1);}
	XI_LANH_KEP_TRUOC_OFF;
}

void Tu_Dong_Toi_VT_Vu_Khi()
{
	MAIN_CONTROL(0,900,40,2,0);
	while(ENCODER_BANH_CHAY < 1700)
	{
			
	if(BreakFunction())break;
	vTaskDelay(1);
	}
	MAIN_CONTROL(0,350,30,2,0);
	//CONTROL_TOC_DO(0,4,0);
	while(ENCODER_BANH_CHAY < 2700)
	{			
	if(BreakFunction())break;
	vTaskDelay(1);
	}
	
}



void Test_Chay_Xoay()
{
	//nho_IMU=IMU;
	MAIN_CONTROL(0,1800,100,1,1);
  while(Bit_Chay_Xoay == 1)
		{				
			CONTROL_TOC_DO(80,1,2);
			if(BreakFunction()) break;
			vTaskDelay(1);                               
    }
	while(IMU<1500) {if(BreakFunction()) break; vTaskDelay(1);}
		MAIN_CONTROL(0,0,0,0,0);
		CONTROL_TOC_DO(0,3,0);
		Bit_Chay_Xoay = 1;                                   
} 

void Test_Xoay()
{
	int i;
//	//MAIN_CONTROL(900,1800,100,2,0); //836
//	MAIN_CONTROL(nho_IMU+360,1800,100,2,0); //836
//	for(i=0;i<100;i++)	while( IMU <= 836 )  {if(BreakFunction()) break; vTaskDelay(1);}
//	CONTROL_TOC_DO(0,3,0);
	RESET_ENCODER_CHAY;
	MAIN_CONTROL(0,1800,50,2,0); //836
	for(i=0;i<100;i++)	while( ENCODER_BANH_CHAY <= 8000 )  {if(BreakFunction()) break; vTaskDelay(1);}
	CONTROL_TOC_DO(0,3,0);
}


void Chay_Tu_Dong_Cap_Thanh(void)
{
		vs32 fix;
		RESET_ENCODER_CHAY;
    while (ENCODER_BANH_CHAY <= 170000)
    {
			MAIN_CONTROL(0,-900+fix, 80, 2, 0);
			fix = Bam_Thanh_Laser_Trai_Main(1015, 12 , -900);
			Check_fix_laze = fix;
      if (BreakFunction()) break;               
      vTaskDelay(1);
    } 
    CONTROL_TOC_DO(0, 4, 0);
}


///==== Giu Thanh Trai/Phai =======
void Giu_Thanh_Phai()
{						
		static vs32 fix_Cap_Phai;
		static vs32 IMU_Cua_Phai;			
		if (Laze_Phai_Value > Laze_Trai_Value + 1000)
		{
				RESET_ENCODER_CHAY;
				fix_Cap_Phai = 0;
				if(ENCODER_BANH_CHAY <= 10000){IMU_Cua_Phai = 360;}
		}
		else
		{
				IMU_Cua_Phai = 0;
		}
		MAIN_CONTROL(0+IMU_Cua_Phai,-900+fix_Cap_Phai, 80, 2, 0);
		fix_Cap_Phai = Bam_Thanh_Laser_Phai_Main(1015, 12 , -900);
		Check_fix_laze = fix_Cap_Phai;
		Check_IMU_fix = IMU_Cua_Phai;
}

void Giu_Thanh_Trai()
{			static vs32 fix_Cap_Trai = 0;
				
			IMU = 0;
			MAIN_CONTROL(0,900+fix_Cap_Trai, 80, 2, 0);
			fix_Cap_Trai = Bam_Thanh_Laser_Trai_Main(1015, 12 , 900);
			Check_fix_laze = fix_Cap_Trai;
}

//==========================================================

int State_nang_tru = 0;
int last_TAM_GIAC = 0;
int last_X = 0;

void Nang_Ha_Target(void)
{
    if (TAM_GIAC && !last_TAM_GIAC)
    {
        State_nang_tru = 3;

        if (State_nang_tru == 1)
            TARGET_ENCODER_NANG_HA = 2000;
        else if (State_nang_tru >= 2)
            TARGET_ENCODER_NANG_HA = 4000;
    }

    if (X && !last_X)
    {
        State_nang_tru = 0;
        TARGET_ENCODER_NANG_HA = 0;
    }
    last_TAM_GIAC = TAM_GIAC;
    last_X = X;
}

///CAP_THANH_BE CUA

vs32 Bam_Thanh_2Laze_Main(vs32 lazer_trai_stable, vs32 lazer_phai_stable, vs32 num_dead)
{
    vs32 error, fix;

    // error > 0 : l?ch ph?i
    // error < 0 : l?ch tr�i
    error = (Laze_Phai_Value - lazer_phai_stable) - (Laze_Trai_Value - lazer_trai_stable);

    if (abs(error) <= num_dead) return 0;

    fix = abs(error) * 2;
    if (fix > 1850) fix = 1850;

    return (error > 0) ? -fix : +fix;
}


void Be_Cua_IMU(vs32 huong_chay_cua_goc, vs32 cua_goc)
{
    vs32 Save_IMU;

    if (huong_chay_cua_goc == 900)
    {
        Save_IMU = IMU - cua_goc;
    }
    else if (huong_chay_cua_goc == -900)
    {
        Save_IMU = IMU + cua_goc;
    }
    else
    {
        Save_IMU = IMU;
    }

    MAIN_CONTROL(Save_IMU, huong_chay_cua_goc, 40, 2, 0);
}


void Chay_Ngang_Cap_Thanh_2Laze(vs32 huong_chay,
                               vs32 lazer_trai_stable,
                               vs32 lazer_phai_stable)
{
    static u8 dang_be_cua = 0;
    vs32 fix = 0;

    /* ===== �I?U KI?N V�O B? CUA ===== */
    if (!dang_be_cua)
    {
        if (Laze_Phai_Value > Laze_Trai_Value + 1200)
        {
            dang_be_cua = 1;
        }
    }

    /* ===== �ANG B? CUA ===== */
    if (dang_be_cua)
    {
        // B? cua theo IMU
        Be_Cua_IMU(huong_chay, 360);

        // �i?u ki?n THO�T b? cua:
        if (Laze_Phai_Value <= lazer_phai_stable)
        {
            dang_be_cua = 0;
        }

        return;   // dang b? cua th� KH�NG c?p th�nh
    }

    /* ===== C?P TH�NH 2 LAZE ===== */
    fix = Bam_Thanh_2Laze_Main(lazer_trai_stable,
                              lazer_phai_stable,
                              8);
    Check_fix_laze = fix;

    /* ===== CH?Y ===== */
    if (fix != 0)
        MAIN_CONTROL(IMU, huong_chay + fix, 80, 2, 0);
    else
        MAIN_CONTROL(0, huong_chay, 80, 2, 0);
}

void Test_Nang_ha()
{
	if (TAM_GIAC) TARGET_ENCODER_NANG_HA = 800;
	else if (X) 	TARGET_ENCODER_NANG_HA = 0;
}

//void Chon_Mode(void)
//{
//    static vs32 last_HOME = 0;

//    if (HOME && !last_HOME)
//    {
//        Start_Game++;
//        if (Start_Game > 3) Start_Game = 1;
//    }

//    last_HOME = HOME;
//}

void Chon_Mode(void)
{
    static vs32 last_HOME = 0;

    if (X && Start_Game == 1 && !L2)
    {
        Start_Game = 4;
    }

    if (HOME && !last_HOME)
    {
        if (Start_Game == 4)
        {
            Start_Game = 1;
        }
        else
        {
            Start_Game++;
            if (Start_Game > 3)
                Start_Game = 1;
        }
    }

    last_HOME = HOME;
}


//-----------------------------------------------code cua pe tu--------------------------------------
void chuyen_vung() {
    if (Start_Game == 1) {
			  DEN_BAO_SAN_VUNG_2_OFF;
        DEN_BAO_SAN_VUNG_3_OFF;		//Xanh duong
        DEN_BAO_SAN_VUNG_1_ON;
		}
    else if (Start_Game == 2) {
        DEN_BAO_SAN_VUNG_1_OFF;
			  DEN_BAO_SAN_VUNG_3_OFF;   //Do
        DEN_BAO_SAN_VUNG_2_ON;
       
    }
    else if (Start_Game == 3) {
        DEN_BAO_SAN_VUNG_1_OFF;
        DEN_BAO_SAN_VUNG_2_OFF;		//Xanh La
        DEN_BAO_SAN_VUNG_3_ON;
			
    }
		else if (Start_Game == 4) {
        DEN_BAO_SAN_VUNG_1_OFF;
        DEN_BAO_SAN_VUNG_2_ON;		// Vang
        DEN_BAO_SAN_VUNG_3_ON;
			
    }
}


void Nhay_Den()
{
	if(X && (Start_Game == 1 || Start_Game == 4) && !L2 )
	{
		DEN_BAO_ON;
		DEN_BAO_R2_DE_KHOI_ON;
		RESET_IMU();
		SET_TARGET_NANG_HA(1200);
	}
	else DEN_BAO_OFF; DEN_BAO_R2_DE_KHOI_OFF;
}	

void Chay_Vi_Tri_Nang()
{
	DONG_CO_NANG_R1(-5000),DC_KHOA_NANG(0);
	if(ENCODER_NANG_HA  > 800)
	{
		DONG_CO_NANG_R1(0),DC_KHOA_NANG(-100);
	}
}

void Chay_Vi_Tri_Nang_2()
{
	DONG_CO_NANG_R1(-5000),DC_KHOA_NANG(0);
	if(ENCODER_NANG_HA  > 2600)
	{
		DONG_CO_NANG_R1(0),DC_KHOA_NANG(-250);
		Bit_Nang_Tu_Dong = 0;
	}
	
}

   // 0 <-> 1

void Block_Nang(void)
{
    static uint8_t pressed = 0;   // ch?ng d?i n�t

    if (O && !pressed)            // ph�t hi?n c?nh l�n
    {
        pressed = 1;
        Bit_LockNang = !Bit_LockNang;   // d?o tr?ng th�i 0 <-> 1
    }

    if (!O)
    {
        pressed = 0;              // nh? n�t d? l?n sau b?m ti?p
    }
}





void Chon_Mode_Nang(void)
{
    static vs32 last_TAM_GIAC = 0;
    static vs32 last_X = 0;

    // Ch? x? l� khi dang ? mode 3 v� gi? R2
    if (Start_Game == 3 && R2)
    {
        // B?t c?nh l�n c?a n�t TAM_GIAC
        if (TAM_GIAC && !last_TAM_GIAC)
        {
            if (Bit_Nang_Tu_Dong == 0)
                Bit_Nang_Tu_Dong = 1;
            else if (Bit_Nang_Tu_Dong == 1)
                Bit_Nang_Tu_Dong = 2;
            // n?u = 2 th� gi? nguy�n, KH�NG L�M G�
        }
    }

    // B?m X th� reset v? 0
    if (X && !last_X)
    {
        Bit_Nang_Tu_Dong = 0;
    }

    last_TAM_GIAC = TAM_GIAC;
    last_X = X;
}

//////SAN_XANH////////////

void VT_ENCODER(int target)
{
    int sai_so = 20;
    int err = ENCODER_NANG_HA - target;

    if (CT_HANH_TRINH_HA == 1 && err < -sai_so)
    {
        DONG_CO_NANG_R1(0);
        DC_KHOA_NANG(0);
        State_Nang_Tru = 0;
        return;
    }

    if (err > sai_so)
    {
        DC_KHOA_NANG(0);
        DONG_CO_NANG_R1(400);
    }
    else if (err < -sai_so)
    {
        DC_KHOA_NANG(0);
        DONG_CO_NANG_R1(-4000);
    }
    else
    {
        DONG_CO_NANG_R1(0);
        DC_KHOA_NANG(-160);
        State_Nang_Tru = 0;
    }
}

void VT_ENCODER_2(int target)
{
    const int sai_so = 20;

    int err = ENCODER_NANG_HA - target;

    // ===== �ANG CH?Y =====
    if (bit_nang == 1 || bit_ha == 1)
    {
        State_Nang_Tru = 1;
        DC_KHOA_NANG(0);

        // ===== CH?Y N�NG (CHI?U -) =====
        if (bit_nang == 1)
        {
            if (err < -sai_so)
            {
                DONG_CO_NANG_R1(-4000);
            }
            else
            {
                DONG_CO_NANG_R1(0);
                DC_KHOA_NANG(-160);

                bit_nang = 0;
                bit_ha   = 0;
                State_Nang_Tru = 0;
            }
        }

        // ===== CH?Y H? (CHI?U +) =====
        else if (bit_ha == 1)
        {
            if (err > sai_so)
            {
                DONG_CO_NANG_R1(400);
            }
            else
            {
                DONG_CO_NANG_R1(0);
                DC_KHOA_NANG(-160);

                bit_nang = 0;
                bit_ha   = 0;
                State_Nang_Tru = 0;
            }
        }
    }
}

void Encoder_Nang_Tru(int Vi_tri_nang_tru)
{
    TARGET_ENCODER_NANG_HA = Vi_tri_nang_tru;
    State_Nang_Tru = 1;
}



void Encoder_Nang_Tru_2(int Vi_tri_nang_tru)
{
    TARGET_ENCODER_NANG_HA = Vi_tri_nang_tru;

    if (ENCODER_NANG_HA < Vi_tri_nang_tru)
    {
        bit_ha   = 1;   
        bit_nang = 0;
    }
    else if (ENCODER_NANG_HA > Vi_tri_nang_tru)
    {
        bit_nang = 1;   
        bit_ha   = 0;
    }
    else
    {
        bit_nang = 0;
        bit_ha   = 0;
    }

    State_Nang_Tru = 1;
}

static vs32 state_nang_ha = 0;   // 0:0 | 1:400 | 2:600
static vs32 lock_len = 0;
static vs32 lock_xuong = 0;

//================NANG_HA_FROM_CHAT_GPT_WITH_LOVE <3 ==============

void DIEU_KHIEN_NANG_HA_STEP(void)
{
    /* ===== LÊN ===== */
    if (R2 && TAM_GIAC)
    {
        if (!lock_len)
        {
            lock_len = 1;

            if (state_nang_ha < 2)
                state_nang_ha++;

            switch (state_nang_ha)
            {
                case 0: SET_TARGET_NANG_HA(0);   break;
                case 1: SET_TARGET_NANG_HA(400); break;
                case 2: SET_TARGET_NANG_HA(600); break;
            }
        }
    }
    else lock_len = 0;

    /* ===== XUỐNG ===== */
    if (R2 && X)
    {
        if (!lock_xuong)
        {
            lock_xuong = 1;

            if (state_nang_ha > 0)
                state_nang_ha--;

            switch (state_nang_ha)
            {
                case 0: SET_TARGET_NANG_HA(0);   break;
                case 1: SET_TARGET_NANG_HA(400); break;
                case 2: SET_TARGET_NANG_HA(600); break;
            }
        }
    }
    else lock_xuong = 0;
}

///========================================================================


void Ha_Vu_Khi(void)
{
	target_ra_vao = 2150;
	while( Bt_Tay_Ra_Vao_Filter <= 1590 )  {quet_tay_game();if(BreakFunction()) break; vTaskDelay(1);}
	target_len_xuong = 650; 
}





