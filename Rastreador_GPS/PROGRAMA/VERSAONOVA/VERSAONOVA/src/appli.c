/*********************************************************************************************/
/*  Rastreador AVL - UNICAMP / CEBI                                                          */
/*  Socket.c   -  Envio de Socket requisicao HTTP na porta 8080 MUDEI A PORTA PARA TESTAR    */
/*  envio atravez do GET do protocolo HTTP                                                   */
/*********************************************************************************************/
/* ------------------------------------------------------------------------------------------*/
/*  Data     | Autor  | Revisao        | Descricao                                           */
/* ----------+--------+----------------+-----------------------------------------------------*/
/*  03.11.05 | ROGERIO| 1.0            | Versao Inicial.- envia um socket TCP                */
/*  26.11.05 | ROGERIO| 1.1            | Incluido posicao de GPS a cada 1 minuto             */
/*  26.04.06 | ROGERIO| 1.2            | Envia posicao (parado 30 min.) (em movimento 1 min.)*/
/*  01.05.06 | ROGERIO| 1.2.1          | Envia Posicao quando faz curva                      */
/*  03.06.06 | ROGERIO| 1.2.2          | Envia Usando UDP e nao TCP                          */
/*  23.07.06 | ROGERIO| 1.2.3          | Incrementado recebimento de dados do servidor       */
/*  13.12.06 | ROGERIO| 1.2.4          | Incrementado recebimento de dados do servidor       */
/* ----------+--------+----------------+-----------------------------------------------------*/
/*********************************************************************************************/
#include "adl_global.h"
#include "adl_flash.h"
#include "ed_common.h"
#include "ed_socket.h"
#include "ed_dialup.h"
#include "ed_gprs.h"
#include "ed_udpsocket.h"
#include "ipconnect.h"
#include "math.h"

// Constantes
static double PI = 3.141592653589793238462643;

// Variaveis do Rastreador
static const ascii * VEICULO = "2";
static bool Regra_Atualizacao_Inteligente = TRUE;
//static const ascii * SERVIDOR = "200.207.48.234"; //TOPTEC
//static const ascii * SERVIDOR = "200.245.83.99"; //CEBI
//static const ascii * SERVIDOR = "daeamericana.cebinet.com.br"; //DAEAMERICANA
static const ascii * SERVIDOR = "toptec.com.br"; //DAEAMERICANA
static const Frequecia_Fixa = 60; // (em segundos) envia posicao a cada 1 minuto (quando a regra nao é inteligente) 
static const Frequencia_atualizacao_servidor = 1500; // A cada 2,5 minutos


// GPS
static const ascii * gps_NameBuffer = "Aplicacao GPS";
static const u8 gps_PollingTimer = 2; // Tempo de leitura do GPS
static const ascii * GPS_CMD_START  = "at+GPSSTART";
static const ascii * GPS_CMD_GPSCFG = "at+GPSCFG";
static const ascii * GPS_CMD_GPSGET = "at+GPSGET";

u32 wm_apmCustomStack [ 256 ];
const u16 wm_apmCustomStackSize = sizeof ( wm_apmCustomStack );

// Objetos de aplicacao GPS
enum
{
    GPS_OBJ_GPSAUTOSTART = 1,   // parametro de AutoStart do GPS (GPS handler returned value)
    GPS_OBJ_POLLINGTIMER,       // Tempo de envio do comando de leitura do GPS
    GPS_OBJ_NB
};

// Variaveis GPRS
ed_gprsSetupParams_t ParamsGPRS;
bool AVL_GPRS_OK;
bool CREG_OK;
u16 contador_tentativas_de_envio;
u16 contador_que_zera_apenas_quando_da_certo;

// Variaveis GPS
static s8   gps_GpsHandle;        // GPS service handle
static bool gps_GpsAutoStart;     // GPS autostart parameter (to allow or not hardware reset)
u16 CONTADOR;
bool GPS_INICIADO;
ascii GPS_LAT [12];
ascii GPS_LON [12];
ascii GPS_HDOP [10];
ascii GPS_DATA [8]; 
ascii GPS_HORA [15];
ascii GPS_DIRECAO [8];
ascii GPS_VELOCIDADE [8];
ascii GPS_VELOCIDADE2 [8];
ascii GPS_N_SAT[8];
ascii TRAJETO[1000];
ascii TRAJETO_AUX[1000];
s32 NUM_DIRECAO; // Direcao do GPS
s32 AZ_A;        // Azimute Anterior
s32 AZ_N;        // Azimute Novo
s32 DIF1;        // tres ultimas direcoes
s32 DIF2; 
s32 DIF3;
s32 SOMATORIA_DIF;
u8 NUM_HDOP;
//u8 NUMERO_DO_PACOTE;
u8 NUM_SATELITES;
bool WATCHDOG_ON_OFF;


double NUM_LAST_LAT_DEC;
double NUM_LAST_LON_DEC;
bool ENVIA;
bool Envia_TCP_GPRS (void);
double ExtraiLatLon(ascii string_[12]);
double Distance(double lat1,double lon1,double lat2,double lon2);
void Regra_Inteligente ( u32 NUM_VELOCIDADE, ascii TEXTO[100] );
void limpa_flash( void );
void Inicia_o_Funcionamento_GPRS ( void );

void dialupHandler( s32 responseCode);
//void CFUN1_Response_Handler(adl_atResponse_t *paras);
s16 CGATT_Response_Handler (adl_atResponse_t *paras);
void SimCard(u8 Resposta);
//void testa_conexao_apos_5minutos_ligado(u8 Id);

// *************************************************************************
// *************************************************************************
// *************************************************************************
// ***********************  GPS ********************************************
// *************************************************************************
// *************************************************************************
// *************************************************************************

bool decide_se_envia_posicao()
{
	s32 DERIVADA_DIF;
	double somatoria_dif_absoluta;
	bool envia;
	double distancia;
	double desvio_maximo;

	// apagar declaracoes abaixo
//	ascii LIXO[50];
//  double d;
//	s16 f;

    AZ_N = NUM_DIRECAO;
	
    // Prepara as três ultimas mudanças de direção 
    DIF3=DIF2;
    DIF2=DIF1;
    DIF1= AZ_N - AZ_A;

    if (DIF1 < -180) 
		{ DIF1=DIF1 + 360; }
   		{ if (DIF1 > 180) 	
			{ DIF1=DIF1-360; } }

    //Verifica se a mudança é significativa
    DERIVADA_DIF = DIF1+DIF2+DIF3;
    SOMATORIA_DIF = SOMATORIA_DIF + DIF1;
//	distancia=0;

//    d = (s16)NUM_LAST_LAT_DEC;
//    d = d *100000;
//    f = (distancia*100000)-d;
//    wm_sprintf(LIXO,"\r\nNUM_LAST_LAT_DEC: %d,%05d m",(s16)distancia,f);
//    adl_atSendResponse ( ADL_AT_UNS, LIXO);

//    d = (s16)NUM_LAST_LON_DEC;
//    d = d *100000;
//    f = (distancia*100000)-d;
//    wm_sprintf(LIXO,"\r\nNUM_LAST_LON_DEC: %d,%05d m",(s16)distancia,f);
//    adl_atSendResponse ( ADL_AT_UNS, LIXO);

//    wm_sprintf(LIXO,"\r\nGPS_LAT: %d",GPS_LAT);
//    adl_atSendResponse ( ADL_AT_UNS, LIXO);

//    wm_sprintf(LIXO,"\r\nGPS_LON: %d",GPS_LON);
//    adl_atSendResponse ( ADL_AT_UNS, LIXO);


    distancia = Distance(NUM_LAST_LAT_DEC,NUM_LAST_LON_DEC,ExtraiLatLon(GPS_LAT),ExtraiLatLon(GPS_LON));

    if (((DERIVADA_DIF > 20) || (DERIVADA_DIF < -20)) && (distancia>19) ){
		envia=TRUE;
		NUM_LAST_LAT_DEC = ExtraiLatLon(GPS_LAT);
        NUM_LAST_LON_DEC = ExtraiLatLon(GPS_LON);
		DIF1=0;DIF2=0;DIF3=0;SOMATORIA_DIF=0;}
	else{
        // AQUI COMECA O ALGORITIMO 2 (deteccao de desvio maximo - curvas suaves )

        // 	d = (s16)distancia;
        //  d = d *100000;
        //  f = (distancia*100000)-d;
        //  wm_sprintf(LIXO,"Distancia do ultimo ponto: %d,%05d m\n\r",(s16)distancia,f);
        //  adl_atSendResponse ( ADL_AT_UNS, LIXO);

		if (SOMATORIA_DIF>0) {somatoria_dif_absoluta=(double)SOMATORIA_DIF;}
		else                 {somatoria_dif_absoluta=(double)SOMATORIA_DIF;
						      somatoria_dif_absoluta*=(-1);}
        if (distancia>1) 
			{ desvio_maximo = atan(40/distancia) /PI*180.0;}
		else 
			{ desvio_maximo = 90.0;}

        if (somatoria_dif_absoluta > desvio_maximo ) {
   			envia = TRUE;
  					
 		    NUM_LAST_LAT_DEC = ExtraiLatLon(GPS_LAT);
            NUM_LAST_LON_DEC = ExtraiLatLon(GPS_LON);

            DIF1=0;DIF2=0;DIF3=0;SOMATORIA_DIF=0;}
  		// AQUI TERMINA O ALGORITIMO DE DETECCAO DE DESVIO MAXIMO
		else
		    envia=FALSE;
    }
    AZ_A = AZ_N;
	return envia;
}


double ExtraiLatLon(ascii string_[12])
{
//	ascii TEXTO[100]; // tirar depois NAO SERVER PARA NADA
	ascii grau[5];
	ascii minuto_int[4];
	ascii minuto_dec[7];
	float N_grau,N_minuto,N_minuto_dec;
    double valor;

	if (wm_strlen(string_)>10)	{ 
		///strrchr() usado para procurar uma caracter em uma string
   		if (string_[4]=='.') { //latitude 2244.84402S
		  grau[0] = string_[0]; 
		  grau[1] = string_[1]; 
		  grau[2] = '\0';

		  minuto_int[0] = string_[2]; 
		  minuto_int[1] = string_[3]; 
		  minuto_int[2] = '\0';

		  minuto_dec[0] = string_[5]; 
		  minuto_dec[1] = string_[6]; 
		  minuto_dec[2] = string_[7]; 
		  minuto_dec[3] = string_[8];
		  minuto_dec[4] = string_[9];  
		  minuto_dec[5] = '\0';
		} else { // longitude 04720.14342W
 		  grau[0] = string_[0]; 
		  grau[1] = string_[1]; 
		  grau[2] = string_[2];
		  grau[3] = '\0';

		  minuto_int[0] = string_[3]; 
		  minuto_int[1] = string_[4]; 
		  minuto_int[2] = '\0';

		  minuto_dec[0] = string_[6]; 
		  minuto_dec[1] = string_[7]; 
		  minuto_dec[2] = string_[8]; 
		  minuto_dec[3] = string_[9]; 
		  minuto_dec[4] = string_[10]; 
		  minuto_dec[5] = '\0';
		}

		//valor = wm_atoi(grau) + (wm_atoi(minuto_int) + wm_atoi(minuto_dec)/100000)/60;
		N_grau= (float) wm_atoi(grau);
		N_minuto= (float) wm_atoi(minuto_int);
		N_minuto_dec= (float) wm_atoi(minuto_dec);

		valor = N_grau+(N_minuto+N_minuto_dec/100000)/60;

		return valor;
	} 
	else
	return 0;
}

double Distance(double lat1,double lon1,double lat2,double lon2)
{
	double arc_lat_1,arc_lat_2,arc_lon,dist;

	arc_lat_1 = (90.0 - lat1)     /180*PI;
	arc_lat_2 = (90.0 - lat2)     /180*PI;
	arc_lon = (lon1 - lon2)       /180*PI;

	//if (arc_lat_1<0) {arc_lat_1= arc_lat_1 * (-1);}
	//if (arc_lat_2<0) {arc_lat_2= arc_lat_2 * (-1);}
	//if (arc_lon<0) {arc_lon= arc_lon * (-1);}

	dist = cos(arc_lat_1)*cos(arc_lat_2)+sin(arc_lat_1)*sin(arc_lat_2)*cos(arc_lon);
	dist = acos(dist)/PI*180.0;
	dist = (40030*dist)/360.0*1000.0;
	return dist;
}

void Regra_Inteligente ( u32 NUM_VELOCIDADE, ascii TEXTO[100] )
{
				if (NUM_VELOCIDADE>7 && NUM_HDOP<8 && NUM_SATELITES>2) { 
					// o veiculo esta em movimento
					if ( CONTADOR >= (300/gps_PollingTimer) && NUM_VELOCIDADE>40)  { 
						// envia posicao a cada 5 minutos quando o veiculo esta em movimento (para estradas)
						wm_strcat ( TRAJETO, TEXTO );						
						CONTADOR=0;
					}
					else 
						if (decide_se_envia_posicao()) {
							wm_strcat ( TRAJETO, TEXTO );
							CONTADOR=0; 
						}
					}
  				else { 
					// o veiculo esta parado
					if (CONTADOR >= (900/gps_PollingTimer)) { // envia posicao a cada 15 minutos
						wm_strcat ( TRAJETO, TEXTO );
						CONTADOR=0;
					}
				}
}

bool gps_GpsHandler ( adl_gpsEvent_e Event, adl_gpsData_t * GPSData )
{
	ascii TEXTO[100];
	//ascii LIXO[100];
  	u32 NUM_VELOCIDADE;
    ascii AUX_VELOCIDADE[7];
	u8 NUM_HDOP_ANTERIOR;
	double distancia;
	s8 resp;
	TRACE (( 1, "Manipulacao do evento GPS: %d", Event ));
    switch ( Event )
    {
        case ADL_GPS_EVENT_POLLING_DATA :
        {
            // Dados recebidos do GPS
			NUM_HDOP_ANTERIOR = NUM_HDOP;
			wm_sprintf ( GPS_HDOP, "%s", GPSData->Position.HDOP ); 
			if (wm_strlen(GPS_HDOP)==0)	{ 
				wm_sprintf (GPS_HDOP, "0");
			  	NUM_HDOP=0;}
			else	
				{ GPS_HDOP[wm_strlen(GPS_HDOP)-3] ='\0';
				//wm_strncpy(AUX_GPS_HDOP,GPS_HDOP,wm_strlen(GPS_HDOP)-3);
				//wm_sprintf ( GPS_HDOP, "%s", AUX_GPS_HDOP );
   				NUM_HDOP=wm_atoi(GPS_HDOP);}

            if (NUM_HDOP < 99) {           
				wm_sprintf ( GPS_LAT, "%s%s", GPSData->Position.latitude, GPSData->Position.latitude_Indicator );
				wm_sprintf ( GPS_LON, "%s%s", GPSData->Position.longitude, GPSData->Position.longitude_Indicator );
				wm_sprintf ( GPS_DATA, "%s",  GPSData->Position.date );
				wm_sprintf ( GPS_HORA, "%s\0",  GPSData->Position.UTC_time );
				wm_sprintf ( GPS_DIRECAO, "%s\0", GPSData->Speed.course );
				//wm_sprintf ( GPS_VELOCIDADE, "%s", GPSData->Speed.speed_km_p_hour ); NAO FUNCIONA
				wm_sprintf ( GPS_VELOCIDADE2, "%s", GPSData->Speed.speed_knots );
				wm_sprintf ( GPS_N_SAT, "%s", GPSData->Position.sat_used );

				//  ******** TRATA RESULTADOS *********************************************************
				if (wm_strlen(GPS_VELOCIDADE2)==0)	{ 
					wm_sprintf ( GPS_VELOCIDADE2, "0");
					wm_sprintf ( AUX_VELOCIDADE, "0");
					wm_sprintf ( GPS_VELOCIDADE, "0");
					NUM_VELOCIDADE=0;}
				else {
					//GPS_VELOCIDADE2[wm_strlen(GPS_VELOCIDADE)-4] ='\0';
					wm_strncpy(AUX_VELOCIDADE,GPS_VELOCIDADE2,wm_strlen(GPS_VELOCIDADE2)-4);
					NUM_VELOCIDADE=wm_atoi(AUX_VELOCIDADE);
					// 1 Knot = 1.85 Km/hora
					NUM_VELOCIDADE=NUM_VELOCIDADE+(NUM_VELOCIDADE*85/100);
					wm_itoa(NUM_VELOCIDADE,GPS_VELOCIDADE);}
				if (wm_strlen(GPS_DIRECAO)==0)	{ 
					wm_sprintf (GPS_DIRECAO, "0");
					NUM_DIRECAO=0;}
				else { 
                    GPS_DIRECAO[wm_strlen(GPS_DIRECAO)-3] ='\0';
					NUM_DIRECAO=wm_atoi(GPS_DIRECAO);
					}
				if (wm_strlen(GPS_DATA)==0) { wm_sprintf (GPS_DATA, "000000");}
				if (wm_strlen(GPS_HORA)==0) { wm_sprintf (GPS_HORA, "000000");}
				else { GPS_HORA[wm_strlen(GPS_HORA)-3]='\0';}

				if (wm_strlen(GPS_N_SAT)==0)	{ 
					wm_sprintf (GPS_N_SAT, "0");
					NUM_SATELITES=0;}
				else { 
                    GPS_N_SAT[wm_strlen(GPS_N_SAT)-3] ='\0';
					NUM_SATELITES=wm_atoi(GPS_N_SAT);
					}

            }
			else {
				NUM_VELOCIDADE=0;}

			wm_sprintf (  TEXTO , "%s;%s;%s;%s;%s;%s;%s|", GPS_DATA,GPS_HORA,GPS_LAT,GPS_LON,GPS_DIRECAO,GPS_VELOCIDADE,GPS_HDOP);

            // ARMAZENA TRAJETOS NA MEMORIA FLASH
            if (wm_strlen(TRAJETO)>900) { // mudar para 40 quando testar
//				if (contador_flash<60) {
//					contador_flash++;
//                  resp=adl_flhWrite ("VAR_TRAJETO", contador_flash , 500, TRAJETO);
//                  adl_atSendResponse ( ADL_AT_UNS, "Gravado no flash\r\n" );
//				}
				wm_sprintf ( TRAJETO, "GET /g.php?str=%s|", VEICULO ); // Limpa o buffer TRAJETO 
			}
    
	        CONTADOR++;
            if (Regra_Atualizacao_Inteligente) {  
				Regra_Inteligente ( NUM_VELOCIDADE,TEXTO );
			} else {
				if (CONTADOR >= (Frequecia_Fixa/gps_PollingTimer)) { // envia posicao frequencia fixa
					if ((NUM_HDOP<8 && NUM_SATELITES>2) || (wm_strlen(TRAJETO)<50) ) {
						// verifica se gps ta ok e se mandou pelo menos uma atualizacao mesmo incompleta por pacote
						wm_strcat ( TRAJETO, TEXTO );
                    } 
					CONTADOR=0;
				}
            }

        }
        break;
    }
    return gps_GpsAutoStart;
}


void gps_CmdGPSCFGHandler ( adl_atCmdPreParser_t * Command )
{
    TRACE (( 1, "+GPSCFG command" ));
    
    // Switch on command type
    switch ( Command->Type )
    {
        case ADL_CMD_TYPE_TEST :
        {
            ascii StrRsp [ 30 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-1),(0-255)\r\n", GPS_CMD_GPSCFG + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), StrRsp );
        }
        break;
        
        case ADL_CMD_TYPE_READ :
        {
            ascii StrRsp [ 30 ];
            wm_sprintf ( StrRsp, "\r\n%s: %d,%d,%d\r\n", GPS_CMD_GPSCFG + 2, gps_GpsAutoStart, gps_PollingTimer, adl_gpsGetState() );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), StrRsp );
        }
        break;
        
        case ADL_CMD_TYPE_PARA :
        {
            ascii * P0 = ADL_GET_PARAM ( Command, 0 ),
                  * P1 = ADL_GET_PARAM ( Command, 1 );
            u8 iP0 = ( P0 && P0[0] ) ? ( wm_atoi ( P0 ) ? 1 : 0 ) : gps_GpsAutoStart,
               iP1 = ( P1 && P1[0] ) ? wm_atoi ( P1 ) : gps_PollingTimer;
            
            // Update Autostart
            if ( iP0 != gps_GpsAutoStart )
            {
                // Update in RAM
                gps_GpsAutoStart = iP0;
                
                // Update in flash
                adl_flhWrite ( gps_NameBuffer, GPS_OBJ_GPSAUTOSTART, 1, &gps_GpsAutoStart );
            }
            
            // Update PollingTimer
            if ( iP1 != gps_PollingTimer )
            {
                // Update in RAM
//              gps_PollingTimer = iP1;
                
                // Update in flash
                adl_flhWrite ( gps_NameBuffer, GPS_OBJ_POLLINGTIMER, 1, &gps_PollingTimer );
                
                // Unsubscribe and re-subscribe with new polling time
                adl_gpsUnsubscribe ( gps_GpsHandle );
                gps_GpsHandle = adl_gpsSubscribe ( gps_GpsHandler, gps_PollingTimer );
            }
        }
        break;
    }
    
    adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_OK );
}


void gps_CmdGPSGETHandler ( adl_atCmdPreParser_t * Command )
{
    TRACE (( 1, "+GPSGET command" ));
    
    // Switch on command type
    switch ( Command->Type )
    {
        case ADL_CMD_TYPE_TEST :
        {
            ascii StrRsp [ 30 ];
            wm_sprintf ( StrRsp, "\r\n%s: (0-2)\r\n", GPS_CMD_GPSGET + 2 );
            adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), StrRsp );
            adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_OK );
        }
        break;
        
        case ADL_CMD_TYPE_ACT :
            // Behave as "=0"
        case ADL_CMD_TYPE_PARA :
        {
            ascii * P0 = Command->ParaList ? ADL_GET_PARAM ( Command, 0 ) : NULL;
            u8 iP0 = ( P0 && P0[0] ) ? wm_atoi ( P0 ) : 0;
            
            // Check parameter
            if ( iP0 > 2 )
            {
                // Out of range
                adl_atSendStdResponseExt ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_CME_ERROR, 3 );
            }
            else
            {
                ascii RspStr [ 80 ];
                adl_gpsPosition_t Position;
                adl_gpsSpeed_t    Speed;
                adl_gpsSatView_t  SatView;
                
                // Build response string
                wm_sprintf ( RspStr, "\r\n%s: ", GPS_CMD_GPSGET + 2 );
                
                // Switch on mode
                switch ( iP0 )
                {
                    case 0 :
                        // Get position
                        adl_gpsGetPosition ( gps_GpsHandle, &Position );
                        wm_sprintf ( RspStr + wm_strlen ( RspStr ), "%s,%s,%s,%s\r\n",
                                     Position.latitude,
                                     Position.latitude_Indicator,
                                     Position.longitude,
                                     Position.longitude_Indicator );
                    break;
                    
                    case 1 :
                        // Get speed
                        adl_gpsGetSpeed ( gps_GpsHandle, &Speed );
                        wm_sprintf ( RspStr + wm_strlen ( RspStr ), "%s,%s\r\n",
                                     Speed.course,
                                     Speed.speed_km_p_hour );
                    break;
                    
                    case 2 :
                        // Get satellite view
                        adl_gpsGetSatView ( gps_GpsHandle, &SatView );
                        wm_sprintf ( RspStr + wm_strlen ( RspStr ), "%d\r\n",
                                     SatView.Sat_view );
                    break;
                }
                
                adl_atSendResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), RspStr );
                adl_atSendStdResponse ( ADL_AT_PORT_TYPE ( Command->Port, ADL_AT_RSP ), ADL_STR_OK );
            }
        }
        break;
    }
}

void gps_run ( void )
{
    bool bReturn = TRUE;
    // Inicializa as variaveis para GPS
	CONTADOR=1;
	wm_sprintf ( GPS_HDOP, "" ); 
	wm_sprintf ( GPS_LAT, "");
	wm_sprintf ( GPS_LON, "");
	wm_sprintf ( GPS_DATA, "");
	wm_sprintf ( GPS_HORA, "");
	wm_sprintf ( GPS_DIRECAO, "");
    wm_sprintf ( GPS_VELOCIDADE, ""); 
	wm_sprintf ( GPS_VELOCIDADE2, "" );
    DIF3=0;
    DIF2=0;
    DIF1=0;
	SOMATORIA_DIF=0;
    NUM_DIRECAO=0;
    AZ_N=0;
	AZ_A=0;
	NUM_HDOP=99;
	NUM_LAST_LAT_DEC = 0.0;
    NUM_LAST_LON_DEC = 0.0;
    // *********************************************************************************
    
	adl_atSendResponse(ADL_AT_UNS,"\n\rIniciando o GPS");
    // GPS Auto Start
    if ( adl_flhExist ( gps_NameBuffer, GPS_OBJ_GPSAUTOSTART ) > 0 )
    {
        // Read from flash
        adl_flhRead ( gps_NameBuffer, GPS_OBJ_GPSAUTOSTART, 1, &gps_GpsAutoStart );
    }
    else
    {
        // Default value
        gps_GpsAutoStart = FALSE;
    }
    TRACE (( 1, "GpsAutoStart : %d", gps_GpsAutoStart ));
    
//    // Polling Time
//    if ( adl_flhExist ( gps_NameBuffer, GPS_OBJ_POLLINGTIMER ) > 0 )
//    {
//        // Read from flash
//        adl_flhRead ( gps_NameBuffer, GPS_OBJ_POLLINGTIMER, 1, &gps_PollingTimer );
//    }
//    else
//    {
//        // Default value  /// ********* mudei aqui DE 3 PARA 60 (1 MINUTO) (valor em segundos)
//		//**************************************************************************************
//        gps_PollingTimer = 2;
//    }
//    TRACE (( 1, "PollingTimer : %d", gps_PollingTimer ));
    
    // Subscribe to GPS service
    gps_GpsHandle = adl_gpsSubscribe ( gps_GpsHandler, gps_PollingTimer );
    
    // Verifica se o GPS esta disponivel nesta versao
//    if ( gps_GpsHandle == ADL_GPS_RET_ERR_NO_Q25_PRODUCT )
//    {
//        adl_atSendResponse ( ADL_AT_UNS, "\r\nA placa nao é um produto Q25. Nao tem GPS!!!\r\n" );
//        bReturn = FALSE;
//    }
//    else
//    {
        // Subscribe to AT commands
        adl_atCmdSubscribe ( GPS_CMD_GPSCFG, gps_CmdGPSCFGHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_READ | ADL_CMD_TYPE_PARA | 0x21 );
        adl_atCmdSubscribe ( GPS_CMD_GPSGET, gps_CmdGPSGETHandler, ADL_CMD_TYPE_TEST | ADL_CMD_TYPE_ACT  | ADL_CMD_TYPE_PARA | 0x11 );
//    }
    
//    return bReturn;
}

void gps_stop ( void )
{
    TRACE (( 1, "Stop GPS application" ));
    
    // Unsubscribe from GPS service
    adl_gpsUnsubscribe ( gps_GpsHandle );
    
    // Unsubscribe from AT commands
    adl_atCmdUnSubscribe ( GPS_CMD_GPSCFG, gps_CmdGPSCFGHandler );
    adl_atCmdUnSubscribe ( GPS_CMD_GPSGET, gps_CmdGPSGETHandler );
}

// *************************************************************************
// *************************************************************************
// *************************************************************************
// ***********************  GPRS *******************************************
// *************************************************************************
// *************************************************************************
// *************************************************************************

s16 CGATT_0_Response_Handler (adl_atResponse_t *paras)
{
	adl_tmr_t *tt;
	u16 timeout_period=20;
	adl_atSendResponse(ADL_AT_RSP,"\r\nCGATT=0 Handler");

	return FALSE;
}

void Timer_Inicia_nova_tentativa_de_conexao (u8 Id)
{
	adl_atSendResponse(ADL_AT_UNS, "\r\nInicia nova tentativa de conexao (sem reiniciar) !");

    adl_atSendResponse ( ADL_AT_UNS, "\r\nSera iniciado a tentativa de conexao em 5 segundos");
	(adl_tmr_t *)adl_tmrSubscribe(FALSE, 50, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Inicia_o_Funcionamento_GPRS);

	return TRUE;
}

// Reinicia a conexao GPRS
void termina_a_conexao(void)
{
	adl_atSendResponse(ADL_AT_UNS, "\r\nDesabilitando o GPRS at+cgatt=0 !");
    //Ativa a conexao GPRS
    adl_atCmdCreate("at+cgatt=0",TRUE, (adl_atRspHandler_t) CGATT_0_Response_Handler,"OK",NULL );
   
	(adl_tmr_t *)adl_tmrSubscribe(FALSE, 60, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_Inicia_nova_tentativa_de_conexao);
   return;
}


void CFUN0_Response_Handler(adl_atResponse_t *paras)
{
  adl_atSendResponse( ADL_AT_UNS, "\r\nEfetuado o CFUN=0" );   
}

void CFUN1_Response_Handler(adl_atResponse_t *paras)
{
  adl_atSendResponse( ADL_AT_UNS, "\r\nEfetuado o CFUN=1" );   
}

void reinicia_MESMO_passo2(void)
{
  adl_atSendResponse( ADL_AT_UNS, "\r\nExecutando CFUN=1" );   
  adl_atCmdCreate("AT+CFUN=1",TRUE, (adl_atRspHandler_t)CFUN1_Response_Handler,"OK",NULL );
}

void reinicia_MESMO_passo1(void)
{
	adl_atSendResponse( ADL_AT_UNS, "\r\nExecutando CFUN=0" );   
	adl_atCmdCreate("AT+CFUN=0",TRUE, (adl_atRspHandler_t)CFUN0_Response_Handler,"OK",NULL );

	(adl_tmr_t *)adl_tmrSubscribe(FALSE, 50, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) reinicia_MESMO_passo2);


}


// Converte um endereco de IP de u32 para ascii * */
ascii * ConvertIP_itoa ( u32 iIP, ascii * aIP )
{
	TRACE (( 1, "socket.c: ConvertIP_itoa" ));
    wm_sprintf ( aIP, "%d.%d.%d.%d",
                      ( iIP >> 24 ) & 0xFF,
                      ( iIP >> 16 ) & 0xFF,
                      ( iIP >> 8  ) & 0xFF,
                        iIP         & 0xFF );
    return aIP;
}

// Converte o ip recebido no forma unsigned log para a notacao padrao do IP xxx.xxx....
void dotted_notation(unsigned long int hex_ip)
{
	ascii array[30];
	if (hex_ip==0x00000000)
			return;
	else
	{
		dotted_notation(hex_ip>>8 );
		sprintf(array,"%d.",hex_ip & 0xFF);
		adl_atSendResponse(ADL_AT_RSP,array);
	}
}

void tcp_Stop_pfResponseCbk ( s32 Event, TeDHandle id )
{	
	switch ( Event )
    {
		case ED_OK_TCP_CLOSED:
			adl_atSendResponse(ADL_AT_UNS, "\r\ntcp_Stop_pfResponseCbk: Socket close");
		break;
	}
}


// Esta funcao é chamada quando existe quando a conexao TCP e aberta ou tem algum erro no TCP
void tcp_pfResponseCbk ( s32 ResponseCode, TeDHandle id )
{
//	s8  sReturn = ERROR;
//	u8 Listen=1;
//	ascii Buff[50];
//
//	wm_sprintf ( Buff, "tcp_pfResponseCbk: %d (id : %d)", Event, id );
//  TRACE (( 1, Buff )); 
    switch ( ResponseCode )
    {
		case ED_INFO_LISTEN_SET:
			adl_atSendResponse(ADL_AT_UNS, "\r\nSocket Created\r\n");
			break;
	    case ED_OK_TCP_CLOSED:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_OK_TCP_CLOSED\r\n");
			// SE TIVER ALGO NA MEMORIA JA ENVIA NA SEQUENCIA
//			if (contador_flash>contador_flash_enviado) Envia_TCP_GPRS();
			break;
		case ED_INFO_WAITING_FOR_DATA:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_INFO_WAITING_FOR_DATA\r\n");
            ENVIA=TRUE; 
			break;
		case ED_ERR_DISTANT_DNS:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_DISTANT_DNS\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_DISTANT_OPEN:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_DISTANT_OPEN\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_STACK_INTERNAL:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_STACK_INTERNAL\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_LISTEN_STOP:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_LISTEN_STOP\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_DISTANT_NO_RESP:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_DISTANT_NO_RESP\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_DISTANT_SEND:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_DISTANT_SEND\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_DISTANT_CLOSE:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_DISTANT_CLOSE\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_DISTANT_TCP_CLOSED:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_DISTANT_TCP_CLOSED\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_DISTANT_TCP_CLOSED_BY_PEER:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_DISTANT_TCP_CLOSED_BY_PEER\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_NETWORK_KO:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_NETWORK_KO\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
		case ED_ERR_GPRS_SESSION_LOST:
			adl_atSendResponse(ADL_AT_UNS, "\r\nED_ERR_GPRS_SESSION_LOST\r\n");
			AVL_GPRS_OK=FALSE;
//			termina_a_conexao();
			break;
	} 
}


void tcp_pfDataRequest (u16 MaxLen, TeDHandle id )
{
	s8 resp;
    bool bEnd = TRUE; // True para fechar o socket False para deixar o servidor fechar o socket
    s8 resultado;
 	
    TRACE (( 1, "Executando: tcp_pfDataRequest" ));
	adl_atSendResponse(ADL_AT_UNS, "\n\rExecutando: tcp_pfDataRequest");

	if (ENVIA) {
		adl_atSendResponse(ADL_AT_UNS, "\n\rEnviando posicoes");
		ENVIA=FALSE;
		wm_strcat(TRAJETO_AUX," HTTP/1.0\n\r\n\r");
		resultado = ed_SendDataExt ( TRAJETO_AUX ,wm_strlen(TRAJETO_AUX) , bEnd, id );
		switch ( resultado )
			{
				case 0 :
					adl_atSendResponse(ADL_AT_UNS,"DEU CERTO");
					wm_sprintf ( TRAJETO, "GET /g.php?str=%s|", VEICULO ); // Limpa o buffer TRAJETO 
					contador_que_zera_apenas_quando_da_certo=0;
					break;
				case ED_ERR_NOT_INIT :
					adl_atSendResponse(ADL_AT_UNS,"ED_ERR_NOT_INIT");
					break;
				case ED_ERR_INVALID_ARG :
					adl_atSendResponse(ADL_AT_UNS,"ED_ERR_INVALID_ARG");
					break;
				case ED_ERR_INVALID_CALL :
					adl_atSendResponse(ADL_AT_UNS,"ED_ERR_INVALID_CALL");
					break;
				case ED_ERR_INVALID_SIZE :
					adl_atSendResponse(ADL_AT_UNS,"ED_ERR_INVALID_SIZE");
					break;
				case ED_ERR_INVALID_ID :
					adl_atSendResponse(ADL_AT_UNS,"ED_ERR_INVALID_ID");

					//neste caso realmente precisa ser reiniciado, pois a resposta vem depois de enviado
					termina_a_conexao();
					break;
				case ED_ERR_ID_INACTIVE :
					adl_atSendResponse(ADL_AT_UNS,"ED_ID_INACTIVE");
					break;
			}
	}
}

//Called to send data received from the remote to the application
u16 tcp_pfDataHnd ( u16 DataLen, u8 * Data, TeDHandle id )
{
	ascii Buff[50];
//	ascii * TheBuffer;
	ascii texto[500];
	s32 sreturn=ERROR;
	u32 cont;
	u32 cont2;

    cont2=0;
	wm_sprintf ( Buff, "\r\nFuncao de recebimento de dados: %d bytes", DataLen);
	adl_atSendResponse(ADL_AT_UNS, Buff);
    wm_sprintf ( texto,"");
	if ( DataLen && Data )
	{
		adl_atSendResponse(ADL_AT_UNS, "\n\r****DADOS RECEBIDOS DO SERVIDOR*******************\n\r");
		for (cont=0;cont<DataLen;cont++) 
			{
			   if ((*(Data+cont)>31&&*(Data+cont)<127)||*(Data+cont)==10||*(Data+cont)==13)
			   {
					texto[cont2++]=*(Data+cont);
			   }
			}
		texto[cont2++]='\0';
		adl_atSendResponse(ADL_AT_UNS, texto);
		adl_atSendResponse(ADL_AT_UNS, "\n\r**************************************************");
	}
	else if ( DataLen==0 && Data==NULL)
	{
		TRACE (( 1,"tcp_pfDataHnd: Socket close" ));  
	} 
	return DataLen;
}


bool Envia_TCP_GPRS (void)
{
	s8 resposta;
	bool resp;
//	bool PROBLEMA;
	s8  sReturn = ERROR;
	ascii LIXO[50];
	
    /////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Escolha do Flash ou Variavel /////////////////////////////////////////////////////////////////////////
	/////////////////////////////////////////////////////////////////////////////////////////////////////////
//	if (contador_flash>contador_flash_enviado) {
//		PROBLEMA=TRUE;
//		while (PROBLEMA){
//			Envia_FLASH=TRUE;
//			resp=adl_flhRead ("VAR_TRAJETO", contador_flash_enviado+1 , 500, TRAJETO_AUX);
//			//wm_sprintf (  LIXO , "contador_flash %d - contador_flash_enviado %d\r\n", contador_flash,contador_flash_enviado );
//			adl_atSendResponse ( ADL_AT_UNS, LIXO );
//			switch ( resp )
//				{
//					case OK:
//						adl_atSendResponse(ADL_AT_UNS, "\r\nOK Dados lidos do Flash\r\n");
//						PROBLEMA=FALSE;
//						//wm_sprintf ( LIXO, "Tamanho=%d - %s\n\r", len, TRAJETO_AUX );
//						//adl_atSendResponse ( ADL_AT_UNS, LIXO );
//						break;
//					default:
//						PROBLEMA=TRUE;
//						adl_atSendResponse ( ADL_AT_UNS, "\r\nProblema com a leitura do flash" );
//						adl_flhErase ("VAR_TRAJETO", contador_flash_enviado+1);
//						if (contador_flash_enviado==contador_flash) {
//							contador_flash_enviado=-1;
//							contador_flash=-1;
//						} else contador_flash_enviado++;
//						if (contador_flash_enviado>=59) {
//							limpa_flash();
//							// Nao sera enviado oque esta no flash
//							PROBLEMA=FALSE;
//							Envia_FLASH=FALSE;
//							wm_sprintf (  TRAJETO_AUX , TRAJETO );
//						}
//				}
//		}
//	} else {
		wm_sprintf (  TRAJETO_AUX , TRAJETO );
//		Envia_FLASH=FALSE;
//	}

    
	resposta = ed_SocketTCPStart ( ED_ID_TCPSOCKET_1, 0 ,tcp_pfResponseCbk, tcp_pfDataHnd, tcp_pfDataRequest);
    switch ( resposta )
		{
			case 0 :
				adl_atSendResponse ( ADL_AT_UNS, "\r\nEnvio de Pacote Iniciado!!!" );
				resp=TRUE;
				break;
			case ED_ERR_INVALID_ID:
				adl_atSendResponse ( ADL_AT_UNS, "\r\nPacote NAO Enviado!!!: ED_ERR_INVALID_ID" );
				AVL_GPRS_OK=FALSE;
				// precisa ser reniciado, pois a resposta vem depois
				termina_a_conexao();
				resp=FALSE;
				break;
			case ED_ERR_NOT_INIT :
				adl_atSendResponse ( ADL_AT_UNS, "\r\nPacote NAO Enviado!!!: ED_ERR_NOT_INIT" );
				AVL_GPRS_OK=FALSE;
				//termina_a_conexao();
				resp=FALSE;
				break;
			case ED_ERR_INVALID_ARG :
				adl_atSendResponse ( ADL_AT_UNS, "\r\nPacote NAO Enviado!!!: ED_ERR_INVALID_ARG" );
				//AVL_GPRS_OK=FALSE;
				//termina_a_conexao();
				resp=FALSE;
				break;
			case ED_ERR_STACK_BAD_CONFIG :
				adl_atSendResponse ( ADL_AT_UNS, "\r\nPacote NAO Enviado!!!: ED_ERR_STACK_BAD_CONFIG" );
				AVL_GPRS_OK=FALSE;
				//termina_a_conexao();
				resp=FALSE;
				break;
			case ED_ERR_PHY_NOT_ACTIVATED :
				adl_atSendResponse ( ADL_AT_UNS, "\r\nPacote NAO Enviado!!!: ED_ERR_PHY_NOT_ACTIVATED" );
				AVL_GPRS_OK=FALSE;
                //termina_a_conexao();
				resp=FALSE;
				break;
			case ED_ERR_STACK_BUSY :
				adl_atSendResponse ( ADL_AT_UNS, "\r\nPacote NAO Enviado!!!: ED_ERR_STACK_BUSY" );
				AVL_GPRS_OK=FALSE;
				resp=FALSE;
				break;
			default:
				adl_atSendResponse ( ADL_AT_UNS, "\r\nProblema desconhecido" );
				AVL_GPRS_OK=FALSE;
				resp=FALSE;
				break;
		}
	return(resp);
}

//s16 CGATT_verifica(adl_atResponse_t *paras)
//{
//	adl_tmr_t *tt;
//	adl_atSendResponse(ADL_AT_RSP,"\r\nverifica CGATT antes de enviar");
//    contador_tentativas_de_envio=0;
//	Envia_TCP_GPRS();
//	return FALSE;
//}

void envia()
{
	//1
	ascii TEXTOLIXO[50];
    adl_atSendResponse(ADL_AT_RSP,"\r\nExecutando o timer que envia posicao");
    if (AVL_GPRS_OK) { //2
		if (wm_strlen(TRAJETO)>27)	{ //3
            //adl_atCmdCreate("at+cgatt?",TRUE, (adl_atRspHandler_t) CGATT_verifica,"+CGATT: 1","","OK",NULL );	
			Envia_TCP_GPRS();
		} //3
		else { adl_atSendResponse(ADL_AT_RSP,"\r\nNADA SERA ENVIADO, O BUFFER DE COORDENADAS ESTA VAZIO"); }
	} //2
	else 	{ //2
				adl_atSendResponse(ADL_AT_RSP,"\r\n NADA SERA ENVIADO, O SISTEMA GPRS NAO ESTA OK no momento");
				wm_sprintf ( TEXTOLIXO, "\r\n TENTATIVA NUMERO: %d DE NO MAXIMO 2",++contador_tentativas_de_envio);
				adl_atSendResponse(ADL_AT_RSP,TEXTOLIXO);

				wm_sprintf ( TEXTOLIXO, "\r\n Contador que zera apenas quando da certo: %d (>5 reinicia tudo)",++contador_que_zera_apenas_quando_da_certo);
				adl_atSendResponse(ADL_AT_RSP,TEXTOLIXO);

				if (contador_tentativas_de_envio>1) { //3	
					                                    contador_tentativas_de_envio=0;
				                                        if  (contador_que_zera_apenas_quando_da_certo<5) 
															{termina_a_conexao();} 
														else
															{reinicia_MESMO_passo1();}

													} //3
			} //2
}

void Timer_Envia_Buffer(u8 Id)
{ 
    
  adl_atCmdCreate("AT+CGATT?",TRUE, (adl_atRspHandler_t) envia,"+CGATT: 1",NULL );
	
}


//Funcao de callback ed_DialupConnectionStart
void dialupHandler( s32 responseCode)
{
	ed_dialupIPInfos_t ip_info;
	ascii Buff[50];
	ascii trajeto_temp[100];
	s8  sReturn = ERROR;
	u8 Listen=1;
	ed_SocketSetupParams_t Params;
	ed_dialupIPInfos_t Infos;
	ascii locIP[ 20 ];
//	ascii distIP[ 20 ];
//	ascii gway[ 20 ];

	switch ( responseCode )
    {
		case ED_OK_GPRS_SESSION_SET:
			// Ja conectou (testa o envio de um socket
			adl_atSendResponse( ADL_AT_UNS,"\r\nA CONEXAO DEU CERTO\r\n" );
//
  			Params.TcpPort=80;  
			Params.TcpTxDelay=100;
			//wm_sprintf ( Params.TcpServ, "200.207.48.234"); //TOPTEC
			//wm_sprintf ( Params.TcpServ, "200.245.83.99"); //CEBI 200.245.83.17
			wm_sprintf ( Params.TcpServ, SERVIDOR);
			sReturn = ed_SocketSetConfig ( ED_ID_TCPSOCKET_1,&Params );
			sReturn=ed_DialupGetIpInformations(&Infos);
            
  			switch ( sReturn )
				{
					case 0 :
///                      adl_atSendResponse( ADL_AT_UNS,"\r\nO status de ed_DialupGetIpInformations esta OK" );
						wm_sprintf ( Buff, "\r\nLocal IP : %s\r\n", ConvertIP_itoa ( Infos.LocalIP, locIP ));
   						TRACE (( 1, Buff ));
						adl_atSendResponse(ADL_AT_UNS, Buff);
						AVL_GPRS_OK = TRUE;
						wm_sprintf (  trajeto_temp , "GET /g.php?str=%s|%s;%s;%s;%s;%s;%s;%s;Conexao iniciada|",VEICULO, GPS_DATA,GPS_HORA,GPS_LAT,GPS_LON,GPS_DIRECAO,GPS_VELOCIDADE,GPS_HDOP);
						                                                                                  //1|     260406  ;213008  ;2244.83338S;04720.15651W;290;14;2;asdf|
						wm_strcat ( TRAJETO, trajeto_temp );

//						if (GPS_INICIADO) {} 
//						else {
//								GPS_INICIADO= TRUE;
//								gps_run();
//							}
						break;
					case ED_ERR_NOT_INIT :
                        adl_atSendResponse( ADL_AT_UNS,"\r\nED_ERR_NOT_INIT" );
						AVL_GPRS_OK = FALSE;
						//termina_a_conexao();
						break;
					case ED_ERR_INVALID_ARG :
						adl_atSendResponse( ADL_AT_UNS,"\r\nED_ERR_INVALID_ARG" );
						AVL_GPRS_OK = FALSE;
						//termina_a_conexao();
						break;
					case ED_ERR_PHY_NOT_ACTIVATED :
						adl_atSendResponse( ADL_AT_UNS,"\r\nED_ERR_PHY_NOT_ACTIVATED" );
						AVL_GPRS_OK = FALSE;
						//termina_a_conexao();
						break;
				}
	 		break;
		case ED_INFO_CONNECT:
			adl_atSendResponse( ADL_AT_UNS,"\r\nED_INFO_CONNECT" );
			//AVL_GPRS_OK = FALSE;
			break;
		case ED_OK_PPP:
			TRACE( ( 1, "Inside ED_OK_PPP" ) );
			ed_DialupGetIpInformations(&ip_info);
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_OK_PPP Local ip is :");
			dotted_notation(ip_info.LocalIP);
			break;
		case ED_OK_ON_HOOK:
			adl_atSendResponse( ADL_AT_UNS,"\r\nED_OK_ON_HOOK" );
			TRACE( ( 1, "Dial up connection closed" ) );
//			adl_atSendResponse( ADL_AT_UNS, "\r\nDesligando o Radio CFUN=0" );
//			adl_atCmdCreate("at+cfun=0",TRUE, (adl_atRspHandler_t) CFUN0_Response_Handler,"OK",NULL );
//			adl_atSendResponse( ADL_AT_UNS, "\r\nDesligando o Radio CFUN=1" );
//			adl_atCmdCreate("at+cfun=1",TRUE, (adl_atRspHandler_t) CFUN1_Response_Handler,"OK",NULL );
			//termina_a_conexao();

            AVL_GPRS_OK = FALSE; 
            // REINICIA A CONEXAO
			adl_atSendResponse( ADL_AT_UNS, "\r\nDial up connection closed" );
			break;
		case ED_ERR_BUSY:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_BUSY");
			AVL_GPRS_OK = FALSE;
			//termina_a_conexao();
			break;
		case ED_ERR_NO_ANSWER:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_ANSWER");
			AVL_GPRS_OK = FALSE;
			//termina_a_conexao();
			break;
		case ED_ERR_NO_CARRIER:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_NO_CARRIER");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_PPP_ERROR:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_PPP_ERROR");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_PPP_TIMEOUT:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_PPP_TIMEOUT");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_INVALID_EVENT:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_INVALID_EVENT");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_PHY_TIMEOUT:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_PHY_TIMEOUT");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_NETWORK_KO:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_NETWORK_KO");
			//AVL_GPRS_OK = FALSE;
			termina_a_conexao();
			break;
		case ED_ERR_SIM_REMOVED:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_SIM_REMOVED");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_WM_FLOW_OPEN:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_WM_FLOW_OPEN");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_WM_PARSER_FLOW:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_WM_PARSER_FLOW");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_WM_GPRS_OPEN:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_WM_GPRS_OPEN");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_GPRS_ABORTED:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_GPRS_ABORTED");
			adl_atSendResponse(ADL_AT_UNS,"\r\nErro GPRS interno. Verifique os paramentros APN");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_WM_GPRS_IPCP:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_WM_GPRS_IPCP");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;
		case ED_ERR_GPRS_SESSION_LOST:
			adl_atSendResponse(ADL_AT_UNS,"\r\nED_ERR_GPRS_SESSION_LOST");
			//termina_a_conexao();
			AVL_GPRS_OK = FALSE;
			break;

		default:
			//TRACE((1,"default or error received in gprsHandler: responseCode - %d", responseCode));
			adl_atSendResponse( ADL_AT_UNS, "\r\nErro retornado pela funcao gprsHandler" );
			termina_a_conexao();
			//AVL_GPRS_OK = FALSE;
			break;
	}
}

void Timer_Handler(u8 Id)
{
	s8 returnCode;
	adl_tmr_t *tt;
	u16 timeout_period=20;
    TRACE (( 1, "socket.c: Timer_Handler" ));
	returnCode = ed_DialupConnectionStart((ed_ResponseCbk_f) dialupHandler );
	
	if(returnCode == 0)
	{
		TRACE((1,"ed_DialupConnectionStart Deu Certo = %d",returnCode));
		adl_atSendResponse(ADL_AT_UNS,"\r\nSolicitando informacoes do ip. Por favor espere...\r\n");
	}
	else
	{
		adl_atSendResponse( ADL_AT_UNS, "A conexao falhor...ativanto timer para tentar denovo!" );
		TRACE((1,"ed_DialupConnectionStart Falhou = %d",returnCode));
		// Ativa o timer para re-tentar a conexao a cada dois segundos
		tt=(adl_tmr_t *)adl_tmrSubscribe(FALSE, timeout_period, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_Handler);
	}
}

s16 CGATT_Response_Handler (adl_atResponse_t *paras)
{
	adl_tmr_t *tt;
	u16 timeout_period=20;
	adl_atSendResponse(ADL_AT_RSP,"\r\nCGATT Handler");

	switch ( paras->RspID )
    {
		case ADL_STR_OK:
			//GPRS is attached, we set a timer 
			tt=(adl_tmr_t *)adl_tmrSubscribe(FALSE, timeout_period, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_Handler);
			break;
	}
	return FALSE;
}

//INICIA CONEXACAO DO GPRS
void Inicia_o_Funcionamento_GPRS ( void )
{
    adl_atSendResponse(ADL_AT_RSP,"\r\nIniciando a conexao GPRS");
	
    // Incicializa Paramentros para conexao GPRS
    ParamsGPRS.Cid=1; //Configura canal 1 de conexao (4 canais estao disponiveis)
    ParamsGPRS.Mode=1; //Configura o modem para conexao GPRS

//    wm_strcpy(ParamsGPRS.ApnServ,"claro.com.br");
//    wm_strcpy(ParamsGPRS.ApnUn,"claro");
//    wm_strcpy(ParamsGPRS.ApnPw,"claro");
    
//    wm_strcpy(ParamsGPRS.ApnServ,"tim.br");
//    wm_strcpy(ParamsGPRS.ApnUn,"tim");
//    wm_strcpy(ParamsGPRS.ApnPw,"tim");

    wm_strcpy(ParamsGPRS.ApnServ,"wap.vivo.com.br");
    wm_strcpy(ParamsGPRS.ApnUn,"vivo");
    wm_strcpy(ParamsGPRS.ApnPw,"vivo");


    ed_GprsSetConfig(&ParamsGPRS);
   
	// ativa GPRS
    adl_atCmdCreate("at+cgatt=1",TRUE, (adl_atRspHandler_t) CGATT_Response_Handler,"OK",NULL );

    //  IMPRIME OPERADORA
    adl_atSendResponse ( ADL_AT_UNS, "\n\rOperadora de telefonia: " );
	adl_atSendResponse ( ADL_AT_UNS, ParamsGPRS.ApnUn );  //TIM OU CLARO
}

// Funcao que verifica o SIM CARD
void SimCard(u8 Resposta)
{
	switch ( Resposta )
    {
		case ADL_SIM_EVENT_FULL_INIT: 
			adl_atSendResponse ( ADL_AT_UNS, "\r\nSIM card conectado e funcionando");
    		// Inicia conexao, mas primeiro da um tempinho
			adl_atSendResponse ( ADL_AT_UNS, "\r\nSera iniciado a tentativa de conexao em 5 segundos");
			(adl_tmr_t *)adl_tmrSubscribe(FALSE, 50, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Inicia_o_Funcionamento_GPRS);
			break;
		case ADL_SIM_EVENT_REMOVED: 
			adl_atSendResponse ( ADL_AT_UNS, "\r\nSIM CARD Removido");
			break;
		case ADL_SIM_EVENT_INSERTED: 
			adl_atSendResponse ( ADL_AT_UNS, "\r\nSIM card inserido");
			break;
		case ADL_SIM_EVENT_PIN_ERROR: 
			adl_atSendResponse ( ADL_AT_UNS, "\r\nPIN Code Incorreto");
			break;
		case ADL_SIM_EVENT_PIN_OK: 
			adl_atSendResponse ( ADL_AT_UNS, "\r\nO PIN esta correto");
			break;
		case ADL_SIM_EVENT_PIN_NO_ATTEMPT: 
			adl_atSendResponse ( ADL_AT_UNS, "\r\nADL_SIM_EVENT_PIN_NO_ATTEMPT - o PIN não responde");
			break;
		case ADL_SIM_EVENT_PIN_WAIT: 
			adl_atSendResponse ( ADL_AT_UNS, "\r\nADL_SIM_EVENT_PIN_WAIT");
			break;
	}
}

s16 WATCHDOG_Response_Handler (adl_atResponse_t *paras)
{
	return TRUE;
}

void Timer_WATCHDOG(u8 Id)
{
	//adl_atSendResponse ( ADL_AT_UNS, "\n\rWACTHDOG" );
	if (WATCHDOG_ON_OFF) 
	{ 
		WATCHDOG_ON_OFF=FALSE;
		adl_atCmdCreate("AT+WIOW=1,1",TRUE, (adl_atRspHandler_t) WATCHDOG_Response_Handler,"OK",NULL );
	} else {
		WATCHDOG_ON_OFF=TRUE;
		adl_atCmdCreate("AT+WIOW=1,0",TRUE, (adl_atRspHandler_t) WATCHDOG_Response_Handler,"OK",NULL );
    }
	(adl_tmr_t *)adl_tmrSubscribe(FALSE, 1500, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_WATCHDOG);
}


//void testa_conexao_apos_5minutos_ligado(u8 Id)
//{
//    if (AVL_GPRS_OK){ } else {termina_a_conexao();}
//}

// PROGRAMA PRINCIPAL
void adl_main ( adl_InitType_e InitType )
{
	ascii TEXTOAUX[50];
	ascii TEXTO_AUX[50];
	s8 resp;
	contador_que_zera_apenas_quando_da_certo=0;

	adl_atSendResponse ( ADL_AT_UNS, "\n\rRastreador (sem flash) VERSAO - 2.1 24-12-2008" );
	wm_sprintf ( TEXTOAUX, "\n\rVeiculo %s ", VEICULO  );
	adl_atSendResponse ( ADL_AT_UNS, TEXTOAUX );
	if (Regra_Atualizacao_Inteligente) 
		{ adl_atSendResponse ( ADL_AT_UNS, "\n\rRegra de atualizacao inteligente" );}
	else
		{ adl_atSendResponse ( ADL_AT_UNS, "\n\rFrequencia de atualizacao de posicao fixa" );}

	contador_tentativas_de_envio=0; // Contador utilizado para contar numero de vezes que falha a a tentativa de enviar posicao
	CREG_OK=FALSE;

    
	adl_atSendResponse(ADL_AT_UNS,"\r\nWatchDog Ativado na GPO0 - variando a cada 2.5 minutos");
	(adl_tmr_t *)adl_tmrSubscribe(FALSE, 1500, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_WATCHDOG);

	resp=adl_flhRead ("VAR_TRAJETO", 0 , 1000, TRAJETO);
	if (resp==OK) {
	  resp=adl_flhErase("VAR_TRAJETO",0);
	} else {
	  wm_sprintf ( TRAJETO, "GET /g.php?str=%s|;;;;;;;PROGRAMA_INICIADO|", VEICULO );
	                                       //1|260406;213008;2244.83338S;04720.15651W;290;14;2;asdf|
	}
	AVL_GPRS_OK=FALSE;
	GPS_INICIADO= FALSE;
    
    adl_atSendResponse(ADL_AT_RSP,"\r\nPROGRAMA INICIADO");
	ed_Init();  // Inicia biblioteca ed_Lib
	adl_simSubscribe(SimCard,"8486");

	gps_run();

	// ****** TIMER PARA ENVIO DE DADOS ***************************************************************/
    (adl_tmr_t *)adl_tmrSubscribe(TRUE, Frequencia_atualizacao_servidor, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) Timer_Envia_Buffer);

    // ****** TIMER PARA checar o GPRS depois de 5 minutos ligado ***************************************************
    //(adl_tmr_t *)adl_tmrSubscribe(FALSE, 3000, ADL_TMR_TYPE_100MS, (adl_tmrHandler_t) testa_conexao_apos_5minutos_ligado);// (5 minutos)
}