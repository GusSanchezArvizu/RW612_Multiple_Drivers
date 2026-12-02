#include "unity.h"
#include "pmod_led.h"
#include "mock_hal_gpio.h"

static pmod_led_t dev;
static pmod_led_hal_t mock_hal;

/* Se ejecuta automáticamente ANTES de cada prueba */
void setUp(void)
{
    Mock_HAL_Reset();
    mock_hal.gpio_write = Mock_HAL_WritePmodLed;
    PMOD_LED_Init(&dev, &mock_hal, false);
    Mock_HAL_Reset(); /* Limpia las 8 llamadas iniciales de Init */
}

void tearDown(void) { }

void test_Init_ShouldRejectNullPointers(void)
{
    pmod_led_t uninit_dev;
    TEST_ASSERT_EQUAL(PMOD_LED_ERR_NULL_PTR, PMOD_LED_Init(NULL, &mock_hal, false));
    TEST_ASSERT_EQUAL(PMOD_LED_ERR_NULL_PTR, PMOD_LED_Init(&uninit_dev, NULL, false));
}

void test_WriteMask_ShouldSetHardwarePinsAndShadowRegister(void)
{
    pmod_led_status_t status = PMOD_LED_WriteMask(&dev, 0b10100101);

    TEST_ASSERT_EQUAL(PMOD_LED_OK, status);
    TEST_ASSERT_EQUAL_UINT8(0b10100101, Mock_HAL_GetCapturedPinsMask());
    TEST_ASSERT_EQUAL_UINT8(0b10100101, dev.current_mask);
    TEST_ASSERT_EQUAL_UINT32(8U, Mock_HAL_GetCallCount());
}

void test_WriteMask_ActiveLow_ShouldInvertPhysicalLevelsOnly(void)
{
    PMOD_LED_Init(&dev, &mock_hal, true); /* Polaridad invertida */

    PMOD_LED_WriteMask(&dev, 0b00001111);

    /* El hardware recibe niveles invertidos, pero current_mask conserva el estado lógico */
    TEST_ASSERT_EQUAL_UINT8(0b11110000, Mock_HAL_GetCapturedPinsMask());
    TEST_ASSERT_EQUAL_UINT8(0b00001111, dev.current_mask);
}

void test_WriteMask_PartialHalFailure_ShouldKeepShadowRegisterConsistent(void)
{
    PMOD_LED_WriteMask(&dev, 0x00U);
    Mock_HAL_Reset();

    /* Simulamos fallo eléctrico al intentar escribir el canal 2 */
    Mock_HAL_InjectFailureOnChannel(2);

    pmod_led_status_t status = PMOD_LED_WriteMask(&dev, 0xFFU);

    TEST_ASSERT_EQUAL(PMOD_LED_ERR_HAL_FAILURE, status);
    /* Solo los canales 0 y 1 alcanzaron a encender antes del fallo en el 2 */
    TEST_ASSERT_EQUAL_UINT8(0b00000011, Mock_HAL_GetCapturedPinsMask());
    TEST_ASSERT_EQUAL_UINT8(0b00000011, dev.current_mask);
}

void test_SetAndToggleSingle_ShouldEnforceChannelBounds(void)
{
    TEST_ASSERT_EQUAL(PMOD_LED_ERR_INVALID_CHANNEL, PMOD_LED_SetSingle(&dev, 8, true));
    TEST_ASSERT_EQUAL(PMOD_LED_ERR_INVALID_CHANNEL, PMOD_LED_ToggleSingle(&dev, 8));

    TEST_ASSERT_EQUAL(PMOD_LED_OK, PMOD_LED_SetSingle(&dev, 3, true));
    TEST_ASSERT_EQUAL_UINT8(0b00001000, dev.current_mask);

    TEST_ASSERT_EQUAL(PMOD_LED_OK, PMOD_LED_ToggleSingle(&dev, 3));
    TEST_ASSERT_EQUAL_UINT8(0b00000000, dev.current_mask);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_Init_ShouldRejectNullPointers);
    RUN_TEST(test_WriteMask_ShouldSetHardwarePinsAndShadowRegister);
    RUN_TEST(test_WriteMask_ActiveLow_ShouldInvertPhysicalLevelsOnly);
    RUN_TEST(test_WriteMask_PartialHalFailure_ShouldKeepShadowRegisterConsistent);
    RUN_TEST(test_SetAndToggleSingle_ShouldEnforceChannelBounds);
    return UNITY_END();
}
