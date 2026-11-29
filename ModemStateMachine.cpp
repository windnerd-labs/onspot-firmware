#include "ModemStateMachine.h"
#include <string.h>

void ModemStateMachine::waitFixed(Modem_steps next_step, uint16_t time_to_wait) {
  expected_response = nullptr;
  expected_response_received = false;
  error_received = false;
  wait_mode = WAIT_TIMED;
  last_step_time = millis();
  timeout_ms = time_to_wait;
  current_step = next_step;
}

void ModemStateMachine::waitForResponse(const char* expected,
                                        uint16_t timeout,
                                        Modem_steps success_step,
                                        Modem_steps timeout_step,
                                        Modem_steps error_step) {
  expected_response = expected;
  expected_response_received = false;
  error_received = false;
  wait_mode = WAIT_RESPONSE;
  last_step_time = millis();
  timeout_ms = timeout;
  step_when_success = success_step;
  step_when_timeout = timeout_step;
  step_when_error = error_step;
}

void ModemStateMachine::setCurrent(Modem_steps s) {
  current_step = s;
  wait_mode = WAIT_TIMED;
  last_step_time = 0;
  timeout_ms = 0;
  expected_response = nullptr;
  expected_response_received = false;
  error_received = false;
}

bool ModemStateMachine::shouldExecute() {

  if (wait_mode == WAIT_TIMED) {
    return (millis() - last_step_time) > timeout_ms;
  }

  // WAIT_RESPONSE
  if (expected_response_received) {
    setCurrent(step_when_success);
    return true;
  }

  if (error_received) {
    setCurrent(step_when_error);
    return true;
  }

  if ((millis() - last_step_time) > timeout_ms) {
    setCurrent(step_when_timeout);
    return true;
  }

  return false;
}

void ModemStateMachine::onLineReceived(const char* line) {
  if (expected_response == nullptr) return;
  if (strstr(line, expected_response)) {
    expected_response_received = true;
  } else if (strstr(line, "ERROR")) {
    error_received = true;
  }
}
