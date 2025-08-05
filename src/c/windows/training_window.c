#include "training_window.h"

#include "../training.h"
#include "../util.h"
#include "src/resource_ids.auto.h"

#include <math.h>
#include <stdio.h>

typedef enum StateTag {
  SELECTED_EXERCISE,
  SELECTED_WEEK,
  SELECTED_ONE_REP_MAX,
  SELECTED_SET,
  CHANGING_WEIGHT
} StateTag;

typedef enum Exercise {
  SQUAT,
  BENCH_PRESS,
  DEADLIFT,
  OVERHEAD_PRESS,
  N_EXERCISES
} Exercise;

typedef enum PersistIntKey {
  PERSIST_KEY_WEEK = 100,
  PERSIST_KEY_EXERCISE
} PersistIntKey;

int persist_int_defaults[] = {
  0, // PERSIST_KEY_WEEK
  SQUAT  // PERSIST_KEY_EXERCISE
};

typedef struct State {
  StateTag tag;
  Exercise exercise;
  int week;
  int selected_set;
} State;

char *exercise_name[4] = {
  "Squat",
  "Bench Press",
  "Deadlift",
  "Press"
};

typedef struct UserData {
  GBitmap *bitmap;
  BitmapLayer *bitmap_layer;
  GRect bounds;
  TextLayer *one_rep_max_text_layer;
  ActionBarLayer *one_rep_max_action_bar_layer;
  TextLayer *title_text_layer;
  TextLayer *week_text_layer;
  TextLayer *training_text_layers[3];
  int one_rep_max;
  char one_rep_max_repr[20];
  State state;

  GBitmap *up_icon;
  GBitmap *down_icon;
  GBitmap *select_icon;
} UserData;

#ifdef PBL_COLOR
#define SELECTED_TEXT_COLOR GColorBlack
#else
#define SELECTED_TEXT_COLOR GColorWhite
#endif

#ifdef PBL_COLOR
#define SELECTED_BG_COLOR GColorFromHEX(0xFFAA00)
#else
#define SELECTED_BG_COLOR GColorBlack
#endif

#define NOT_SELECTED_TEXT_COLOR GColorBlack
#define NOT_SELECTED_BG_COLOR GColorWhite

void training_window_title_layer(UserData *user_data) {
  int width = user_data->bounds.size.w - 25;
  if (!user_data->title_text_layer) {
    user_data->title_text_layer = text_layer_create(GRect(50, 0, width, 20));
  }
  TextLayer *title_text_layer = user_data->title_text_layer;
  text_layer_set_text(title_text_layer, exercise_name[user_data->state.exercise]);
  text_layer_set_text_alignment(title_text_layer, GTextAlignmentLeft);
  bool selected = user_data->state.tag == SELECTED_EXERCISE;
  text_layer_set_text_color(title_text_layer, selected ? SELECTED_TEXT_COLOR : NOT_SELECTED_TEXT_COLOR);
  text_layer_set_background_color(title_text_layer, selected ? SELECTED_BG_COLOR : NOT_SELECTED_BG_COLOR);
}

static char *week_repr = "W1";

void training_window_week_layer(UserData *user_data) {
  if (!user_data->week_text_layer) {
    user_data->week_text_layer = text_layer_create(GRect(user_data->bounds.size.w - 20, 0, 20, 20));
  }
  TextLayer *week_text_layer = user_data->week_text_layer;
  snprintf(week_repr, 10, "W%d", user_data->state.week + 1);
  text_layer_set_text(week_text_layer, week_repr);
  text_layer_set_text_alignment(week_text_layer, GTextAlignmentRight);
  bool selected = user_data->state.tag == SELECTED_WEEK;
  text_layer_set_text_color(week_text_layer, selected ? SELECTED_TEXT_COLOR : NOT_SELECTED_TEXT_COLOR);
  text_layer_set_background_color(week_text_layer, selected ? SELECTED_BG_COLOR : NOT_SELECTED_BG_COLOR);
}

void init_one_rep_max_text_layer(UserData *user_data) {
  int width = user_data->bounds.size.w - 55 - ACTION_BAR_WIDTH;
  GRect frame = GRect(56, 21, width, 35);
  if (!user_data->one_rep_max_text_layer) {
    user_data->one_rep_max_text_layer = text_layer_create(frame);
    text_layer_set_text_alignment(user_data->one_rep_max_text_layer, GTextAlignmentLeft);
  }

  if (!user_data->one_rep_max_action_bar_layer) {
    user_data->one_rep_max_action_bar_layer = action_bar_layer_create();
    user_data->up_icon = gbitmap_create_with_resource(RESOURCE_ID_ACTION_BAR_ICON_UP);
    user_data->down_icon = gbitmap_create_with_resource(RESOURCE_ID_ACTION_BAR_ICON_DOWN);
    user_data->select_icon = gbitmap_create_with_resource(RESOURCE_ID_ACTION_BAR_ICON_CHECK2);

    action_bar_layer_set_icon_animated(user_data->one_rep_max_action_bar_layer, BUTTON_ID_UP, user_data->up_icon, true);
    action_bar_layer_set_icon_animated(user_data->one_rep_max_action_bar_layer, BUTTON_ID_SELECT, user_data->select_icon, true);
    action_bar_layer_set_icon_animated(user_data->one_rep_max_action_bar_layer, BUTTON_ID_DOWN, user_data->down_icon, true);
  }

  layer_set_hidden(action_bar_layer_get_layer(user_data->one_rep_max_action_bar_layer), user_data->state.tag != CHANGING_WEIGHT);

  bool selected = user_data->state.tag == SELECTED_ONE_REP_MAX || user_data->state.tag == CHANGING_WEIGHT;
  text_layer_set_text_color(user_data->one_rep_max_text_layer, selected ? SELECTED_TEXT_COLOR : NOT_SELECTED_TEXT_COLOR);
  text_layer_set_background_color(user_data->one_rep_max_text_layer, selected ? SELECTED_BG_COLOR : NOT_SELECTED_BG_COLOR);

  format_float(user_data->one_rep_max_repr, 20, "1RM\n%d.%01d kg", user_data->one_rep_max / 1000.0);
  text_layer_set_text(user_data->one_rep_max_text_layer, user_data->one_rep_max_repr);
}

void training_window_training_text_layers(UserData *user_data) {
  training_window_title_layer(user_data);
  training_window_week_layer(user_data);

  init_one_rep_max_text_layer(user_data);
  init_training_day(user_data->state.week, user_data->one_rep_max);

  int y = 56;

  for (int set = 0; set != 3; ++set) {
    TrainingSet *set_data = get_training_set(set);
    if (set_data == NULL) break;
    GRect bounds = user_data->bounds;
    if (user_data->training_text_layers[set] == NULL) user_data->training_text_layers[set] = text_layer_create(GRect(0, y, 50, bounds.size.w));
    TextLayer *text_layer = user_data->training_text_layers[set];

    text_layer_set_text(text_layer, set_data->str_repr);
    GSize content_size = text_layer_get_content_size(text_layer);
    y += content_size.h;
    text_layer_set_size(text_layer, GSize(bounds.size.w, content_size.h + 1));
    text_layer_set_text_alignment(text_layer, GTextAlignmentLeft);
    bool selected = user_data->state.tag == SELECTED_SET && user_data->state.selected_set == set;
    text_layer_set_text_color(text_layer, selected ? SELECTED_TEXT_COLOR : NOT_SELECTED_TEXT_COLOR);
    text_layer_set_background_color(text_layer, selected ? SELECTED_BG_COLOR : NOT_SELECTED_BG_COLOR);
  }
}

uint32_t get_exercise_resource_id(Exercise exercise) {
  switch (exercise) {
    case DEADLIFT: return RESOURCE_ID_DEADLIFT_IMAGE;
    case BENCH_PRESS: return RESOURCE_ID_BENCHPRESS_IMAGE;
    case SQUAT: return RESOURCE_ID_SQUAT_IMAGE;
    case OVERHEAD_PRESS: return RESOURCE_ID_PRESS_IMAGE;
    default: return RESOURCE_ID_DEADLIFT_IMAGE;
  }
}

void load_exercise_image(UserData *user_data) {
  GBitmap *old_bitmap = user_data->bitmap;

  uint32_t resource_id = get_exercise_resource_id(user_data->state.exercise);
  user_data->bitmap = gbitmap_create_with_resource(resource_id);
  bitmap_layer_set_bitmap(user_data->bitmap_layer, user_data->bitmap);
  
  if (old_bitmap) {
    gbitmap_destroy(old_bitmap);
  }
}

int first_set_index = 3;

int current_element_index(UserData *user_data) {
  if (user_data->state.tag == SELECTED_EXERCISE) {
    return 0;
  }

  if (user_data->state.tag == SELECTED_WEEK) {
    return 1;
  }

  if (user_data->state.tag == SELECTED_ONE_REP_MAX) {
    return 2;
  }


  if (user_data->state.tag == SELECTED_SET) {
    return user_data->state.selected_set + first_set_index;
  }

  return -1;
}

void select_element_with_index(UserData *user_data, int curr_index, int index_change) {
  int total_sets = 3;
  int total_elements = first_set_index + total_sets;
  int new_index = positive_mod(curr_index + index_change, total_elements);
  if (new_index == 0) {
    user_data->state.tag = SELECTED_EXERCISE;
  } else if (new_index == 1) {
    user_data->state.tag = SELECTED_WEEK;
  } else if (new_index == 2) {
    user_data->state.tag = SELECTED_ONE_REP_MAX;
  } else {
    user_data->state.tag = SELECTED_SET;
    user_data->state.selected_set = new_index - first_set_index;
  }
}

void direction_click_handler(ClickRecognizerRef recognizer, void *context, float weight_increment, int index_change) {
  UserData *user_data = window_get_user_data(context);
  switch (user_data->state.tag) {
    case CHANGING_WEIGHT:
      user_data->one_rep_max += weight_increment;
      break;
    case SELECTED_EXERCISE:
    case SELECTED_WEEK:
    case SELECTED_SET:
    case SELECTED_ONE_REP_MAX: {
      int current_index = current_element_index(user_data);
      select_element_with_index(user_data, current_index, index_change);
    }
  }
  training_window_training_text_layers(user_data);
}

static void up_click_handler(ClickRecognizerRef recognizer, void *context) {
  direction_click_handler(recognizer, context, +500, -1);
}

static void down_click_handler(ClickRecognizerRef recognizer, void *context) {
  direction_click_handler(recognizer, context, -500, +1);
}

static int one_rep_max_cache[4];

void set_one_rep_max_for_exercise(Exercise exercise, float one_rep_max) {
  persist_write_int(exercise, one_rep_max);
  one_rep_max_cache[exercise] = one_rep_max;
}

int get_one_rep_max_for_exercise(Exercise exercise) {
  if (one_rep_max_cache[exercise]) return one_rep_max_cache[exercise];
  if (persist_exists(exercise)) {
    one_rep_max_cache[exercise] = persist_read_int(exercise);
    return one_rep_max_cache[exercise];
  }
  int default_value = 100000;
  set_one_rep_max_for_exercise(exercise, default_value);
  return default_value;
}

int persist_get_int_with_default(PersistIntKey key) {
  if (persist_exists(key)) {
    return persist_read_int(key);
  }
  int default_week = 0;
  persist_write_int(key, persist_int_defaults[key]);
  return default_week;
}

static void select_click_handler(ClickRecognizerRef recognizer, void *context) {
  UserData *user_data = window_get_user_data(context);
  if (user_data->state.tag == SELECTED_ONE_REP_MAX) {
    user_data->state.tag = CHANGING_WEIGHT;
    training_window_training_text_layers(user_data);
  } else if (user_data->state.tag == CHANGING_WEIGHT) {
    user_data->state.tag = SELECTED_ONE_REP_MAX;
    set_one_rep_max_for_exercise(user_data->state.exercise, user_data->one_rep_max);
    training_window_training_text_layers(user_data);
  } else if (user_data->state.tag == SELECTED_WEEK) {
    int number_of_weeks = 4;  // TODO
    user_data->state.week = (user_data->state.week + 1) % number_of_weeks;
    persist_write_int(PERSIST_KEY_WEEK, user_data->state.week);
    training_window_training_text_layers(user_data);
  }  else if (user_data->state.tag == SELECTED_EXERCISE) {
    user_data->state.exercise = (user_data->state.exercise + 1) % N_EXERCISES;
    user_data->one_rep_max = get_one_rep_max_for_exercise(user_data->state.exercise);
    persist_write_int(PERSIST_KEY_EXERCISE, user_data->state.exercise);
    load_exercise_image(user_data);
    training_window_training_text_layers(user_data);
  }
}

static void click_config_provider(void *context) {
  uint16_t repeat_interval_ms = 200;

  window_single_repeating_click_subscribe(BUTTON_ID_UP, repeat_interval_ms, up_click_handler);
  window_single_repeating_click_subscribe(BUTTON_ID_DOWN, repeat_interval_ms, down_click_handler);
  window_single_click_subscribe(BUTTON_ID_SELECT, select_click_handler);
}

void window_load(Window *window) {
}

void window_unload(Window *window) {
  UserData *user_data = window_get_user_data(window);
  bitmap_layer_destroy(user_data->bitmap_layer);
  gbitmap_destroy(user_data->bitmap);
  text_layer_destroy(user_data->title_text_layer);
  text_layer_destroy(user_data->week_text_layer);
  for (int i = 0; i != 3; ++i) {
    text_layer_destroy(user_data->training_text_layers[i]);
  }
  text_layer_destroy(user_data->one_rep_max_text_layer);

  gbitmap_destroy(user_data->up_icon);
  gbitmap_destroy(user_data->down_icon);
  gbitmap_destroy(user_data->select_icon);
  action_bar_layer_destroy(user_data->one_rep_max_action_bar_layer);

  window_destroy(window);
  free(user_data);
}

Window *training_window_create() {
  Window *window = window_create();
  window_set_window_handlers(window, (WindowHandlers) {
    .load = window_load,
    .unload = window_unload,
  });

  UserData *user_data = malloc(sizeof(UserData));
  user_data->state.tag = SELECTED_EXERCISE;
  user_data->state.week = persist_get_int_with_default(PERSIST_KEY_WEEK);
  user_data->one_rep_max = get_one_rep_max_for_exercise(user_data->state.exercise);
  user_data->state.exercise = persist_get_int_with_default(PERSIST_KEY_EXERCISE);

  APP_LOG(APP_LOG_LEVEL_DEBUG, "user_data %p", user_data);
  window_set_user_data(window, user_data);

  Layer *layer = window_get_root_layer(window);
  user_data->bitmap = gbitmap_create_with_resource(RESOURCE_ID_DEADLIFT_IMAGE);
  user_data->bitmap_layer = bitmap_layer_create(GRect(1, 1, 51, 51));
  bitmap_layer_set_compositing_mode(user_data->bitmap_layer, GCompOpSet);
  load_exercise_image(user_data);
  layer_add_child(layer, 
                  bitmap_layer_get_layer(user_data->bitmap_layer));
  
  
  user_data->bounds = layer_get_bounds(layer);
  training_window_training_text_layers(user_data);

  // add all layers
  layer_add_child(layer, text_layer_get_layer(user_data->title_text_layer));
  layer_add_child(layer, text_layer_get_layer(user_data->week_text_layer));
  for (int s = 0; s != 3; ++s) {
    layer_add_child(layer, text_layer_get_layer(user_data->training_text_layers[s]));
  }
  layer_add_child(layer, text_layer_get_layer(user_data->one_rep_max_text_layer));
  if (user_data->one_rep_max_action_bar_layer) {
    action_bar_layer_add_to_window(user_data->one_rep_max_action_bar_layer, window);
  }

  window_set_click_config_provider(window, click_config_provider);

  return window;
}

