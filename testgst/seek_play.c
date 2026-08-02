#include <gst/gst.h>

typedef struct {
  GstElement *pipeline;
  GMainLoop *loop;
  gboolean sought;
} App;

static gboolean
on_seek_timeout (gpointer user_data)
{
  App *app = user_data;

  if (app->sought)
    return G_SOURCE_REMOVE;

  if (!gst_element_seek_simple (app->pipeline,
                                GST_FORMAT_TIME,
                                GST_SEEK_FLAG_FLUSH | GST_SEEK_FLAG_KEY_UNIT,
                                5 * GST_SECOND)) {
    g_printerr ("seek to 5s failed\n");
  } else {
    g_print ("seeked to 5s\n");
  }

  app->sought = TRUE;
  return G_SOURCE_REMOVE;
}

static gboolean
on_bus_message (GstBus *bus, GstMessage *msg, gpointer user_data)
{
  App *app = user_data;

  (void) bus;

  switch (GST_MESSAGE_TYPE (msg)) {
    case GST_MESSAGE_ERROR: {
      GError *error = NULL;
      gchar *debug = NULL;

      gst_message_parse_error (msg, &error, &debug);
      g_printerr ("ERROR: %s\n", error->message);
      if (debug != NULL)
        g_printerr ("DEBUG: %s\n", debug);
      g_clear_error (&error);
      g_free (debug);
      g_main_loop_quit (app->loop);
      break;
    }
    case GST_MESSAGE_EOS:
      g_print ("eos\n");
      g_main_loop_quit (app->loop);
      break;
    default:
      break;
  }

  return G_SOURCE_CONTINUE;
}

int
main (int argc, char **argv)
{
  App app = { 0 };
  GstBus *bus;
  GError *error = NULL;

  gst_init (&argc, &argv);

  (void) argc;
  (void) argv;

  app.pipeline = gst_parse_launch (
      "filesrc location=../gstreamer/build/test.mp4 ! "
      "qtdemux ! "
      "h264parse ! "
      "v4l2h264dec ! "
      "autovideosink",
      &error);

  if (app.pipeline == NULL) {
    g_printerr ("failed to create pipeline: %s\n",
                error != NULL ? error->message : "unknown error");
    g_clear_error (&error);
    return 1;
  }

  app.loop = g_main_loop_new (NULL, FALSE);

  bus = gst_element_get_bus (app.pipeline);
  gst_bus_add_watch (bus, on_bus_message, &app);
  gst_object_unref (bus);

  g_timeout_add (1000, on_seek_timeout, &app);

  if (gst_element_set_state (app.pipeline, GST_STATE_PLAYING) ==
      GST_STATE_CHANGE_FAILURE) {
    g_printerr ("failed to start playback\n");
    g_main_loop_unref (app.loop);
    gst_object_unref (app.pipeline);
    return 1;
  }

  g_main_loop_run (app.loop);

  gst_element_set_state (app.pipeline, GST_STATE_NULL);
  gst_object_unref (app.pipeline);
  g_main_loop_unref (app.loop);
  return 0;
}
