#include "mock_hal_gpio.h"

static uint8_t captured_pins_mask = 0x00U;
static uint32_t call_count = 0U;
static int8_t fail_channel = -1; /* -1 = ningún canal falla */

void Mock_HAL_Reset(void)
{
    captured_pins_mask = 0x00U;
    call_count = 0U;
    fail_channel = -1;
}

void Mock_HAL_InjectFailureOnChannel(int8_t channel)
{
    fail_channel = channel;
}

uint8_t Mock_HAL_GetCapturedPinsMask(void)
{
    return captured_pins_mask;
}

uint32_t Mock_HAL_GetCallCount(void)
{
    return call_count;
}

bool Mock_HAL_WritePmodLed(uint8_t channel, bool logic_level)
{
    call_count++;

    if ((int8_t)channel == fail_channel) {
        return false; /* Simula fallo de hardware en este canal */
    }

    if (logic_level) {
        captured_pins_mask |= (uint8_t)(1U << channel);
    } else {
        captured_pins_mask &= (uint8_t)~(1U << channel);
    }

    return true;
}
