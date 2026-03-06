/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Esercizio LCD - Scrittura nome "Matteo"
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
// Macro per semplificare l'uso delle librerie LL
#define SET(c)      LL_GPIO_SetOutputPin(c##_GPIO_Port, c##_Pin)
#define RESET(c)    LL_GPIO_ResetOutputPin(c##_GPIO_Port, c##_Pin)
#define DIR_IN(c)   LL_GPIO_SetPinMode(c##_GPIO_Port, c##_Pin, LL_GPIO_MODE_INPUT)
#define DIR_OUT(c)  LL_GPIO_SetPinMode(c##_GPIO_Port, c##_Pin, LL_GPIO_MODE_OUTPUT)
#define READ(c)     LL_GPIO_IsInputPinSet(c##_GPIO_Port, c##_Pin)
/* USER CODE END PD */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

/* USER CODE BEGIN PFP */
// Prototipi delle funzioni richieste dalle slide
void Delay_uS(int uSTim);
void setLcdDataPort(uint8_t portDato);
int lcdCheckBusy(void);
void lcdInit(void);
void lcdSendChar(char c);
void lcdSendCmd(uint8_t cmd);
/* USER CODE END PFP */

/* USER CODE BEGIN 0 */
// Funzione per micro-ritardi
void Delay_uS(int uSTim) {
    for(int i = 0; i < (uSTim * 8); i++) {
        __NOP();
    }
}

// Gestione dei 4 bit di dati (DB4, DB5, DB6, DB7)
void setLcdDataPort(uint8_t portDato) {
    if (portDato & 0x01) SET(disp_db4); else RESET(disp_db4);
    if (portDato & 0x02) SET(disp_db5); else RESET(disp_db5);
    if (portDato & 0x04) SET(disp_db6); else RESET(disp_db6);
    if (portDato & 0x08) SET(disp_db7); else RESET(disp_db7);
}

// Lettura del Busy Flag (Pagina 30)
int lcdCheckBusy(void) {
    int busy = 0;
    DIR_IN(disp_db7);   // DB7 in ingresso per leggere
    SET(disp_rw);       // RW a 1 (Read)
    RESET(disp_rs);     // RS a 0 (Command)

    Delay_uS(2);
    SET(disp_en);
    Delay_uS(2);
    busy = READ(disp_db7); // Leggo se è occupato
    RESET(disp_en);

    // Secondo impulso obbligatorio per il bus a 4 bit
    Delay_uS(2);
    SET(disp_en);
    Delay_uS(2);
    RESET(disp_en);

    DIR_OUT(disp_db7);  // Riporto DB7 in uscita
    return busy;
}

// Inizializzazione Display (Pagina 27)
void lcdInit(void) {
    RESET(disp_en);
    RESET(disp_rs);
    RESET(disp_rw);
    HAL_Delay(150); // Attesa iniziale

    // Sequenza di risveglio Hitachi
    setLcdDataPort(0x03);
    SET(disp_en); Delay_uS(5); RESET(disp_en);
    HAL_Delay(5);
    SET(disp_en); Delay_uS(5); RESET(disp_en);
    HAL_Delay(1);
    SET(disp_en); Delay_uS(5); RESET(disp_en);

    // Imposto modalità 4 bit
    setLcdDataPort(0x02);
    SET(disp_en); Delay_uS(5); RESET(disp_en);

    // Configurazione parametri
    lcdSendCmd(0x28); // 2 righe, font 5x8
    lcdSendCmd(0x0C); // Display ON, cursore OFF
    lcdSendCmd(0x06); // Incremento cursore
    lcdSendCmd(0x01); // Pulisci schermo
    HAL_Delay(2);
}

// Funzione per inviare comandi
void lcdSendCmd(uint8_t cmd) {
    while(lcdCheckBusy());
    RESET(disp_rs);
    RESET(disp_rw);

    setLcdDataPort((cmd >> 4) & 0x0F);
    SET(disp_en); Delay_uS(5); RESET(disp_en);

    setLcdDataPort(cmd & 0x0F);
    SET(disp_en); Delay_uS(5); RESET(disp_en);
}

// Funzione per inviare caratteri
void lcdSendChar(char c) {
    while(lcdCheckBusy());
    SET(disp_rs);    // RS a 1 per inviare dati
    RESET(disp_rw);

    setLcdDataPort((c >> 4) & 0x0F);
    SET(disp_en); Delay_uS(5); RESET(disp_en);

    setLcdDataPort(c & 0x0F);
    SET(disp_en); Delay_uS(5); RESET(disp_en);
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  /* USER CODE BEGIN 2 */
  lcdInit(); // Avvio lo schermo

  // Scrivo il tuo nome: MATTEO
  lcdSendChar('M');
  lcdSendChar('a');
  lcdSendChar('t');
  lcdSendChar('t');
  lcdSendChar('e');
  lcdSendChar('o');
  /* USER CODE END 2 */

  while (1)
  {
  }
}

/**
  * @brief Configurazione del Clock (non toccare questa parte)
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  __HAL_FLASH_SET_LATENCY(FLASH_LATENCY_1);
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) { Error_Handler(); }
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK|RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV1;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK) { Error_Handler(); }
}

/**
  * @brief Inizializzazione dei Pin (basata sui tuoi nomi disp_xxx)
  */
static void MX_GPIO_Init(void)
{
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};

  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOC);
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOF);
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOA);
  LL_IOP_GRP1_EnableClock(LL_IOP_GRP1_PERIPH_GPIOB);

  // Inizializzo tutti i pin a zero
  LL_GPIO_ResetOutputPin(disp_db4_GPIO_Port, disp_db4_Pin);
  LL_GPIO_ResetOutputPin(disp_db5_GPIO_Port, disp_db5_Pin);
  LL_GPIO_ResetOutputPin(disp_db6_GPIO_Port, disp_db6_Pin);
  LL_GPIO_ResetOutputPin(disp_db7_GPIO_Port, disp_db7_Pin);
  LL_GPIO_ResetOutputPin(disp_en_GPIO_Port, disp_en_Pin);
  LL_GPIO_ResetOutputPin(disp_rw_GPIO_Port, disp_rw_Pin);
  LL_GPIO_ResetOutputPin(disp_rs_GPIO_Port, disp_rs_Pin);

  GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;

  // Applica la configurazione a tutti i tuoi pin
  GPIO_InitStruct.Pin = disp_db4_Pin; LL_GPIO_Init(disp_db4_GPIO_Port, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = disp_db5_Pin; LL_GPIO_Init(disp_db5_GPIO_Port, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = disp_db6_Pin; LL_GPIO_Init(disp_db6_GPIO_Port, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = disp_db7_Pin; LL_GPIO_Init(disp_db7_GPIO_Port, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = disp_en_Pin;  LL_GPIO_Init(disp_en_GPIO_Port, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = disp_rw_Pin;  LL_GPIO_Init(disp_rw_GPIO_Port, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = disp_rs_Pin;  LL_GPIO_Init(disp_rs_GPIO_Port, &GPIO_InitStruct);
}

void Error_Handler(void) { __disable_irq(); while (1) {} }
