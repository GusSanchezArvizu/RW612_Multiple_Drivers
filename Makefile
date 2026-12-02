CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined
INCLUDES = -Isource/drivers/pmod_led -Itests/unity -Itests/mocks
SRCS = source/drivers/pmod_led/pmod_led.c tests/mocks/mock_hal_gpio.c tests/unity/unity.c tests/test_pmod_leds.c

.PHONY: test clean

test:
	$(CC) $(CFLAGS) $(INCLUDES) $(SRCS) -o tests/run_tests
	./tests/run_tests

clean:
	rm -f tests/run_tests tests/*.exe
