#ifndef MODEM_STEPS_H
#define MODEM_STEPS_H

// SET_APN is always part of the enum (regardless of #ifdef APN) so the
// underlying values stay consistent across translation units.
enum Modem_steps {
  STARTING = 0,
  START_FROM_OFF,
  SET_APN,
  START_FROM_ON,
  ENABLE_TIME,
  REQUEST_FW_VERSION,
  REQUEST_TIME,
  REQUEST_RSSI,
  REQUEST_CPSI,
  CHECK_SESSION,  // reuse the HTTP session left open by the previous cycle
  INIT,
  INIT_RETRY_DELAY,  // pause before retrying a HTTPINIT that returned ERROR
  INIT_RETRY,
  SET_URL,
  SET_HEADERS,
  SET_APPLICATION_TYPE,
  SET_DATA,
  POST,
  TERMINATE_HTTP,  // after a failure, so the next cycle starts on a fresh session
  ON_SUCCESS,
  ON_FAILED,
  READ_REPLY,   // fetch the running-mode frame from the HTTP body
  APPLY_REPLY,
  GO_SLEEP,
  GO_HIBERNATE,  // modem off, then HIBERNATE
  HIBERNATE,     // waits for the modem to be off, then hibernates until reset
  SLEEP,
  OFF
};

#endif
