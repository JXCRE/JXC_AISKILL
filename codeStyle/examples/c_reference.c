#include "c_reference.h"

#include <stddef.h>
#include <stdint.h>

static int g_sample_count = 0;
static DEVICE_STATE g_device_state = DEVICE_STATE_IDLE;
static const uint16_t max_sample_value = 4095;

//----------------------------------------------------------------------------------------------------采样数据管理
void reset_samples(void)
{
    g_sample_count = 0;
    g_device_state = DEVICE_STATE_IDLE;
}

int read_samples(const adc_channel_t *channel, uint16_t *buffer, size_t buffer_size)
{
    if(channel == NULL || buffer == NULL){
        g_device_state = DEVICE_STATE_ERROR;
        return -1;
    }else if(buffer_size == 0){
        return 0;
    }else{
        g_device_state = DEVICE_STATE_RUNNING;
    }

    size_t sample_count = buffer_size;
    if(sample_count > MAX_SAMPLE_COUNT){
        sample_count = MAX_SAMPLE_COUNT;
    }

    int first_value = channel->channel, step_value = 1;
    for(size_t i=0; i<sample_count; i++){
        buffer[i] = (uint16_t)((first_value + i * step_value) & max_sample_value);
    }

    size_t remaining_count = sample_count;
    while(remaining_count > 0)
    {
        remaining_count--;
        g_sample_count += 1;
    }

    g_device_state = DEVICE_STATE_IDLE;
    return g_sample_count;
}

//----------------------------------------------------------------------------------------------------设备状态查询
DEVICE_STATE get_device_state(void)
{
    switch(g_device_state){
        case DEVICE_STATE_IDLE:
            return DEVICE_STATE_IDLE;
        case DEVICE_STATE_RUNNING:
            return DEVICE_STATE_RUNNING;
        default:
            return DEVICE_STATE_ERROR;
    }
}
