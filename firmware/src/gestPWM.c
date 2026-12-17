/*--------------------------------------------------------*/
// GestPWM.c
/*--------------------------------------------------------*/
//	Description :	Gestion des PWM pour TP1 MINF
//	Auteur 		: 	C. HUBER
//	Compilateur	:	XC32 V1.42 + Harmony 1.08
//
//  Modification :
//   17.11.2026 SCA : M‡J et test avec MPLAB X 6.15,
//    xc32 2.50 et Harmony 2.06
//
/*--------------------------------------------------------*/

#include "GestPWM.h"
#include "Mc32DriverAdc.h"
#include "app.h"
#include <math.h>
//#include "oc_p32mx795f512l.h"

S_pwmSettings PWMData;      // pour les settings
APP_DATA appData;           // pour lecture adc

void GPWM_Initialize(S_pwmSettings *pData)
{
   // Init les data

   // Init Ètat du pont en H

   // lance les timers et OC

}

// Obtention vitesse et angle (mise a jour des 4 champs de la structure)
void GPWM_GetSettings(S_pwmSettings *pData)
{
    int TabMoy0[10] = {0};
    int TabMoy1[10] = {0};
    static int itab = 0;
    static char sens = 0;
    
    static int MoyenneGlissante0 = 0;
    static int MoyenneGlissante1 = 0;
    static int nbrValTab0 = 0;
    static int nbrValTab1 = 0;
    //vitesse
    static int Val198 = 0;
    
    // Lecture du convertisseur AD et moyennes glissantes
    appData.adcRes = BSP_ReadAllADC();
    
    TabMoy0[itab] = appData.adcRes.Chan0;
    TabMoy1[itab] = appData.adcRes.Chan1;
    
    if(itab == 0)
    {
        sens = 0;  // case 0 ‡ 9
    }
    if(itab == 10)
    {
        sens = 1; // case 9 ‡ 0
    }
    if(sens == 0)
    {
        itab++; //incrementation -> case 0 ‡ 9
    }
    else
    {
        itab--; //dÈincrementation -> case 9 ‡ 0
    }
    
    //formule moyenne glissante = (val1+val2+val3+...val10)/nbrValeur
    
    nbrValTab0 = sizeof(TabMoy0);
    nbrValTab1 = sizeof(TabMoy1);    
    
    //moyennes glissantes ( a mettre en fonction pour mettre au propre et utiliser une boucle for pour les tableaux)
    MoyenneGlissante0 = (TabMoy0[0]+TabMoy0[1]+TabMoy0[2]+TabMoy0[3]+TabMoy0[4]+TabMoy0[5]+TabMoy0[6]+TabMoy0[7]+TabMoy0[8]+TabMoy0[9])/nbrValTab0;
    MoyenneGlissante1 = (TabMoy1[0]+TabMoy1[1]+TabMoy1[2]+TabMoy1[3]+TabMoy1[4]+TabMoy1[5]+TabMoy1[6]+TabMoy1[7]+TabMoy1[8]+TabMoy1[9])/nbrValTab1;
    /*
    uint8_t absSpeed;    // vitesse 0 ‡ 99
    uint8_t absAngle;    // Angle  0 ‡ 180
    int8_t SpeedSetting; // consigne vitesse -99 ‡ +99
    int8_t AngleSetting; // consigne angle  -90 ‡ +90
    */
    
    // Conversions canal 0
    //formule valeur 0 ‡ 198 : x * 198 / valAdcMax
   Val198 = MoyenneGlissante0 * 198 / 1023;
   //pData. = (MoyenneGlissante0 * 198) / 1023;
    //valeur signÈe
   
        pData->SpeedSetting = Val198 - 99;
   
    //valeur non-signÈe
    pData->absSpeed = abs(Val198 - 99);
    
    //conversion canal 1
    pData->absAngle = MoyenneGlissante1 * 180 / 1023;
    
    pData->AngleSetting = pData->absAngle - 90;
    
}


// Affichage des informations en exploitant la structure
void GPWM_DispSettings(S_pwmSettings *pData)
{

    //2eme ligne speedsetting - +
    lcd_gotoxy(2,1);
    if(PWMData.SpeedSetting <1) //+
    {
        printf_lcd("SpeedSetting +%d ", PWMData.SpeedSetting);
    }
    else //-
    {
        printf_lcd("SpeedSetting -%d ", PWMData.SpeedSetting);
    }
    if(PWMData.SpeedSetting == 0) //0
    {
        printf_lcd("SpeedSetting %d ", PWMData.SpeedSetting);
    }
    
    //3eme ligne absSpeed +
    lcd_gotoxy(3,1);
    printf_lcd("SpeedSetting %d ", PWMData.absSpeed);
    
    //4eme ligne Angle - +
    lcd_gotoxy(4,1);
    if(PWMData.SpeedSetting < 1) //+
    {
        printf_lcd("SpeedSetting +%d ", PWMData.AngleSetting);
    }
    else //-
    {
        printf_lcd("SpeedSetting -%d ", PWMData.AngleSetting);
    }
    if(PWMData.SpeedSetting == 0) //0
    {
        printf_lcd("SpeedSetting %d ", PWMData.AngleSetting);
    }
    
}

// Execution PWM et gestion moteur ‡ partir des info. dans structure
void GPWM_ExecPWM(S_pwmSettings *pData)
{

    static int Valoc2 = 0;
    static int Valoc3 = 0;
    //oc2 0 ‡ 1999 -> 999 = 50% -> 0 m/s
    Valoc2 = pData->absSpeed*99/1999;
    //oc3
    Valoc3 = (pData->absAngle-2999)/50;
    
    PLIB_OC_PulseWidth16BitSet(_OCMP2_BASE_ADDRESS,Valoc2);
    PLIB_OC_PulseWidth16BitSet(_OCMP3_BASE_ADDRESS,Valoc3);
}

// Execution PWM software
void GPWM_ExecPWMSoft(S_pwmSettings *pData)
{

}
