#pragma once

#include <wayland-server.h>
#include <wlr/backend.h>
#include <wlr/types/wlr_output_layout.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_xdg_shell.h>
#include <wlr/types/wlr_scene.h>

struct fstl_server {
  struct wl_display *wl_display;

  struct wlr_backend *backend;
  struct wlr_renderer *renderer;
  struct wlr_allocator *allocator;
  struct wlr_scene *scene;
  struct wlr_output_layout *layout;
  struct wlr_scene_output_layout *scene_layout;
  struct wlr_xdg_shell *xdg_shell;

  struct wl_list outputs;
  struct wl_list toplevels;

  struct wl_listener new_output;
  struct wl_listener new_toplevel;
  struct wl_listener new_popup;
};

struct fstl_output {
  struct fstl_server *server;

  struct wlr_output *output;

  struct wl_list link;

  struct wl_listener frame;
  struct wl_listener request_state;
  struct wl_listener destroy;
};

struct fstl_toplevel {
  struct fstl_server *server;

  struct wlr_xdg_toplevel *toplevel;
  struct wlr_scene_tree *scene_tree;

  struct wl_listener map;
  struct wl_listener unmap;
  struct wl_listener commit;
  struct wl_listener request_move;
  struct wl_listener request_resize;
  struct wl_listener request_maximize;
  struct wl_listener request_fullscreen;
};

// static void react_on_new_output(struct wl_listener *listener, void *data);
// void destroy_output(struct wl_listener *listener, void *data);
// void update_on_new_frame(struct wl_listener *listener, void *data);
// void reply_state_request(struct wl_listener *listener, void *data);
// static void scene_new_notify(struct wl_listener *listener, void *data);
// static void scene_destroy_notify(struct wl_listener *listener, void *data);
