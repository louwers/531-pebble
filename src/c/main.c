#include <pebble.h>

#include "windows/training_window.h"


int main(void) {
  Window *window = training_window_create();
  const bool animated = true;
  window_stack_push(window, animated);

  APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p", window);

  app_event_loop();
}
