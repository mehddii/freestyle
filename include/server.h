#pragma once

#include <wayland-server.h>
#include <wlr/backend.h>
#include <wlr/types/wlr_output_layout.h>
#include <wlr/types/wlr_scene.h>

struct fstl_server {
  struct wl_display *wl_display;

  struct wlr_backend *backend;
  struct wlr_renderer *renderer;
  struct wlr_allocator *allocator;
  struct wlr_scene *scene;
  struct wlr_output_layout *layout;
  struct wlr_scene_output_layout *scene_layout;

  struct wl_list outputs;

  struct wl_listener new_output;
};

struct fstl_output {
  struct fstl_server *server;

  struct wlr_output *output;

  struct wl_list link;

  struct wl_listener frame;
  struct wl_listener request_state;
  struct wl_listener destroy;
};

// static void react_on_new_output(struct wl_listener *listener, void *data);
// void destroy_output(struct wl_listener *listener, void *data);
// void update_on_new_frame(struct wl_listener *listener, void *data);
// void reply_state_request(struct wl_listener *listener, void *data);
// static void scene_new_notify(struct wl_listener *listener, void *data);
// static void scene_destroy_notify(struct wl_listener *listener, void *data);
