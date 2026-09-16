/**
 * @file bsp_ws2812_driver.c
 * @author 
 * @brief 
 * @version 0.1
 * @date 2025-04-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */

/********************************** Includes *********************************/
#include "bsp_ws2812_driver.h"

/********************************** Defines **********************************/

uint8_t ws2811_colors[WS2811_LED_NUM][3] = {0};
uint16_t ws2811_buf[WS2811_BUF_LEN];

static void ws2811_encode(const uint8_t *rgb, uint32_t len)
{
    uint32_t i, j, k = 0;
    for (i = 0; i < len; ++i)
    {
        uint8_t byte = rgb[i];
        for (j = 0; j < 8; ++j)
        {
            ws2811_buf[k++] = (byte & 0x80) ? DUTY_1 : DUTY_0;
            byte <<= 1;
        }
    }
}

void ws2811_show(void)
{
	ws2811_encode((uint8_t*)ws2811_colors, WS2811_LED_NUM * 3);

	DMA_Cmd(DMA1_Channel3, DISABLE);
	DMA1_Channel3->CMAR = (uint32_t)ws2811_buf;
	DMA_SetCurrDataCounter(DMA1_Channel3, WS2811_BUF_LEN);
	DMA_ClearFlag(DMA1_FLAG_TC3 | DMA1_FLAG_TE3);
	DMA_Cmd(DMA1_Channel3, ENABLE);

	TIM_Cmd(TIM3, ENABLE);

	/* 等待传输完成 */
	while (!DMA_GetFlagStatus(DMA1_FLAG_TC3)){};

	while (!TIM_GetFlagStatus(TIM3, TIM_FLAG_Update)){};
	TIM_ClearFlag(TIM3, TIM_FLAG_Update);

	/* 关闭 DMA 和 PWM */
	DMA_Cmd(DMA1_Channel3, DISABLE);
	TIM_Cmd(TIM3, DISABLE);;   
}

void ws2811_set_pixel(const uint8_t index, const uint32_t rgb)
{
	  if (index >= WS2811_LED_NUM)
		{
			return;
		}
		
	  uint8_t r = (rgb >> 16) & 0xFF;
    uint8_t g = (rgb >> 8)  & 0xFF;
    uint8_t b = (rgb)       & 0xFF;
		
    ws2811_colors[index][0] = r;
    ws2811_colors[index][1] = g;
    ws2811_colors[index][2] = b;
}

void ws2811_all_same_color(const uint32_t rgb)
{
	uint8_t r = (rgb >> 16) & 0xFF;
	uint8_t g = (rgb >> 8)  & 0xFF;
	uint8_t b = (rgb)       & 0xFF;
	for (uint8_t i = 0; i < WS2811_LED_NUM; i++)
	{
		ws2811_colors[i][0] = r;
		ws2811_colors[i][1] = g;
		ws2811_colors[i][2] = b;
	}
}

void ws2811_twinkle(const uint8_t start_index, const uint8_t end_index, const uint32_t rgb)
{
	  if ((start_index > end_index) || (end_index > WS2811_LED_NUM))
	  {
		  return;
	  }
	
	  memset(ws2811_colors, 0, sizeof(ws2811_colors));
	
	  static uint8_t state = 0;
  
	  state = !state;
	
	  uint8_t r = (rgb >> 16) & 0xFF;
    uint8_t g = (rgb >> 8)  & 0xFF;
    uint8_t b = (rgb)       & 0xFF;
	
	  for (uint8_t i = start_index; i <= end_index; ++i)
	  {
		  if (state)
		  {
			  ws2811_colors[i][0] = r;
		    ws2811_colors[i][1] = g;
		    ws2811_colors[i][2] = b;
		  }
		  else
		  {
			  ws2811_colors[i][0] = 0;
		    ws2811_colors[i][1] = 0;
		    ws2811_colors[i][2] = 0;
		  }

	  }
}

void ws2811_fade(const uint8_t start_index, const uint8_t end_index, const uint32_t rgb)
{
    if ((start_index > end_index) || (end_index > WS2811_LED_NUM))
	  {
		  return;
	  }
	
    uint8_t r = (rgb >> 16) & 0xFF;
    uint8_t g = (rgb >> 8)  & 0xFF;
    uint8_t b = (rgb)       & 0xFF;
	 
	  static float t = 0.0f;
	  float brightness = 0.5f * (1.0f + sinf(t));
    if (brightness < 0.0f)
	  {
		  brightness = 0.0f;
	  }		 
    if (brightness > 1.0f)
	  {
		  brightness = 1.0f;
	  }
  
    memset(ws2811_colors, 0, sizeof(ws2811_colors));
	
    uint8_t r_out = (uint8_t)(r * brightness);
    uint8_t g_out = (uint8_t)(g * brightness);
    uint8_t b_out = (uint8_t)(b * brightness);
	 
	  for (uint16_t i = start_index; i <= end_index; ++i)
    {
      ws2811_colors[i][0] = r_out;
      ws2811_colors[i][1] = g_out;
      ws2811_colors[i][2] = b_out;
    }
	
    t += 0.08f; // change this value if want to change the speed of breath
    if (t > 6.28f)
	  {
		  t = 0.0f;
	  }   
}

void ws2811_ring(const uint8_t start_index, const uint8_t end_index, \
                 const uint8_t dir, const uint32_t rgb)
{
	  if ((start_index > end_index) || (end_index > WS2811_LED_NUM) ||
			  ((dir != WS2811_RING_DIR_S_TO_B) && (dir != WS2811_RING_DIR_B_TO_S)))
	  {
		  return;
	  }
	
    uint8_t r = (rgb >> 16) & 0xFF;
    uint8_t g = (rgb >> 8)  & 0xFF;
    uint8_t b = (rgb)       & 0xFF;
		
		static uint16_t cur_index    = 0;
		
		if ((cur_index < start_index) || (cur_index > end_index))
		{
			cur_index = (dir == WS2811_RING_DIR_S_TO_B) ? start_index : end_index;
		}
		
		//memset(&ws2811_colors[start_index][0], 0, (end_index - start_index + 1) * 3);
		memset(ws2811_colors, 0, sizeof(ws2811_colors));
		
		ws2811_colors[cur_index][0] = r;
    ws2811_colors[cur_index][1] = g;
    ws2811_colors[cur_index][2] = b;
		
		if (dir == WS2811_RING_DIR_S_TO_B)
    {
      cur_index = (cur_index >= end_index) ? start_index : (cur_index + 1);
    }
    else
    {
      cur_index = (cur_index <= start_index) ? end_index : (cur_index - 1);
    }
}


#if ws2812_spi_dma
/********************************** Variables ********************************/
RGB_Color  rgb_color;


/********************************** Functions ********************************/
RGB_Color* get_rgb_p(void)
{
	return &rgb_color;
}

void bsp_spi_init(void)
{
    spi_init();

    spi_spitx_config(*rgb_color.ws2812_data_buffer, WS2812_LED_BIT);

    ws2812_AllShutOff();
}

//将三原色单独数据合并为24位数据
uint32_t ws281x_color(uint8_t red, uint8_t green, uint8_t blue)
{
	return green << 16 | red << 8 | blue;
}

/**
 * @Description  	WS2812 设置第n个灯珠的颜色
* @Param     n:第几个灯珠   red:0-255   green:0-255    blue:0-255 	   eg:yellow:255 255 0
 * @Return    	  
*/
//设定第n个灯珠的颜色
void ws281x_setPixelRGB(uint16_t n ,uint8_t red, uint8_t green, uint8_t blue)
{
	uint8_t i;

	if(n < WS2812_LED_NUM)
	{
		for(i = 0; i < 24; ++i)
		{
			rgb_color.ws2812_data_buffer[n][i] = (((ws281x_color(red,green,blue) << i) & 0X800000) ? SIG_1 : SIG_0);
		}
	}
	ws2812_Send_Data(WS2812_LED_BIT);
}

/**
 * @Description  	WS2812 设置灯珠颜色（固定的）
* @Param       		 n:第几个灯珠   color:哪种颜色（0-7）
 * @Return    	  
*/
void set_pixel_rgb(uint16_t n,u8 color)
{
	switch(color)
	{
		case Red: 
			ws281x_setPixelRGB(n,255,0,0);
			break;
		case Green: 
			ws281x_setPixelRGB(n,0,255,0);
			break;
		case Blue: 
			ws281x_setPixelRGB(n,0,0,255);
			break;
		case Yellow: 
			ws281x_setPixelRGB(n,255,255,0);
			break;
		case Purple: 
			ws281x_setPixelRGB(n,255,0,255);
			break;
		case Orange: 
			ws281x_setPixelRGB(n,255,125,0);
			break;
		case Indigo: 
			ws281x_setPixelRGB(n,0,255,255);
			break;
		case White:
			ws281x_setPixelRGB(n,255,255,255);
			break;
	}
}


/**
 * @Description  	WS2812关闭所有灯光		1. 发送WS2812_LED_NUM * 24位的 0 码
																
 * @Param     	  {void}
 * @Return    	  {void}
*/
void ws2812_AllShutOff(void)
{
    uint16_t i;
    uint8_t j;

    for(i = 0; i < WS2812_LED_NUM; i++)
    {
        for(j = 0; j < 24; j++)
        {
            rgb_color.ws2812_data_buffer[i][j] = SIG_0;
        }
    }
    ws2812_Send_Data(WS2812_LED_BIT);
}

/**
 * @Description  	点亮所有灯
* @Param     	 NONE
 * @Return    	NONE  
*/
void ws2812_AllOpen(uint8_t red ,uint8_t green ,uint8_t blue)
{
	uint16_t i,j;
  
	for(j = 0;j<WS2812_LED_NUM;j++)
	{
		for(i = 0; i < 24; ++i)
		{
			rgb_color.ws2812_data_buffer[j][i] = (((ws281x_color(red,green,blue) << i) & 0X800000) ? SIG_1 : SIG_0);
		}
	}
	ws2812_Send_Data(WS2812_LED_BIT);
}
#endif

