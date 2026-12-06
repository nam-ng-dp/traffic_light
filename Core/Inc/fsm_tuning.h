#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include "global.h"

/**
 * @brief Validate traffic light durations (all in 1..99s and R == A + G).
 */
int is_valid_traffic_timing(int r, int a, int g);

/**
 * @brief Enter Duration-Tuning mode and load current timings into pending buffer.
 */
void fsm_tuning_init(void);

/**
 * @brief Run Duration-Tuning mode state machine.
 */
void fsm_tuning(void);

#endif /* INC_FSM_TUNING_H_ */
