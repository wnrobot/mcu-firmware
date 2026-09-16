#include "bsp_ultrasonic_driver.h"

// TODO: 1.add high & low limit 2.move function ultrasonic_rec(void) to it
extern void modbus_ultrasonic_sendbuf(uint8_t *str, uint8_t len);
extern uint8_t ultrasonic_rxbuff[ULTRASONIC_RXBUFFER_SIZE];
extern uint8_t ultrasonic_rx_index, ultrasonic_rec_over;

ultrasonic_info_s f_ultrasonic = {.ID = F_ID};
ultrasonic_info_s b_ultrasonic = {.ID = B_ID};
ultrasonic_info_s l_ultrasonic = {.ID = L_ID};
ultrasonic_info_s r_ultrasonic = {.ID = R_ID};

/*crc calculate*/
static uint16_t crc16_modbus(uint8_t *data, uint8_t len)
{
	
  uint16_t crc = 0xFFFF;
	
  for(int i = 0; i < len; i++)
	{
		
    crc ^= data[i];
		
    for (int j = 0; j < 8; j++)
		{
			
      if (crc & 0x0001)
			{
				
        crc = (crc >> 1) ^ 0xA001;
				
      }
			else 
			{
				
        crc >>= 1;
				
      }
			
     }
		
    }
	
    return crc;
		
}

void modbus_send(uint8_t id, uint8_t cmd, uint16_t reg_addr, uint16_t num_or_data)
{
	
	uint8_t data[8];
	uint16_t crc;
	
	data[0] = id;
	data[1] = cmd;
	data[2] = reg_addr >> 8;
	data[3] = reg_addr & 0xFF;
	data[4] = num_or_data >> 8;
	data[5] = num_or_data & 0xFF;
	
	crc = crc16_modbus(data, 6);
	
	data[6] = crc & 0xFF;
	data[7] =	crc >> 8;
	
	modbus_ultrasonic_sendbuf(data, 8);
	
}

/*process the data*/
void ultrasonic_rec(void)
{
	
	if(ultrasonic_rec_over == 1)
	{
		
		uint16_t crc = crc16_modbus(ultrasonic_rxbuff, 5);
		//uint16_t temp = COMBINE_HEX(ultrasonic_rxbuff[6], ultrasonic_rxbuff[5]);
		
		if((crc == COMBINE_HEX(ultrasonic_rxbuff[6], ultrasonic_rxbuff[5])) \
			&& (ultrasonic_rxbuff[1] == 0x03) && (ultrasonic_rxbuff[2] == 0x02))
		{
			switch(ultrasonic_rxbuff[0])
			{
				
				case F_ID:
					f_ultrasonic.raw_data = COMBINE_HEX(ultrasonic_rxbuff[3], ultrasonic_rxbuff[4]);	//stop point set to 0xFA
				  f_ultrasonic.islimit = (f_ultrasonic.raw_data <= STOP_DISTANCE_LOW) ? 1 : 0;
				  break;
		
		    case B_ID:
					b_ultrasonic.raw_data = COMBINE_HEX(ultrasonic_rxbuff[3], ultrasonic_rxbuff[4]);
				  b_ultrasonic.islimit = (b_ultrasonic.raw_data <= STOP_DISTANCE_LOW) ? 1 : 0;
			    break;
		 
        case L_ID:
					l_ultrasonic.raw_data = COMBINE_HEX(ultrasonic_rxbuff[3], ultrasonic_rxbuff[4]);
				  l_ultrasonic.islimit = (l_ultrasonic.raw_data <= STOP_DISTANCE_LOW) ? 1 : 0;
			    break;
		
		    case R_ID:
					r_ultrasonic.raw_data = COMBINE_HEX(ultrasonic_rxbuff[3], ultrasonic_rxbuff[4]);
				  r_ultrasonic.islimit = (r_ultrasonic.raw_data <= STOP_DISTANCE_LOW) ? 1 : 0;
			    break;
		
		    default:
					
			    break;
				
			}
			
		}

	}
	
	ultrasonic_rec_over = 0;

}

/*modify the id, auto save after modify*/
void id_modify(uint8_t now_id, uint8_t target_id)
{
	modbus_send(now_id, CMD_WRITE, SLAVE_ADDR, target_id);
}

/*get raw data*/
//uint8_t tid = 1;
void get_processed_data(void)	
{
	
	static uint8_t count = 1;
	if(count > 4)
	{
		count = 1;
	}
	
	modbus_send(count, CMD_READ, RAW_DISTANCE, 0x0001);
	
	//ultrasonic_rec();
	count++;
	
//	for(uint8_t i = 1; i < 5; i++)
//	{
//		modbus_send(i, CMD_READ, RAW_DISTANCE, 0x0001);
//		ultrasonic_rec();
//	}
//	


	//modbus_send(tid, CMD_READ, RAW_DISTANCE, 0x0001);
	//id_modify(1, 2);
}
