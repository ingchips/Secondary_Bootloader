#include "app_mode.h"


app_mode_observer_t mode_obs ={
    .current_mode = APP_MODE_INVALID,
    .expect_mode = APP_MODE_INVALID,
};

uint8_t app_mode_get(void)
{
	return mode_obs.current_mode;
}

void app_mode_switch(uint8_t mode)
{
	if(mode_obs.current_mode == mode_obs.expect_mode)
	{
		return;
	}
	
	
	mode_obs.expect_mode = mode;
	
}

void app_mode_init()
{
	
}