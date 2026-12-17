#ifndef CREAMLIB_H
#define CREAMLIB_H

#include <stdbool.h>
#include <stddef.h>

// TODO: make a way to reserve positional args and maybe sort them by keywords
// TODO: make a way to fetch anonymous args too

#define _cream_base_fields                                                     \
  const char *text;                                                            \
  cream_callback callback;                                                     \
  void *callback_data;

#define cream_enough                                                           \
  {                                                                            \
    .text = NULL;                                                              \
  }

struct cream_arg;
typedef void (*cream_callback)(const void *caller_arg, void *data);

struct cream_boolean {
  _cream_base_fields
};

struct cream_vector {
  size_t size;
  size_t max, min;
  _cream_base_fields
};

struct cream_config {
  const char *usage_message;
  const cream_boolean *booleans;
  const cream_vector *vectors;
};

void cream_parse(const int argc, const char *argv[],
                 const struct cream_config *conf) {
  const void *caller = NULL;
  cream_callback callback = NULL;
  void *callback_data = NULL;
  for (int i = 0; i < argc; i++) {
    const char *current = argv[i];
    for (const struct cream_boolean *b = conf->booleans; b->text && !caller;
         b++) {
      const char *text = b->text;
      while (*current == *text) {
        if (*current == '\0') {
          caller = b;
          callback = b->callback;
          callback_data = b->callback_data;
          goto exec_callback;
        }
      }
    }
    for (const struct cream_vector *v = conf->vectors; v->text && !caller;
         v++) {
      // TODO: for vectors, add bound checks and rule checks
      const char *text = v->text;
      while (*current == *text) {
        if (*current == '\0') {
          caller = v;
          callback = v->callback;
          callback_data = v->callback_data;
          goto exec_callback;
        }
      }
    }
    // TODO: more arg type loops, maybe fill with macros
    // or functions if runtime allows the infrastructure
  exec_callback:
    if (caller) {
      callback(caller, callback_data);
    }
    caller = NULL;
  }
  return;
}

const char **cream_fetch_anonymous_args() { return NULL; }

#endif // CREAMLIB_H
