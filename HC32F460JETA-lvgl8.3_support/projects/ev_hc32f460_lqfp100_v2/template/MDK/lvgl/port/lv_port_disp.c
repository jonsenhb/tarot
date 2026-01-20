/**
 * @file lv_port_disp.c
 * @brief LVGL display port implementation for HC32F460
 * @note  This file implements the display driver interface for LVGL
 */

/* Enable this file by setting the value to 1 */
#if 1

/*********************
 * INCLUDES
 *********************/
#include "lv_port_disp.h"
#include <stdbool.h>

/* Include LCD driver header files */
#include "lcd_init.h" 
#include "lcd.h"


/*********************
 * DEFINES
 *********************/
/* Display resolution: 240x320 */
#ifndef MY_DISP_HOR_RES
    #define MY_DISP_HOR_RES    240
#endif

#ifndef MY_DISP_VER_RES
    #define MY_DISP_VER_RES    320
#endif

/* Display buffer height (in pixels)
 * 100 is a good balance point.
 * Memory usage: 240 * 100 * 2byte = 48 KB (HC32F460 RAM is sufficient)
 */
#define DISP_BUF_HEIGHT    100

/**********************
 * TYPEDEFS
 **********************/

/**********************
 * STATIC PROTOTYPES
 **********************/
static void disp_init(void);

static void disp_flush(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p);

/**********************
 * STATIC VARIABLES
 **********************/

/**********************
 * MACROS
 **********************/

/**********************
 * GLOBAL FUNCTIONS
 **********************/

void lv_port_disp_init(void)
{
    /*-------------------------
     * Initialize your display
     * -----------------------*/
    disp_init();

    /*-----------------------------
     * Create a buffer for drawing
     *----------------------------*/
    
    /* Configure display buffer (using advanced double buffering + partial refresh mode) */
    static lv_disp_draw_buf_t draw_buf_dsc_1;
    
    /* Allocate buffer memory (using internal RAM) */
    static lv_color_t buf_1[MY_DISP_HOR_RES * DISP_BUF_HEIGHT];  

    /* Initialize drawing buffer */
    lv_disp_draw_buf_init(&draw_buf_dsc_1, buf_1, NULL, MY_DISP_HOR_RES * DISP_BUF_HEIGHT);   

    /*-----------------------------------
     * Register the display in LVGL
     *----------------------------------*/

    static lv_disp_drv_t disp_drv;                  /*Descriptor of a display driver*/
    lv_disp_drv_init(&disp_drv);                    /*Basic initialization*/

    /*Set the resolution of the display*/
    disp_drv.hor_res = MY_DISP_HOR_RES;
    disp_drv.ver_res = MY_DISP_VER_RES;

    /*Used to copy the buffer's content to the display*/
    disp_drv.flush_cb = disp_flush;

    /*Set a display buffer*/
    disp_drv.draw_buf = &draw_buf_dsc_1;

    /*Finally register the driver*/
    lv_disp_drv_register(&disp_drv);
}

/**********************
 * STATIC FUNCTIONS
 **********************/

/*Initialize your display and the required peripherals.*/
static void disp_init(void)
{
    /* Initialize LCD display */
    LCD_Init(); 
}

volatile bool disp_flush_enabled = true;

/* Enable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_enable_update(void)
{
    disp_flush_enabled = true;
}

/* Disable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_disable_update(void)
{
    disp_flush_enabled = false;
}

/* Display flush function - transfer data to LCD via DMA */
static void disp_flush(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p)
{
    if(disp_flush_enabled) {
        /* Calculate the area to be refreshed */
        uint16_t width = area->x2 - area->x1 + 1;
        uint16_t height = area->y2 - area->y1 + 1;

        /* Call DMA display function to transfer image data
         * Parameters: x, y, width, height, data pointer
         * Note: color_p is lv_color_t type, need to cast to uint8_t* for low-level function
         */
        LCD_ShowImage_DMA(area->x1, area->y1, width, height, (uint8_t *)color_p);
    }

    /* IMPORTANT!!! 
     * Must notify LVGL that one frame transfer is complete.
     * If using DMA transfer or interrupt mode (wait for completion), call this when Ready.
     */
    lv_disp_flush_ready(disp_drv);
}

#else /*Enable this file at the top*/

/*This dummy typedef exists purely to silence -Wpedantic.*/
typedef int keep_pedantic_happy;
#endif
