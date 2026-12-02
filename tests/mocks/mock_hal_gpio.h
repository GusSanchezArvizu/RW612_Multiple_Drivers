#ifndef MOCK_HAL_GPIO_H
#define MOCK_HAL_GPIO_H

#include <stdint.h>
#include <stdbool.h>

void Mock_HAL_Reset(void);
void Mock_HAL_InjectFailureOnChannel(int8_t channel);
uint8_t Mock_HAL_GetCapturedPinsMask(void);
uint32_t Mock_HAL_GetCallCount(void);

/* Función con la firma exacta que exige pmod_led_hal_t */
bool Mock_HAL_WritePmodLed(uint8_t channel, bool logic_level);

#endif /* MOCK_HAL_GPIO_H */
