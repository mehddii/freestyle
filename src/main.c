#include "server.h"

#include <assert.h>
#include <bits/getopt_core.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <bits/time.h>
#include <stdlib.h>
#include <time.h>
#include <wayland-server-core.h>
#include <wayland-util.h>
#include <wlr/render/allocator.h>
#include <wlr/types/wlr_compositor.h>
#include <wlr/types/wlr_subcompositor.h>
#include <wlr/util/log.h>

static void destroy_output(struct wl_listener *listener, void *data) {
  struct fstl_output *output = wl_container_of(listener, output, destroy);

  wl_list_remove(&output->frame.link);
  wl_list_remove(&output->request_state.link);
  wl_list_remove(&output->destroy.link);
  wl_list_remove(&output->link);
  free(output);
}

static void update_on_new_frame(struct wl_listener *listener, void *data) {
  struct fstl_output *output = wl_container_of(listener, output, frame);
  struct wlr_scene *scene = output->server->scene;

  struct wlr_scene_output *scene_output =
      wlr_scene_get_scene_output(scene, output->output);

  wlr_scene_output_commit(scene_output, NULL);

  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  wlr_scene_output_send_frame_done(scene_output, &now);
}

static void reply_state_request(struct wl_listener *listener, void *data) {
  struct fstl_output *output = wl_container_of(listener, output, request_state);
  const struct wlr_output_event_request_state *event = data;
  wlr_output_commit_state(output->output, event->state);
}

static void react_on_new_output(struct wl_listener *listener, void *data) {
  struct fstl_server *server = wl_container_of(listener, server, new_output);
  struct wlr_output *output = data;

  wlr_output_init_render(output, server->allocator, server->renderer);

  struct wlr_output_state state;
  wlr_output_state_init(&state);
  wlr_output_state_set_enabled(&state, true);

  struct wlr_output_mode *mode = wlr_output_preferred_mode(output);
  if (mode != NULL) {
    wlr_output_state_set_mode(&state, mode);
  }

  wlr_output_commit_state(output, &state);
  wlr_output_state_finish(&state);

  struct fstl_output *fstl_output = calloc(1, sizeof(*fstl_output));
  fstl_output->server = server;
  fstl_output->output = output;

  // register a listener for new frame event
  fstl_output->frame.notify = update_on_new_frame;
  wl_signal_add(&output->events.frame, &fstl_output->frame);

  // register a listener for state request
  fstl_output->request_state.notify = reply_state_request;
  wl_signal_add(&output->events.request_state, &fstl_output->request_state);

  // register a listener for output destroy event
  fstl_output->destroy.notify = destroy_output;
  wl_signal_add(&output->events.destroy, &fstl_output->destroy);

  wl_list_insert(&server->outputs, &fstl_output->link);

  struct wlr_output_layout_output *layout_output =
      wlr_output_layout_add_auto(server->layout, output);
  struct wlr_scene_output *scene_output =
      wlr_scene_output_create(server->scene, output);
  wlr_scene_output_layout_add_output(server->scene_layout, layout_output,
                                     scene_output);
}

static void map_request(struct wl_listener *listener, void *data) {
  
}

static void unmap_request(struct wl_listener *listener, void *data) {
  
}

static void commit_request(struct wl_listener *listener, void *data) {
  struct fstl_toplevel *toplevel = wl_container_of(listener, toplevel, commit);

  if (toplevel->toplevel->base->initial_commit) {
    wlr_xdg_toplevel_set_size(toplevel->toplevel, 0, 0);
  }
}

static void request_move_event(struct wl_listener *listener, void *data) {
  
}

static void request_resize_event(struct wl_listener *listener, void *data) {
  
}

static void request_maximize_event(struct wl_listener *listener, void *data) {
  
}

static void request_fullscreen_event(struct wl_listener *listener, void *data) {
  
}

static void react_to_new_top_level(struct wl_listener *listener, void *data) {
  struct fstl_server *server = wl_container_of(listener, server, new_toplevel);
  struct wlr_xdg_toplevel *toplevel = data;

  struct fstl_toplevel *fstl_toplevel = calloc(1, sizeof(*fstl_toplevel));
  fstl_toplevel->server = server;
  fstl_toplevel->toplevel = toplevel;
  fstl_toplevel->scene_tree = wlr_scene_xdg_surface_create(&server->scene->tree, toplevel->base);
  fstl_toplevel->scene_tree->node.data = fstl_toplevel;
  toplevel->base->data = fstl_toplevel->scene_tree;


  fstl_toplevel->map.notify = map_request;
  wl_signal_add(&toplevel->base->surface->events.map, &fstl_toplevel->map);
  fstl_toplevel->unmap.notify = unmap_request;
  wl_signal_add(&toplevel->base->surface->events.unmap, &fstl_toplevel->unmap);
  fstl_toplevel->commit.notify = commit_request;
  wl_signal_add(&toplevel->base->surface->events.commit, &fstl_toplevel->commit);

  fstl_toplevel->request_move.notify = request_move_event;
  wl_signal_add(&toplevel->events.request_move, &fstl_toplevel->request_move);
  fstl_toplevel->request_resize.notify = request_resize_event;
  wl_signal_add(&toplevel->events.request_resize, &fstl_toplevel->request_resize);
  fstl_toplevel->request_maximize.notify = request_maximize_event;
  wl_signal_add(&toplevel->events.request_maximize, &fstl_toplevel->request_maximize);
  fstl_toplevel->request_fullscreen.notify = request_fullscreen_event;
  wl_signal_add(&toplevel->events.request_fullscreen, &fstl_toplevel->request_fullscreen);
}

static void react_to_new_popup(struct wl_listener *listener, void *data) {
  struct fstl_server *server = wl_container_of(listener, server, new_popup);


}

// static void scene_new_notify(struct wl_listener *listener, void *data);
// static void scene_destroy_notify(struct wl_listener *listener, void *data);

int main(int argc, char *argv[]) {
  wlr_log_init(WLR_DEBUG, NULL);
  char *startup_cmd = NULL;

  int c;
  while ((c = getopt(argc, argv, "s:h")) != -1) {
    switch (c) {
      case 's':
        startup_cmd = optarg;
        break;
      default:
        printf("Usage: %s [-s startup command]\n", argv[0]);
        return 0;
      }
  }

  if (optind < argc) {
    printf("Usage: %s [-s startup command]\n", argv[0]);
		return 0;
  }

  struct fstl_server server = {0};

  server.wl_display = wl_display_create();
  assert(server.wl_display);

  server.backend = wlr_backend_autocreate(
      wl_display_get_event_loop(server.wl_display), NULL);
  if (server.backend == NULL) {
    wlr_log(WLR_ERROR, "failed to create wlr_backend");
    return 1;
  }

  server.renderer = wlr_renderer_autocreate(server.backend);
  if (server.renderer == NULL) {
    wlr_log(WLR_ERROR, "failed to create wlr_renderer");
    return 1;
  }

  wlr_renderer_init_wl_display(server.renderer, server.wl_display);

  server.allocator = wlr_allocator_autocreate(server.backend, server.renderer);
  if (server.allocator == NULL) {
    wlr_log(WLR_ERROR, "failed to create wlr_allocator");
    return 1;
  }

  wlr_compositor_create(server.wl_display, 5, server.renderer);
	wlr_subcompositor_create(server.wl_display);

	server.layout = wlr_output_layout_create(server.wl_display);

  wl_list_init(&server.outputs);
	server.new_output.notify = react_on_new_output;
	wl_signal_add(&server.backend->events.new_output, &server.new_output);

	server.scene = wlr_scene_create();
	server.scene_layout = wlr_scene_attach_output_layout(server.scene, server.layout);

	wl_list_init(&server.toplevels);
	server.xdg_shell = wlr_xdg_shell_create(server.wl_display, 3);
	server.new_toplevel.notify = react_to_new_top_level;  
	wl_signal_add(&server.xdg_shell->events.new_toplevel, &server.new_toplevel);
	server.new_popup.notify = react_to_new_popup;
	wl_signal_add(&server.xdg_shell->events.new_popup, &server.new_popup);

	const char *socket = wl_display_add_socket_auto(server.wl_display);
  if (!socket) {
    wlr_backend_destroy(server.backend);
    return 1;
  }

  if (!wlr_backend_start(server.backend)) {
    wlr_backend_destroy(server.backend);
    wl_display_destroy(server.wl_display);
    return 1;
  }

  setenv("WAYLAND_DISPLAY", socket, true);
  if (startup_cmd) {
    if (fork() == 0) {
      execl("/bin/sh", "/bin/sh", "-c", startup_cmd, (void *)NULL);
    }
  }

  wlr_log(WLR_INFO, "Running Wayland compositor on WAYLAND_DISPLAY=%s", socket);
  wl_display_run(server.wl_display);

  wl_display_destroy_clients(server.wl_display);

  wl_list_remove(&server.new_output.link);

  wlr_scene_node_destroy(&server.scene->tree.node);

  wlr_allocator_destroy(server.allocator);
  wlr_renderer_destroy(server.renderer);
  wlr_backend_destroy(server.backend);
  wl_display_destroy(server.wl_display);
  return 0;
}
