#include "main.h"
#include "Pushbutton.h"
#include "stdbool.h"

BUTTON_GPIO_STATE previous_button_gpio_state = 0;
BUTTON_STATE_ENUM button_state = 0;

void HandlePushbutton()
{
	HAL_Delay(5);
	bool current_button_gpio_state = HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_SET;

	if (previous_button_gpio_state == BUTTON_GPIO_LOW && current_button_gpio_state == BUTTON_GPIO_HIGH) {
		button_state = BUTTON_STATE_RISING_EDGE;
	} else if (previous_button_gpio_state == BUTTON_GPIO_HIGH && current_button_gpio_state == BUTTON_GPIO_LOW) {
		button_state = BUTTON_STATE_FALLING_EDGE;
	} else if (previous_button_gpio_state == BUTTON_GPIO_HIGH && current_button_gpio_state == BUTTON_GPIO_HIGH) {
		button_state = BUTTON_STATE_HELD;
	} else if (previous_button_gpio_state == BUTTON_GPIO_LOW && current_button_gpio_state == BUTTON_GPIO_LOW) {
		button_state = BUTTON_STATE_RELEASED;
	}

	previous_button_gpio_state = current_button_gpio_state;
}

void DebugPushbuttonStates()
{
	HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin | LD4_Pin | LD5_Pin | LD6_Pin, GPIO_PIN_RESET);

	if (button_state == BUTTON_STATE_RISING_EDGE)
		HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
	else if (button_state == BUTTON_STATE_FALLING_EDGE)
		HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, GPIO_PIN_SET);
	else if (button_state == BUTTON_STATE_HELD)
		HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin, GPIO_PIN_SET);
	else if (button_state == BUTTON_STATE_RELEASED)
		HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin, GPIO_PIN_SET);
}
