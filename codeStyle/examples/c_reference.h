#ifndef C_REFERENCE_H
#define C_REFERENCE_H

#include <stddef.h>
#include <stdint.h>

#define MAX_SAMPLE_COUNT 16
#define CHANNEL_MASK     0x0FU
#define BIT_MASK(bit)    (1U << (bit))

typedef struct{
    uint8_t channel;
    uint32_t sample_time;
}adc_channel_t;

typedef enum{
    DEVICE_STATE_IDLE,
    DEVICE_STATE_RUNNING,
    DEVICE_STATE_ERROR
}DEVICE_STATE;

void reset_samples(void);
int read_samples(const adc_channel_t *channel, uint16_t *buffer, size_t buffer_size);
DEVICE_STATE get_device_state(void);

#endif /* C_REFERENCE_H */
