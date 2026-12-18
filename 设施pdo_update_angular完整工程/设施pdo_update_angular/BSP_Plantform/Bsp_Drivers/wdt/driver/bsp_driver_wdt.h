#ifndef __BSP_DRIVER_WDT_H__
#define __BSP_DRIVER_WDT_H__

/********************************** Includes *********************************/
#include "iwdg.h"

/********************************** Defines **********************************/
#ifndef NRF_MODULE_ENABLED
#define NRF_MODULE_ENABLED(flag) ((flag) ? 1 : 0)
#endif

#ifndef GWP_WDT_MONITOR
#define GWP_WDT_MONITOR 1
#endif

#ifndef GWP_WDT_MONITOR_ENABLED
#define GWP_WDT_MONITOR_ENABLED 1
#endif

/* StdPeriph 超时参数（仅在未使用 HAL 时生效）
 * Tout = (Reload+1) * Prescaler / LSI;  典型 LSI ~ 40kHz
 * 默认约 1.024s：Prescaler=32, Reload=1279
 */
#ifndef IWDG_PRESCALER_CFG
#define IWDG_PRESCALER_CFG    IWDG_Prescaler_32
#endif

#ifndef IWDG_RELOAD_VAL
#define IWDG_RELOAD_VAL       1279
#endif

/********************************** Variables ********************************/
typedef enum
{
    WDT_SUCCESS = 0,
    WDT_ERROR_INVALID_STATE = -1,
    WDT_ERROR_NO_MEM        = -2,
    WDT_ERROR_BUSY          = -3,
    WDT_ERROR_RESOURCES     = -4,
    WDT_ERROR_INVALID_PARAM = -5,
} ret_code_t;


/********************************** Functions ********************************/
ret_code_t hal_wdt_init(void);

ret_code_t hal_wdt_enable(void);

ret_code_t hal_wdt_feed(void);

#endif /* __BSP_DRIVER_WDT_H__ */
