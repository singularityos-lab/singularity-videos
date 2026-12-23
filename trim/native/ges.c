#define _GNU_SOURCE

#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t type;
    uint64_t data[2];
} value_abi;

typedef struct {
    uint32_t domain;
    int code;
    char *message;
} problem_abi;

typedef struct {
    void *instance;
    const char *name;
    unsigned flags;
    size_t value_type;
} property_abi;

typedef struct {
    size_t type;
    int refcount;
    int lockstate;
    unsigned flags;
    void *copy;
    void *dispose;
    void *free;
    unsigned priv_uint;
    void *priv_pointer;
    unsigned message;
} message_abi;

typedef struct list_abi {
    void *data;
    struct list_abi *next;
    struct list_abi *prev;
} list_abi;

#define TYPE_INT (6 << 2)
#define TYPE_FLOAT (14 << 2)
#define TYPE_DOUBLE (15 << 2)
#define MESSAGE_EOS 1
#define MESSAGE_ERROR 2
#define TRACK_UNKNOWN 1
#define MODE_RENDER 4
#define FORMAT_TIME 3

#define BASE_SYMBOLS(X) \
    X(void, g_object_unref, (void *)) \
    X(void *, g_object_ref_sink, (void *)) \
    X(void, g_param_spec_unref, (void *)) \
    X(void, g_error_free, (problem_abi *)) \
    X(void, g_list_free, (list_abi *)) \
    X(void, g_free, (void *)) \
    X(int, g_type_check_instance_is_a, (void *, size_t)) \
    X(value_abi *, g_value_init, (value_abi *, size_t)) \
    X(void, g_value_set_int, (value_abi *, int)) \
    X(void, g_value_set_double, (value_abi *, double)) \
    X(void, g_value_set_float, (value_abi *, float)) \
    X(void, g_value_unset, (value_abi *))

#define GST_SYMBOLS(X) \
    X(void *, gst_caps_from_string, (const char *)) \
    X(void, gst_mini_object_unref, (void *)) \
    X(void *, gst_structure_from_string, (const char *, char **)) \
    X(int, gst_element_set_state, (void *, int)) \
    X(int, gst_element_query_position, (void *, int, int64_t *)) \
    X(void *, gst_element_get_bus, (void *)) \
    X(message_abi *, gst_bus_timed_pop_filtered, (void *, uint64_t, unsigned)) \
    X(void, gst_message_parse_error, (void *, problem_abi **, char **)) \
    X(void, gst_object_unref, (void *))

#define PBUTILS_SYMBOLS(X) \
    X(void *, gst_encoding_container_profile_new, (const char *, const char *, void *, const char *)) \
    X(void *, gst_encoding_video_profile_new, (void *, const char *, void *, unsigned)) \
    X(void *, gst_encoding_audio_profile_new, (void *, const char *, void *, unsigned)) \
    X(void, gst_encoding_profile_set_preset_name, (void *, const char *)) \
    X(void, gst_encoding_profile_set_element_properties, (void *, void *)) \
    X(int, gst_encoding_container_profile_add_profile, (void *, void *))

#define GES_SYMBOLS(X) \
    X(int, ges_init, (void)) \
    X(void *, ges_timeline_new_audio_video, (void)) \
    X(list_abi *, ges_timeline_get_tracks, (void *)) \
    X(size_t, ges_video_track_get_type, (void)) \
    X(size_t, ges_audio_track_get_type, (void)) \
    X(void, ges_track_set_restriction_caps, (void *, const void *)) \
    X(void *, ges_timeline_append_layer, (void *)) \
    X(int, ges_timeline_commit_sync, (void *)) \
    X(void *, ges_uri_clip_asset_request_sync, (const char *, problem_abi **)) \
    X(void *, ges_layer_add_asset, (void *, void *, uint64_t, uint64_t, uint64_t, int)) \
    X(void *, ges_effect_new, (const char *)) \
    X(int, ges_container_add, (void *, void *)) \
    X(int, ges_timeline_element_lookup_child, (void *, const char *, void **, property_abi **)) \
    X(void, ges_timeline_element_set_child_property_by_pspec, (void *, property_abi *, const value_abi *)) \
    X(void *, ges_pipeline_new, (void)) \
    X(int, ges_pipeline_set_timeline, (void *, void *)) \
    X(int, ges_pipeline_set_render_settings, (void *, const char *, void *)) \
    X(int, ges_pipeline_set_mode, (void *, int))

#define DECLARE(result, name, arguments) static result(*p_##name) arguments;
BASE_SYMBOLS(DECLARE)
GST_SYMBOLS(DECLARE)
PBUTILS_SYMBOLS(DECLARE)
GES_SYMBOLS(DECLARE)
#undef DECLARE

static int bind_symbol(void *library, const char *name, void *slot) {
    void *symbol = library == NULL ? NULL : dlsym(library, name);
    memcpy(slot, &symbol, sizeof(symbol));
    return symbol != NULL;
}

static int bind_all(void) {
    void *base = dlopen("libgobject-2.0.so.0", RTLD_LAZY | RTLD_LOCAL);
    void *gst = dlopen("libgstreamer-1.0.so.0", RTLD_LAZY | RTLD_LOCAL);
    void *pbutils = dlopen("libgstpbutils-1.0.so.0", RTLD_LAZY | RTLD_LOCAL);
    void *ges = dlopen("libges-1.0.so.0", RTLD_LAZY | RTLD_LOCAL);
    int found = 1;
#define BIND(result, name, arguments) found &= bind_symbol(base, #name, &p_##name);
    BASE_SYMBOLS(BIND)
#undef BIND
#define BIND(result, name, arguments) found &= bind_symbol(gst, #name, &p_##name);
    GST_SYMBOLS(BIND)
#undef BIND
#define BIND(result, name, arguments) found &= bind_symbol(pbutils, #name, &p_##name);
    PBUTILS_SYMBOLS(BIND)
#undef BIND
#define BIND(result, name, arguments) found &= bind_symbol(ges, #name, &p_##name);
    GES_SYMBOLS(BIND)
#undef BIND
    return found && p_ges_init();
}

typedef struct {
    void *timeline;
    void *layer;
    void *pipeline;
    void *bus;
    char *problem;
} editor;

/* Binds and starts the editing library once; 0 when it is not installed. */
int videos_ges_ready(void) {
    static int state;
    static int guard;
    while (__atomic_exchange_n(&guard, 1, __ATOMIC_ACQUIRE)) {
    }
    if (state == 0)
        state = bind_all() ? 1 : -1;
    __atomic_store_n(&guard, 0, __ATOMIC_RELEASE);
    return state == 1;
}

static void keep_problem(editor *self, problem_abi *problem) {
    free(self->problem);
    self->problem = strdup(problem != NULL && problem->message != NULL ? problem->message : "");
    if (problem != NULL)
        p_g_error_free(problem);
}

editor *videos_ges_new(const char *video_caps, const char *audio_caps) {
    if (!videos_ges_ready())
        return NULL;
    editor *self = calloc(1, sizeof(editor));
    if (self == NULL)
        return NULL;
    self->timeline = p_g_object_ref_sink(p_ges_timeline_new_audio_video());
    list_abi *tracks = p_ges_timeline_get_tracks(self->timeline);
    for (list_abi *item = tracks; item != NULL; item = item->next) {
        const char *text = NULL;
        if (p_g_type_check_instance_is_a(item->data, p_ges_video_track_get_type()))
            text = video_caps;
        else if (p_g_type_check_instance_is_a(item->data, p_ges_audio_track_get_type()))
            text = audio_caps;
        void *caps = text == NULL ? NULL : p_gst_caps_from_string(text);
        if (caps != NULL) {
            p_ges_track_set_restriction_caps(item->data, caps);
            p_gst_mini_object_unref(caps);
        }
        p_gst_object_unref(item->data);
    }
    p_g_list_free(tracks);
    self->layer = p_ges_timeline_append_layer(self->timeline);
    return self;
}

static void set_child(void *clip, const char *name, int number) {
    void *child = NULL;
    property_abi *property = NULL;
    if (!p_ges_timeline_element_lookup_child(clip, name, &child, &property))
        return;
    value_abi value;
    memset(&value, 0, sizeof(value));
    int known = 1;
    if (property->value_type == TYPE_INT) {
        p_g_value_init(&value, TYPE_INT);
        p_g_value_set_int(&value, number);
    } else if (property->value_type == TYPE_DOUBLE) {
        p_g_value_init(&value, TYPE_DOUBLE);
        p_g_value_set_double(&value, number);
    } else if (property->value_type == TYPE_FLOAT) {
        p_g_value_init(&value, TYPE_FLOAT);
        p_g_value_set_float(&value, (float)number);
    } else {
        known = 0;
    }
    if (known) {
        p_ges_timeline_element_set_child_property_by_pspec(clip, property, &value);
        p_g_value_unset(&value);
    }
    p_g_param_spec_unref(property);
    p_g_object_unref(child);
}

/* Adds one kept part. Returns 0 when done, 1 when the file cannot be read, 2 when the timeline refuses it.
   An empty effect adds none; place holds width, height, x and y, or is NULL to leave the picture as it is. */
int videos_ges_add(editor *self, const char *uri, uint64_t at, uint64_t start, uint64_t length, const char *effect, const int *place) {
    problem_abi *problem = NULL;
    void *asset = p_ges_uri_clip_asset_request_sync(uri, &problem);
    if (asset == NULL) {
        keep_problem(self, problem);
        return 1;
    }
    void *clip = p_ges_layer_add_asset(self->layer, asset, at, start, length, TRACK_UNKNOWN);
    p_g_object_unref(asset);
    if (clip == NULL)
        return 2;
    if (effect[0] == '\0')
        return 0;
    void *made = p_ges_effect_new(effect);
    if (made != NULL)
        p_ges_container_add(clip, made);
    if (place != NULL) {
        set_child(clip, "width", place[0]);
        set_child(clip, "height", place[1]);
        set_child(clip, "posx", place[2]);
        set_child(clip, "posy", place[3]);
    }
    return 0;
}

static void *stream_profile(int video, const char *format, const char *restriction, const char *preset, const char *properties) {
    void *caps = p_gst_caps_from_string(format);
    void *limits = p_gst_caps_from_string(restriction);
    void *profile = video ? p_gst_encoding_video_profile_new(caps, NULL, limits, 0) : p_gst_encoding_audio_profile_new(caps, NULL, limits, 0);
    if (caps != NULL)
        p_gst_mini_object_unref(caps);
    if (limits != NULL)
        p_gst_mini_object_unref(limits);
    p_gst_encoding_profile_set_preset_name(profile, preset);
    void *structure = properties[0] == '\0' ? NULL : p_gst_structure_from_string(properties, NULL);
    if (structure != NULL)
        p_gst_encoding_profile_set_element_properties(profile, structure);
    return profile;
}

/* Prepares the render: texts holds the container caps, then format, restriction, preset and properties of the
   video and of the audio stream. Returns 0 when it runs, 1 when it cannot be prepared, 2 when it does not start. */
int videos_ges_start(editor *self, const char *uri, const char *container, const char *const *video, const char *const *audio) {
    p_ges_timeline_commit_sync(self->timeline);
    void *caps = p_gst_caps_from_string(container);
    void *profile = p_gst_encoding_container_profile_new("videos", NULL, caps, NULL);
    if (caps != NULL)
        p_gst_mini_object_unref(caps);
    p_gst_encoding_container_profile_add_profile(profile, stream_profile(1, video[0], video[1], video[2], video[3]));
    p_gst_encoding_container_profile_add_profile(profile, stream_profile(0, audio[0], audio[1], audio[2], audio[3]));
    self->pipeline = p_g_object_ref_sink(p_ges_pipeline_new());
    p_ges_pipeline_set_timeline(self->pipeline, self->timeline);
    int ready = p_ges_pipeline_set_render_settings(self->pipeline, uri, profile) && p_ges_pipeline_set_mode(self->pipeline, MODE_RENDER);
    p_g_object_unref(profile);
    if (!ready)
        return 1;
    self->bus = p_gst_element_get_bus(self->pipeline);
    return p_gst_element_set_state(self->pipeline, 4) == 0 ? 2 : 0;
}

/* Waits up to limit nanoseconds: 0 still running, 1 finished, 2 failed. */
int videos_ges_wait(editor *self, uint64_t limit) {
    message_abi *message = p_gst_bus_timed_pop_filtered(self->bus, limit, MESSAGE_EOS | MESSAGE_ERROR);
    if (message == NULL)
        return 0;
    int outcome = 1;
    if (message->message == MESSAGE_ERROR) {
        problem_abi *problem = NULL;
        char *details = NULL;
        p_gst_message_parse_error(message, &problem, &details);
        p_g_free(details);
        keep_problem(self, problem);
        outcome = 2;
    }
    p_gst_mini_object_unref(message);
    return outcome;
}

int64_t videos_ges_position(editor *self) {
    int64_t position = 0;
    if (self->pipeline == NULL || !p_gst_element_query_position(self->pipeline, FORMAT_TIME, &position))
        return -1;
    return position;
}

/* The last problem as text the editor owns. */
const char *videos_ges_problem(editor *self) {
    return self->problem == NULL ? "" : self->problem;
}

void videos_ges_free(editor *self) {
    if (self == NULL)
        return;
    if (self->pipeline != NULL)
        p_gst_element_set_state(self->pipeline, 1);
    if (self->bus != NULL)
        p_gst_object_unref(self->bus);
    if (self->pipeline != NULL)
        p_gst_object_unref(self->pipeline);
    p_gst_object_unref(self->timeline);
    free(self->problem);
    free(self);
}
