#include "main.h"

static void SystemClock_Config(void);
static void MX_GPIO_Init(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();

    while (1)
    {
        HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_PIN);
        HAL_Delay(300);
        HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_PIN);
        HAL_Delay(300);
        HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_PIN);
        HAL_Delay(300);
    }
}

/* HSI 16 MHz → PLL → 216 MHz SYSCLK (VOS1 + Over-Drive)
 * PLLM=8 → VCI=2 MHz, PLLN=216 → VCO=432 MHz, PLLP=2 → 216 MHz
 * APB1=HCLK/4=54 MHz, APB2=HCLK/2=108 MHz
 */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    osc.OscillatorType      = RCC_OSCILLATORTYPE_HSI;
    osc.HSIState            = RCC_HSI_ON;
    osc.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    osc.PLL.PLLState        = RCC_PLL_ON;
    osc.PLL.PLLSource       = RCC_PLLSOURCE_HSI;
    osc.PLL.PLLM            = 8;               /* VCI = 16/8 = 2 MHz */
    osc.PLL.PLLN            = 216;             /* VCO = 2×216 = 432 MHz */
    osc.PLL.PLLP            = RCC_PLLP_DIV2;  /* SYSCLK = 216 MHz */
    osc.PLL.PLLQ            = 9;               /* USB/SDMMC = 48 MHz */
    if (HAL_RCC_OscConfig(&osc) != HAL_OK)
        Error_Handler();

    /* Over-Drive required for 216 MHz at VOS1 */
    if (HAL_PWREx_EnableOverDrive() != HAL_OK)
        Error_Handler();

    clk.ClockType      = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
                         RCC_CLOCKTYPE_PCLK1  | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;   /* HCLK = 216 MHz */
    clk.APB1CLKDivider = RCC_HCLK_DIV4;     /* PCLK1 = 54 MHz (max 54) */
    clk.APB2CLKDivider = RCC_HCLK_DIV2;     /* PCLK2 = 108 MHz (max 108) */
    /* 216 MHz @ VOS1 OD → 7 wait states (RM0385 Table 7) */
    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_7) != HAL_OK)
        Error_Handler();
}

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    HAL_GPIO_WritePin(GPIOB, LD1_PIN | LD2_PIN | LD3_PIN, GPIO_PIN_RESET);

    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    gpio.Pin   = LD1_PIN | LD2_PIN | LD3_PIN;
    HAL_GPIO_Init(GPIOB, &gpio);
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}

/* Blink LD3 (red, PB14) rapidly to signal fault */
void Error_Handler(void)
{
    __disable_irq();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIOB->MODER &= ~(3UL << (14 * 2));
    GPIOB->MODER |=  (1UL << (14 * 2));
    while (1)
    {
        GPIOB->ODR ^= (1UL << 14);
        for (volatile uint32_t i = 0; i < 200000; i++) {}
    }
}
