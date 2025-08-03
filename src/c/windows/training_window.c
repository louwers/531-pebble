#include "training_window.h"

typedef struct UserData {
  GBitmap *bitmap;
  BitmapLayer *bitmap_layer;
  TextLayer *text_layer;
} UserData;

TextLayer *training_window_text_layer(GRect bounds) {
  int width = bounds.size.w - 55;
  TextLayer *text_layer = text_layer_create(GRect(55, 0, width, 20));

  text_layer_set_text(text_layer, "Deadlift");
  GSize content_size = text_layer_get_content_size(text_layer);
  text_layer_set_size(text_layer, GSize(width, content_size.h));
  text_layer_set_text_alignment(text_layer, GTextAlignmentCenter);
  // text_layer_set_background_color(text_layer, background_color);

  return text_layer;
}

void window_load(Window *window) {

}

void window_unload(Window *window) {
  UserData *user_data = window_get_user_data(window);
  bitmap_layer_destroy(user_data->bitmap_layer);
  gbitmap_destroy(user_data->bitmap);
  text_layer_destroy(user_data->text_layer);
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
  APP_LOG(APP_LOG_LEVEL_DEBUG, "user_data %p", user_data);
  window_set_user_data(window, user_data);

  Layer *layer = window_get_root_layer(window);
  user_data->bitmap = gbitmap_create_with_resource(RESOURCE_ID_DEADLIFT_IMAGE);
  user_data->bitmap_layer = bitmap_layer_create(GRect(5, 5, 55, 55));
  bitmap_layer_set_compositing_mode(user_data->bitmap_layer, GCompOpSet);
  bitmap_layer_set_bitmap(user_data->bitmap_layer, user_data->bitmap);
  layer_add_child(layer, 
                  bitmap_layer_get_layer(user_data->bitmap_layer));
  
  
  GRect bounds = layer_get_bounds(layer);
  user_data->text_layer = training_window_text_layer(bounds);
  layer_add_child(layer, text_layer_get_layer(user_data->text_layer));

  return window;
}

