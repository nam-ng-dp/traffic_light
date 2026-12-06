#include "fsm_tuning.h"
#include "fsm_automatic.h"
#include "scheduler.h"
#include "traffic_light.h"
#include "lcd.h"
#include "software_timer.h"
#include "button.h"
#include <stdio.h>

static int pending_red = 5;
static int pending_amber = 2;
static int pending_green = 3;

static void increaseTempTime(void) {
	temp_time = (temp_time >= 99) ? 1 : (temp_time + 1);
}

static void decreaseTempTime(void) {
	temp_time = (temp_time <= 1) ? 99 : (temp_time - 1);
}

static unsigned char is_tuning_save_pressed(void) {
	return (unsigned char)(isButtonPressed(3) | isButtonPressed(4));
}

int is_valid_traffic_timing(int r, int a, int g) {
	if (r < 1 || r > 99 || a < 1 || a > 99 || g < 1 || g > 99) {
		return 0;
	}
	return (r == (a + g)) ? 1 : 0;
}

void fsm_tuning_init(void) {
	led_alert_set(0u);
	pending_red = red_time;
	pending_amber = amber_time;
	pending_green = green_time;
	temp_time = pending_red;

	status = STATUS_SET_RED;
	turnOffAllTrafficLights();
	toggleRed();
	setTimer(1, 250);
	lcd_update_setting(STATUS_SET_RED, temp_time);
}

void fsm_tuning(void) {
	switch (status) {
	case STATUS_SET_RED:
		if (isButtonPressed(0)) {
			status = STATUS_SET_AMBER;
			temp_time = pending_amber;
			turnOffAllTrafficLights();
			toggleAmber();
			setTimer(1, 250);
			lcd_update_setting(STATUS_SET_AMBER, temp_time);
			break;
		}
		if (isButtonPressed(1)) {
			increaseTempTime();
			lcd_update_setting(STATUS_SET_RED, temp_time);
			break;
		}
		if (isButtonPressed(2)) {
			decreaseTempTime();
			lcd_update_setting(STATUS_SET_RED, temp_time);
			break;
		}
		if (is_tuning_save_pressed()) {
			pending_red = temp_time;
			lcd_update_setting(STATUS_SET_RED, temp_time);
			break;
		}
		if (timer_flag[1] == 1) {
			setTimer(1, 250);
			toggleRed();
			break;
		}
		break;

	case STATUS_SET_AMBER:
		if (isButtonPressed(0)) {
			status = STATUS_SET_GREEN;
			temp_time = pending_green;
			turnOffAllTrafficLights();
			toggleGreen();
			setTimer(1, 250);
			lcd_update_setting(STATUS_SET_GREEN, temp_time);
			break;
		}
		if (isButtonPressed(1)) {
			increaseTempTime();
			lcd_update_setting(STATUS_SET_AMBER, temp_time);
			break;
		}
		if (isButtonPressed(2)) {
			decreaseTempTime();
			lcd_update_setting(STATUS_SET_AMBER, temp_time);
			break;
		}
		if (is_tuning_save_pressed()) {
			pending_amber = temp_time;
			lcd_update_setting(STATUS_SET_AMBER, temp_time);
			break;
		}
		if (timer_flag[1] == 1) {
			setTimer(1, 250);
			toggleAmber();
			break;
		}
		break;

	case STATUS_SET_GREEN:
		if (isButtonPressed(0)) {
			turnOffAllTrafficLights();
			if (is_valid_traffic_timing(pending_red, pending_amber, pending_green)) {
				char msg[32];
				red_time = pending_red;
				amber_time = pending_amber;
				green_time = pending_green;
				led_alert_set(0u);
				fsm_automatic_init();
				snprintf(msg, sizeof(msg), "R:%02d G:%02d A:%02d  ",
				         red_time, green_time, amber_time);
				lcd_show_notice("CONFIG SAVED!   ", msg);
			} else {
				led_alert_set(1u);
				fsm_automatic_init();
				lcd_show_notice("INVALID: R!=G+A ", "KEEP OLD CONFIG ");
			}
			SCH_Add_Task(lcd_clear_boot_msg, 1500, 0);
			break;
		}
		if (isButtonPressed(1)) {
			increaseTempTime();
			lcd_update_setting(STATUS_SET_GREEN, temp_time);
			break;
		}
		if (isButtonPressed(2)) {
			decreaseTempTime();
			lcd_update_setting(STATUS_SET_GREEN, temp_time);
			break;
		}
		if (is_tuning_save_pressed()) {
			pending_green = temp_time;
			lcd_update_setting(STATUS_SET_GREEN, temp_time);
			break;
		}
		if (timer_flag[1] == 1) {
			setTimer(1, 250);
			toggleGreen();
			break;
		}
		break;

	default:
		break;
	}
}
