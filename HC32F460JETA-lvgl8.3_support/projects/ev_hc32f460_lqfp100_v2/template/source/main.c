/**
 *******************************************************************************
 * @file  template/source/main.c
 * @brief Main program template for the Device Driver Library.
 @verbatim
   Change Logs:
   Date             Author          Notes
   2022-03-31       CDT             First version
 @endverbatim
 *******************************************************************************
 * Copyright (C) 2022-2025, Xiaohua Semiconductor Co., Ltd. All rights reserved.
 *
 * This software component is licensed by XHSC under BSD 3-Clause license
 * (the "License"); You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                    opensource.org/licenses/BSD-3-Clause
 *
 *******************************************************************************
 */

/*******************************************************************************
 * Include files
 ******************************************************************************/
#include "main.h"
#include "lcd_init.h"
#include "lcd.h"
#include "DA213.h"
#include "stdio.h"
#include "string.h"

#include "MultiTimer.h"
#include "multi_button.h"

#include "lvgl.h"
#include "lv_port_disp.h"
#include "tarot_lvgl_ui.h"
#include "tarot_lvgl_images.h"

/**
 * @addtogroup HC32F460_DDL_Examples
 * @{
 */

/**
 * @addtogroup LL_Templates
 * @{
 */

/*******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/*******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/

/*******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/*******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/
static void BSP_CLK_Init(void);
static void LCD_SPI_Config(void);

volatile uint8_t g_dma_transfer_complete = 0;

/**
 * @brief  DMA transfer complete callback function
 * @note   Check if the correct channel triggered the interrupt (prevent false trigger)
 */
static void DMA_TransCompleteCallback(void)
{
    /* Check if the correct channel triggered the interrupt (prevent false trigger) */
    if(DMA_GetTransCompleteStatus(DMA_UNIT, DMA_TX_INT_CH))
    {
        DMA_ClearTransCompleteStatus(DMA_UNIT, DMA_TX_INT_CH);
        g_dma_transfer_complete = 1; /* Notify main loop that one frame transfer is complete */
    }
}

/*******************************************************************************
 * Local variable definitions ('static')
 ******************************************************************************/


static Button left_bnt1, left_btn2, right_btn1;

/*******************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/
uint8_t chip_id;

/**
 * @brief  Initialize on-board peripherals
 * @note   Initialize LCD backlight, LED, motor, buttons and ADC channel
 */
void On_Borad_Peripheral_Init()
{
		stc_gpio_init_t stcGpioInit;
		GPIO_StructInit(&stcGpioInit);
	
		/* Initialize LCD backlight, on-board LED and motor pins as output */
		stcGpioInit.u16PinState = PIN_STAT_RST;
		stcGpioInit.u16PinDir = PIN_DIR_OUT;
		
		GPIO_Init(LCD_BL_PORT, LCD_BL_PIN, &stcGpioInit);
		GPIO_Init(ON_BOARD_LED_PORT, ON_BOARD_LED_PIN, &stcGpioInit);
		GPIO_Init(ON_BOARD_MOTOR_PORT, ON_BOARD_MOTOR_PIN, &stcGpioInit);
	
		/* Initialize button pins as input with pull-up */
		stcGpioInit.u16PullUp = PIN_PU_ON;
		stcGpioInit.u16PinDir =  PIN_DIR_IN;
	
		GPIO_Init(LEFT_KEY1_PORT, LEFT_KEY1_PIN, &stcGpioInit);
		GPIO_Init(LEFT_KEY2_PORT, LEFT_KEY2_PIN, &stcGpioInit);
		GPIO_Init(RIGHT_KEY1_PORT, RIGHT_KEY1_PIN, &stcGpioInit);
	
		/* Initialize ADC channel pin as analog input */
    stcGpioInit.u16PinAttr = PIN_ATTR_ANALOG;
    GPIO_Init(ADC_CH_PORT, ADC_CH_PIN, &stcGpioInit);
		
}

uint8_t read_button_gpio(uint8_t button_id)
{
    switch (button_id) {
        case 1:
            return !GPIO_ReadInputPins(LEFT_KEY1_PORT, LEFT_KEY1_PIN);
        case 2:
            return !GPIO_ReadInputPins(LEFT_KEY2_PORT, LEFT_KEY2_PIN);
				case 3:
						return !GPIO_ReadInputPins(RIGHT_KEY1_PORT, RIGHT_KEY1_PIN);
        default:
            return 0;
    }
}

void left1_btn_single_click_callback(Button* btn_handle)
{
		GPIO_TogglePins(ON_BOARD_LED_PORT, ON_BOARD_LED_PIN);
}

void left1_btn_double_click_callback(Button* btn_handle)
{
		GPIO_TogglePins(ON_BOARD_MOTOR_PORT, ON_BOARD_MOTOR_PIN);
}

/**
 * @brief  Right button single click callback - trigger tarot reading
 * @param  btn_handle Button handle pointer
 */
void right1_btn_single_click_callback(Button* btn_handle)
{
		static uint32_t reading_count = 0;
		reading_count++;
		/* Use counter as seed (for testing). In production, use RTC date */
		uint32_t seed = reading_count * 12345;
		TarotUI_DoDailyReading(seed);
}

/**
 * @brief  Main function of template project
 * @param  None
 * @retval int32_t return value, if needed
 */
int32_t main(void)
{
    /* Register write enable for some required peripherals. */
    LL_PERIPH_WE(LL_PERIPH_ALL);
		/* Configure debug port: only SWD, disable JTAG */
		GPIO_SetDebugPort(GPIO_PIN_DEBUG, DISABLE);
	
		GPIO_SetDebugPort(GPIO_PIN_SWDIO | GPIO_PIN_SWCLK, ENABLE);
		/* GPIO_SetDebugPort(GPIO_PIN_SWO | GPIO_PIN_TRST, DISABLE); */

		BSP_CLK_Init();
	
		SysTick_Init(1000);
	
		On_Borad_Peripheral_Init();
	
		LCD_SPI_Config();
	
		/* Initialize LVGL */
		lv_init();
		lv_port_disp_init();
		
		/* Initialize DA213 accelerometer */
		DA213_Init();
		
		/* Initialize Tarot UI */
		TarotUI_Init();
		TarotUI_CreateMainScreen();
		
		/* Perform initial reading with fixed seed */
		/* In production, use RTC date: TarotUI_GenerateDateSeed(year, month, day) */
		TarotUI_DoDailyReading(0x20250115);  /* Example: 2025-01-15 */
		
		LL_PERIPH_WP(LL_PERIPH_ALL);

		/* Initialize buttons */
		button_init(&left_bnt1, read_button_gpio, 1, 1);
		button_init(&left_btn2, read_button_gpio, 1, 2);
		button_init(&right_btn1, read_button_gpio, 1, 3);
		
		/* Attach button callbacks */
		button_attach(&left_bnt1, BTN_SINGLE_CLICK , left1_btn_single_click_callback);
		button_attach(&left_bnt1, BTN_DOUBLE_CLICK , left1_btn_double_click_callback);
		button_attach(&right_btn1, BTN_SINGLE_CLICK, right1_btn_single_click_callback);
		
		/* Start button scanning */
		button_start(&left_bnt1);
		button_start(&left_btn2);
		button_start(&right_btn1);
		
		/* Read DA213 chip ID */
		chip_id = DA213_ReadID();
		
		short acc_x, acc_y, acc_z;
		char temp_buff[21];

    /* Main loop */
    for (;;) {
				/* Read accelerometer data (for future shake detection) */
				DA213_Read_XYZ(&acc_x, &acc_y, &acc_z);
        
				/* Handle LVGL tasks */
				lv_task_handler();
    }
}

/**
 * @}
 */

/**
 * @}
 */
/**
 * @brief  BSP clock initialize.
 *         Set board system clock to MPLL@200MHz
 * @param  None
 * @retval None
 */
static void BSP_CLK_Init(void)
{
    stc_clock_xtal_init_t     stcXtalInit;
    stc_clock_pll_init_t      stcMpllInit;

    GPIO_AnalogCmd(BSP_XTAL_PORT, BSP_XTAL_PIN, ENABLE);
    (void)CLK_XtalStructInit(&stcXtalInit);
    (void)CLK_PLLStructInit(&stcMpllInit);

    /* Set bus clk div. */
    CLK_SetClockDiv(CLK_BUS_CLK_ALL, (CLK_HCLK_DIV1 | CLK_EXCLK_DIV2 | CLK_PCLK0_DIV1 | CLK_PCLK1_DIV2 | \
                                      CLK_PCLK2_DIV4 | CLK_PCLK3_DIV4 | CLK_PCLK4_DIV2));

    /* Config Xtal and enable Xtal */
    stcXtalInit.u8Mode = CLK_XTAL_MD_OSC;
    stcXtalInit.u8Drv = CLK_XTAL_DRV_ULOW;
    stcXtalInit.u8State = CLK_XTAL_ON;
    stcXtalInit.u8StableTime = CLK_XTAL_STB_2MS;
    (void)CLK_XtalInit(&stcXtalInit);

		/* MPLL config for 24MHz crystal to get 200MHz */
		stcMpllInit.PLLCFGR = 0UL;
		stcMpllInit.PLLCFGR_f.PLLM = 5UL;    /* M = 6 (24MHz/6=4MHz) */
		stcMpllInit.PLLCFGR_f.PLLN = 99UL;   /* N = 100 (4MHz*100=400MHz) */
		stcMpllInit.PLLCFGR_f.PLLP = 1UL;    /* P = 2 (400MHz/2=200MHz) */
		stcMpllInit.PLLCFGR_f.PLLQ = 1UL;    /* Q = 2 */
		stcMpllInit.PLLCFGR_f.PLLR = 1UL;    /* R = 2 */
		stcMpllInit.u8PLLState = CLK_PLL_ON;
		stcMpllInit.PLLCFGR_f.PLLSRC = CLK_PLL_SRC_XTAL;
    (void)CLK_PLLInit(&stcMpllInit);
    /* Wait MPLL ready. */
    while (SET != CLK_GetStableStatus(CLK_STB_FLAG_PLL)) {
        ;
    }

    /* sram init include read/write wait cycle setting */
    SRAM_SetWaitCycle(SRAM_SRAMH, SRAM_WAIT_CYCLE0, SRAM_WAIT_CYCLE0);
    SRAM_SetWaitCycle((SRAM_SRAM12 | SRAM_SRAM3 | SRAM_SRAMR), SRAM_WAIT_CYCLE1, SRAM_WAIT_CYCLE1);

    /* flash read wait cycle setting */
    (void)EFM_SetWaitCycle(EFM_WAIT_CYCLE5);
    /* 3 cycles for 126MHz ~ 200MHz */
    GPIO_SetReadWaitCycle(GPIO_RD_WAIT3);
    /* Switch driver ability */
    (void)PWC_HighSpeedToHighPerformance();
    /* Switch system clock source to MPLL. */
    CLK_SetSysClockSrc(CLK_SYSCLK_SRC_PLL);
    /* Reset cache ram */
    EFM_CacheRamReset(ENABLE);
    EFM_CacheRamReset(DISABLE);
    /* Enable cache */
    EFM_CacheCmd(ENABLE);
}

/**
 * @brief  Configure LCD SPI interface with DMA
 * @note   Configure SPI3 for LCD communication with DMA support
 */
static void LCD_SPI_Config(void)
{
		stc_spi_init_t stcSpiInit;
		stc_spi_delay_t  stcSpiDelayConfig;
		stc_dma_init_t stcDmaInit;
    stc_gpio_init_t stcGpioInit;
		stc_irq_signin_config_t stcIrqSignConfig;
		
	
    (void)GPIO_StructInit(&stcGpioInit);
    stcGpioInit.u16PinDrv       = PIN_HIGH_DRV;
		stcGpioInit.u16PullUp       = PIN_PU_ON;
    /* LCD_SS_PORT not used in this configuration */
    (void)GPIO_Init(LCD_SCK_PORT,  LCD_SCK_PIN,  &stcGpioInit);
    (void)GPIO_Init(LCD_MOSI_PORT, LCD_MOSI_PIN, &stcGpioInit);
	
		/* Configure GPIO function for SPI */
    GPIO_SetFunc(LCD_SCK_PORT,  LCD_SCK_PIN,  LCD_SCK_FUNC);
    GPIO_SetFunc(LCD_MOSI_PORT, LCD_MOSI_PIN, LCD_MOSI_FUNC);

    /* Configuration SPI */
    FCG_Fcg1PeriphClockCmd(SPI_CLK, ENABLE);
    SPI_StructInit(&stcSpiInit);
    stcSpiInit.u32WireMode          = SPI_4_WIRE;
    stcSpiInit.u32TransMode         = SPI_SEND_ONLY;  /* Send only mode, for LCD */
    stcSpiInit.u32MasterSlave       = SPI_MASTER;
    stcSpiInit.u32Parity            = SPI_PARITY_INVD;
    stcSpiInit.u32SpiMode           = SPI_MD_3;
    stcSpiInit.u32BaudRatePrescaler = SPI_BR_CLK_DIV2;
    stcSpiInit.u32DataBits          = SPI_DATA_SIZE_8BIT;
    stcSpiInit.u32FirstBit          = SPI_FIRST_MSB;
    stcSpiInit.u32FrameLevel        = SPI_1_FRAME;
    (void)SPI_Init(SPI_UNIT, &stcSpiInit);
		
		/* Configure SPI delay timing */
		stcSpiDelayConfig.u32IntervalDelay = SPI_INTERVAL_TIME_1SCK;
		stcSpiDelayConfig.u32ReleaseDelay  = SPI_RELEASE_TIME_1SCK;
		stcSpiDelayConfig.u32SetupDelay = SPI_SETUP_TIME_1SCK;
		(void)SPI_DelayStructInit(&stcSpiDelayConfig);
    
    /* DMA configuration */
    FCG_Fcg0PeriphClockCmd(DMA_CLK, ENABLE);
    (void)DMA_StructInit(&stcDmaInit);
    stcDmaInit.u32BlockSize  = 1;
    stcDmaInit.u32TransCount = 1;
    stcDmaInit.u32DataWidth  = DMA_DATAWIDTH_8BIT;
		
    /* Configure DMA TX channel */
    stcDmaInit.u32SrcAddrInc  = DMA_SRC_ADDR_INC;
    stcDmaInit.u32DestAddrInc = DMA_DEST_ADDR_FIX;
    stcDmaInit.u32DestAddr    = (uint32_t)(&SPI_UNIT->DR);
		stcDmaInit.u32SrcAddr     = 0;
		stcDmaInit.u32IntEn      = DMA_INT_ENABLE;
    if (LL_OK != DMA_Init(DMA_UNIT, DMA_TX_CH, &stcDmaInit)) {
        for (;;) {
        }
    }
    AOS_SetTriggerEventSrc(DMA_TX_TRIG_CH,  SPI_TX_EVT_SRC);
		
		/* Enable common trigger event 1 to trigger DMA1 channel 0 transfer */
		AOS_CommonTriggerCmd(DMA_TX_TRIG_CH, AOS_COMM_TRIG1, ENABLE);
		/* Set common event 1 source to AOS software trigger */
		AOS_SetTriggerEventSrc(AOS_COMM_1, EVT_SRC_AOS_STRG);
		
    /* DMA interrupt NVIC configuration */
    stcIrqSignConfig.enIntSrc    = DMA_TX_INT_SRC;
    stcIrqSignConfig.enIRQn      = DMA_TX_IRQ_NUM;
    stcIrqSignConfig.pfnCallback = &DMA_TransCompleteCallback;
    (void)INTC_IrqSignIn(&stcIrqSignConfig);
    NVIC_ClearPendingIRQ(stcIrqSignConfig.enIRQn);
    NVIC_SetPriority(stcIrqSignConfig.enIRQn, DDL_IRQ_PRIO_DEFAULT);
    NVIC_EnableIRQ(stcIrqSignConfig.enIRQn);
		
		DMA_Cmd(DMA_UNIT, ENABLE);
		
		SPI_Cmd(SPI_UNIT, ENABLE);
}

/**
 * @brief  SysTick interrupt handler
 * @note   Update system tick, LVGL tick and button scanning
 */
static uint8_t button_ticks_5cnt;
void SysTick_Handler(void)
{
    SysTick_IncTick();
		lv_tick_inc(1);
		/* Button scanning every 4ms (5 ticks * 1ms = 5ms, but counter starts at 0) */
		if(++button_ticks_5cnt > 3 ){
			button_ticks();
			button_ticks_5cnt = 0;
		}
    __DSB();  /* Arm Errata 838869 */
}

/**
 * @brief  Initialize QSPI memory mapping
 * @note   Configure QSPI Flash for memory-mapped access
 */
void SystemInit_QspiMem(void)
{
    /* QSPI configure */
    CM_GPIO->PWPR = 0xA501U;
    /* High driver */
    CM_GPIO->PCRB1  = 0x0020U;
    CM_GPIO->PCRB14  = 0x0020U;
    CM_GPIO->PCRB13  = 0x0020U;
    CM_GPIO->PCRB12  = 0x0020U;
    CM_GPIO->PCRB10 = 0x0020U;
    CM_GPIO->PCRB2 = 0x0020U;
    /* Set function */
    CM_GPIO->PFSRB1  = 0x07U;
    CM_GPIO->PFSRB14  = 0x07U;
    CM_GPIO->PFSRB13  = 0x07U;
    CM_GPIO->PFSRB12  = 0x07U;
    CM_GPIO->PFSRB10 = 0x07U;
    CM_GPIO->PFSRB2 = 0x07U;
    /* QSPI configure */
    CM_PWC->FCG1 &= ~0x00000008UL;
    CM_QSPI->CR   = 0x0001000D;
    CM_QSPI->CSCR = 0x00000011;
    CM_QSPI->FCR  = 0x00008332;
}

/*******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
