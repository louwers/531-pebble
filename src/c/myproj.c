#include <pebble.h>

#include "windows/training_window.h"


// static void prv_select_click_handler(ClickRecognizerRef recognizer, void *context) {
//   text_layer_set_text(s_text_layer, "Select");
// }

// static void prv_up_click_handler(ClickRecognizerRef recognizer, void *context) {
//   text_layer_set_text(s_text_layer, "Up");
// }

// static void prv_down_click_handler(ClickRecognizerRef recognizer, void *context) {
//   text_layer_set_text(s_text_layer, "Down");
// }

// static void prv_click_config_provider(void *context) {
//   window_single_click_subscribe(BUTTON_ID_SELECT, prv_select_click_handler);
//   window_single_click_subscribe(BUTTON_ID_UP, prv_up_click_handler);
//   window_single_click_subscribe(BUTTON_ID_DOWN, prv_down_click_handler);
// }

static TextLayer *s_text_layer;

static void window_load(Window *window) {
  // Layer *window_layer = window_get_root_layer(window);
  // GRect bounds = layer_get_bounds(window_layer);

  // s_text_layer = text_layer_create(GRect(0, 72, bounds.size.w, 20));
  // text_layer_set_background_color(s_text_layer, 0);
  // text_layer_set_text_color(s_text_layer, GColorWhite);
  // text_layer_set_text(s_text_layer, "Bart");
  // GSize size = text_layer_get_content_size(s_text_layer);
  // text_layer_set_size(s_text_layer, size);
  // text_layer_set_text_alignment(s_text_layer, GTextAlignmentLeft);
  // layer_add_child(window_layer, text_layer_get_layer(s_text_layer));
}

static void window_unload(Window *window) {
  // text_layer_destroy(s_text_layer);
}

// static void prv_init(void) {
//   s_window = window_create();
//   window_set_click_config_provider(s_window, prv_click_config_provider);
//   window_set_window_handlers(s_window, (WindowHandlers) {
//     .load = prv_window_load,
//     .unload = prv_window_unload,
//   });
//   const bool animated = true;
//   window_stack_push(s_window, animated);
// }

// static void prv_deinit(void) {
//   window_destroy(s_window);
// }

// static GPath *s_my_path_ptr = NULL;

// static const GPathInfo BOLT_PATH_INFO = {
//   .num_points = 6,
//   .points = (GPoint []) {{21, 0}, {14, 26}, {28, 26}, {7, 60}, {14, 34}, {0, 34}}
// };

// // .update_proc of my_layer:
// void my_layer_update_proc(Layer *my_layer, GContext* ctx) {
//   // Fill the path:
//   graphics_context_set_fill_color(ctx, GColorWhite);
//   gpath_draw_filled(ctx, s_my_path_ptr);
//   // Stroke the path:
//   graphics_context_set_stroke_color(ctx, GColorBlack);
//   gpath_draw_outline(ctx, s_my_path_ptr);
// }

// void setup_my_path(void) {
//   s_my_path_ptr = gpath_create(&BOLT_PATH_INFO);
//   // Rotate 15 degrees:
//   gpath_rotate_to(s_my_path_ptr, TRIG_MAX_ANGLE / 360 * 15);
//   // Translate by (5, 5):
//   gpath_move_to(s_my_path_ptr, GPoint(5, 5));
// }


typedef struct ConfigProviderContext {
    Window *window;
    TextLayer *textLayer;
} ConfigProviderContext;

void up_single_click_handler(ClickRecognizerRef recognizer, ConfigProviderContext *context) {
    text_layer_set_text(context->textLayer, "hello");

    APP_LOG(APP_LOG_LEVEL_DEBUG, "Got textlayer in context %p", context->textLayer);
}

void config_provider(ConfigProviderContext *context) {
    window_single_click_subscribe(BUTTON_ID_UP, (ClickHandler) up_single_click_handler);
}

// static GDrawCommandImage *s_command_image;
static GBitmap *s_bitmap;
static BitmapLayer *s_bitmap_layer;

static Layer *s_canvas_layer;

static void update_proc(Layer *layer, GContext *ctx) {
  // Set the origin offset from the context for drawing the image
  GPoint origin = GPoint(10, 20);

  // Draw the GDrawCommandImage to the GContext
  // gdraw_command_image_draw(ctx, s_command_image, origin);

}

int main(void) {
  // Window *window = window_create();
  // GColor background_color = GColorFromHEX(0xec7c26);
  // window_set_background_color(window, background_color);

  // window_set_window_handlers(window, (WindowHandlers) {
  //   .load = window_load,
  //   .unload = window_unload,
  // });
  // Layer *window_layer = window_get_root_layer(window);
  // GRect window_layer_bounds = layer_get_bounds(window_layer);

  // int width = window_layer_bounds.size.w - 55;
  // TextLayer *text_layer = text_layer_create(GRect(55, 0, width, 20));

  // text_layer_set_text(text_layer, "Deadlift");
  // GSize content_size = text_layer_get_content_size(text_layer);
  // text_layer_set_size(text_layer, GSize(width, content_size.h));
  // text_layer_set_text_alignment(text_layer, GTextAlignmentCenter);
  // text_layer_set_background_color(text_layer, background_color);

  // layer_add_child(window_layer, text_layer_get_layer(text_layer));

  // window_set_click_config_provider(window, (ClickConfigProvider) config_provider);
  // ConfigProviderContext context = {window, text_layer};
  // window_set_click_config_provider_with_context(window, (ClickConfigProvider) config_provider, &context);

  // GRect bounds = layer_get_bounds(window_layer);
  // s_canvas_layer = layer_create(GRect(30, 30, bounds.size.w, bounds.size.h));
  // layer_set_update_proc(s_canvas_layer, update_proc);
  // layer_add_child(window_layer, s_canvas_layer);

  
  // s_bitmap = gbitmap_create_with_resource(RESOURCE_ID_DEADLIFT_IMAGE);
  // s_bitmap_layer = bitmap_layer_create(GRect(5, 5, 55, 55));
  // bitmap_layer_set_compositing_mode(s_bitmap_layer, GCompOpSet);
  // bitmap_layer_set_bitmap(s_bitmap_layer, s_bitmap);
  // layer_add_child(window_layer, 
  //                 bitmap_layer_get_layer(s_bitmap_layer));

  Window *window = training_window_create();
  const bool animated = true;
  window_stack_push(window, animated);

  APP_LOG(APP_LOG_LEVEL_DEBUG, "Done initializing, pushed window: %p", window);

  // Layer *window_layer = window_get_root_layer(window);
  // GRect bounds = layer_get_bounds(window_layer);
  // Layer * layer = layer_create(bounds);

  // setup_my_path();
  // layer_set_update_proc(layer, my_layer_update_proc);
  // layer_add_child(window_layer, layer);

  // s_command_image = gdraw_command_image_create_with_resource(RESOURCE_ID_SUNDOWNI_IMAGE);
  
  // gbitmap_destroy(s_bitmap);
  // bitmap_layer_destroy(s_bitmap_layer);

  app_event_loop();
}
