#include <string.h>
#include "luaharfbuzz.h"

static int font_new(lua_State *L) {
  Font *f;
  Face *face = luaL_checkudata(L, 1, "harfbuzz.Face");

  f = (Font *)lua_newuserdata(L, sizeof(*f));
  luaL_getmetatable(L, "harfbuzz.Font");
  lua_setmetatable(L, -2);

  *f = hb_font_create(*face);

  // Set default scale to be the face's upem value
  unsigned int upem = hb_face_get_upem(*face);
  hb_font_set_scale(*f, upem, upem);

  // Set shaping functions to OpenType functions
  hb_ot_font_set_funcs(*f);
  return 1;
}

static int font_set_scale(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  int x_scale = luaL_checkinteger(L, 2);
  int y_scale = luaL_checkinteger(L, 3);

  hb_font_set_scale(*f, x_scale, y_scale);
  return 0;
}

static int font_get_scale(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  int x_scale, y_scale;

  hb_font_get_scale(*f, &x_scale, &y_scale);

  lua_pushinteger(L, x_scale);
  lua_pushinteger(L, y_scale);
  return 2;
}

static int font_get_h_extents(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_font_extents_t extents;

  if (hb_font_get_h_extents(*f, &extents)) {
    lua_createtable(L, 0, 3);

    lua_pushnumber(L, extents.ascender);
    lua_setfield(L, -2, "ascender");

    lua_pushnumber(L, extents.descender);
    lua_setfield(L, -2, "descender");

    lua_pushnumber(L, extents.line_gap);
    lua_setfield(L, -2, "line_gap");
  } else {
    lua_pushnil(L);
  }

  return 1;
}

static int font_get_v_extents(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_font_extents_t extents;

  if (hb_font_get_v_extents(*f, &extents)) {
    lua_createtable(L, 0, 3);

    lua_pushnumber(L, extents.ascender);
    lua_setfield(L, -2, "ascender");

    lua_pushnumber(L, extents.descender);
    lua_setfield(L, -2, "descender");

    lua_pushnumber(L, extents.line_gap);
    lua_setfield(L, -2, "line_gap");
  } else {
    lua_pushnil(L);
  }

  return 1;
}

static int font_get_glyph_extents(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t glyph = luaL_checkinteger(L, 2);
  hb_glyph_extents_t extents;

  if (hb_font_get_glyph_extents(*f, glyph, &extents)) {
    lua_createtable(L, 0, 4);

    lua_pushnumber(L, extents.x_bearing);
    lua_setfield(L, -2, "x_bearing");

    lua_pushnumber(L, extents.y_bearing);
    lua_setfield(L, -2, "y_bearing");

    lua_pushnumber(L, extents.width);
    lua_setfield(L, -2, "width");

    lua_pushnumber(L, extents.height);
    lua_setfield(L, -2, "height");
  } else {
    lua_pushnil(L);
  }

  return 1;
}

static int font_get_glyph_name(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t glyph = luaL_checkinteger(L, 2);

#define NAME_LEN 128
  char name[NAME_LEN];
  if (hb_font_get_glyph_name(*f, glyph, name, NAME_LEN))
    lua_pushstring(L, name);
  else
    lua_pushnil(L);
#undef NAME_LEN

  return 1;
}

static int font_get_glyph_from_name(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  const char *name = luaL_checkstring(L, 2);
  hb_codepoint_t glyph;

  if (hb_font_get_glyph_from_name(*f, name, -1, &glyph))
    lua_pushinteger(L, glyph);
  else
    lua_pushnil(L);

  return 1;
}

static int font_get_glyph_h_advance(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t glyph = luaL_checkinteger(L, 2);

  lua_pushinteger(L, hb_font_get_glyph_h_advance(*f, glyph));
  return 1;
}

static int font_get_glyph_v_advance(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t glyph = luaL_checkinteger(L, 2);

  lua_pushinteger(L, hb_font_get_glyph_v_advance(*f, glyph));
  return 1;
}

static int font_get_nominal_glyph(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t uni = luaL_checkinteger(L, 2);
  hb_codepoint_t glyph;

  if (hb_font_get_nominal_glyph(*f, uni, &glyph))
    lua_pushinteger(L, glyph);
  else
    lua_pushnil(L);

  return 1;
}

#if HB_VERSION_MAJOR >= 3
static int font_style_get_value(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  Tag *t = (Tag *)luaL_checkudata(L, 2, "harfbuzz.Tag");

  lua_pushnumber(L, hb_style_get_value(*f, *t));

  return 1;
}
#endif


static int font_destroy(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");

  hb_font_destroy(*f);
  return 0;
}

// The steps of an outline. They are collected here and not given to Lua at once, as an
// error in Lua must not leave the functions of HarfBuzz that call the callbacks.
typedef struct {
  const char *name;
  int count;
  float coords[6];
} DrawStep;

typedef struct {
  DrawStep *steps;
  unsigned int count;
  unsigned int size;
  int failed;
} Outline;

// The state of the iterator
typedef struct {
  unsigned int count;
  unsigned int next;
  DrawStep steps[1];
} OutlineIterator;

static void add_step(void *draw_data, const char *name, int count, const float *coords) {
  Outline *o = (Outline *)draw_data;
  DrawStep *step;
  int i;

  if (o->failed)
    return;

  if (o->count == o->size) {
    unsigned int size = o->size ? 2 * o->size : 64;
    DrawStep *steps = realloc(o->steps, size * sizeof(*steps));
    if (!steps) {
      o->failed = 1;
      return;
    }
    o->steps = steps;
    o->size = size;
  }

  step = &o->steps[o->count++];
  step->name = name;
  step->count = count;
  for (i = 0; i < count; i++)
    step->coords[i] = coords[i];
}

static void draw_move_to(hb_draw_funcs_t *funcs, void *draw_data, hb_draw_state_t *st,
                         float x, float y, void *user_data) {
  const float coords[] = { x, y };
  (void)funcs; (void)st; (void)user_data;
  add_step(draw_data, "move_to", 2, coords);
}

static void draw_line_to(hb_draw_funcs_t *funcs, void *draw_data, hb_draw_state_t *st,
                         float x, float y, void *user_data) {
  const float coords[] = { x, y };
  (void)funcs; (void)st; (void)user_data;
  add_step(draw_data, "line_to", 2, coords);
}

static void draw_quadratic_to(hb_draw_funcs_t *funcs, void *draw_data, hb_draw_state_t *st,
                              float cx, float cy, float x, float y, void *user_data) {
  const float coords[] = { cx, cy, x, y };
  (void)funcs; (void)st; (void)user_data;
  add_step(draw_data, "quadratic_to", 4, coords);
}

static void draw_cubic_to(hb_draw_funcs_t *funcs, void *draw_data, hb_draw_state_t *st,
                          float c1x, float c1y, float c2x, float c2y, float x, float y, void *user_data) {
  const float coords[] = { c1x, c1y, c2x, c2y, x, y };
  (void)funcs; (void)st; (void)user_data;
  add_step(draw_data, "cubic_to", 6, coords);
}

static void draw_close_path(hb_draw_funcs_t *funcs, void *draw_data, hb_draw_state_t *st, void *user_data) {
  (void)funcs; (void)st; (void)user_data;
  add_step(draw_data, "close_path", 0, NULL);
}

// Without a function for quadratic curves HarfBuzz makes them cubic
static hb_draw_funcs_t *new_draw_funcs(int quadratic) {
  hb_draw_funcs_t *funcs = hb_draw_funcs_create();

  hb_draw_funcs_set_move_to_func(funcs, draw_move_to, NULL, NULL);
  hb_draw_funcs_set_line_to_func(funcs, draw_line_to, NULL, NULL);
  if (quadratic)
    hb_draw_funcs_set_quadratic_to_func(funcs, draw_quadratic_to, NULL, NULL);
  hb_draw_funcs_set_cubic_to_func(funcs, draw_cubic_to, NULL, NULL);
  hb_draw_funcs_set_close_path_func(funcs, draw_close_path, NULL, NULL);
  hb_draw_funcs_make_immutable(funcs);

  return funcs;
}

static int next_step(lua_State *L) {
  OutlineIterator *it = (OutlineIterator *)lua_touserdata(L, lua_upvalueindex(1));
  const DrawStep *step;
  int i;

  if (it->next >= it->count)
    return 0;

  step = &it->steps[it->next++];
  lua_pushstring(L, step->name);
  for (i = 0; i < step->count; i++)
    lua_pushnumber(L, step->coords[i]);

  return step->count + 1;
}

static int font_draw_glyph(lua_State *L) {
  // Made at the first use, and kept
  static hb_draw_funcs_t *draw_funcs[2] = { NULL, NULL };
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t glyph = (hb_codepoint_t) luaL_checkinteger(L, 2);
  int quadratic = lua_toboolean(L, 3);
  Outline o = { NULL, 0, 0, 0 };
  OutlineIterator *it;

  if (!draw_funcs[quadratic])
    draw_funcs[quadratic] = new_draw_funcs(quadratic);

  hb_font_draw_glyph(*f, glyph, draw_funcs[quadratic], &o);
  if (o.failed) {
    free(o.steps);
    return luaL_error(L, "not enough memory");
  }

  it = (OutlineIterator *)lua_newuserdata(L, sizeof(*it) + o.count * sizeof(*o.steps));
  it->count = o.count;
  it->next = 0;
  if (o.count)
    memcpy(it->steps, o.steps, o.count * sizeof(*o.steps));
  free(o.steps);
  lua_pushcclosure(L, next_step, 1);

  return 1;
}

static int font_ot_color_glyph_get_png(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t gid = (hb_codepoint_t) luaL_checkinteger(L, 2);
  hb_blob_t* blob = hb_ot_color_glyph_reference_png(*f, gid);

  if (hb_blob_get_length(blob) != 0) {
    Blob *b = (Blob *)lua_newuserdata(L, sizeof(*b));
    luaL_getmetatable(L, "harfbuzz.Blob");
    lua_setmetatable(L, -2);

    *b = blob;
  } else {
    lua_pushnil(L);
  }

  return 1;
}

static int font_ot_metrics_get_position(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  Tag *t = (Tag *)luaL_checkudata(L, 2, "harfbuzz.Tag");
  hb_position_t result;

  if (hb_ot_metrics_get_position(*f, *t, &result))
    lua_pushinteger(L, result);
  else
    lua_pushnil(L);

  return 1;
}

static int font_ot_metrics_get_variation(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  Tag *t = (Tag *)luaL_checkudata(L, 2, "harfbuzz.Tag");

  lua_pushnumber(L, hb_ot_metrics_get_variation(*f, *t));

  return 1;
}

static int font_ot_metrics_get_x_variation(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  Tag *t = (Tag *)luaL_checkudata(L, 2, "harfbuzz.Tag");

  lua_pushinteger(L, hb_ot_metrics_get_x_variation(*f, *t));

  return 1;
}

static int font_ot_metrics_get_y_variation(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  Tag *t = (Tag *)luaL_checkudata(L, 2, "harfbuzz.Tag");

  lua_pushinteger(L, hb_ot_metrics_get_y_variation(*f, *t));

  return 1;
}

static int font_set_variations(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  unsigned int count = lua_gettop(L) - 1;
  if (count > 128)
    count = 128;
  Variation variations[128];
  for (unsigned int i = 0; i != count; i++)
    variations[i] = *(Variation *)luaL_checkudata(L, i + 2, "harfbuzz.Variation");

  hb_font_set_variations(*f, variations, count);
  return 0;
}

static int font_set_var_coords_design(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  unsigned int count = lua_gettop(L) - 1;
  if (count > 128)
    count = 128;
  float coords[128];
  for (unsigned int i = 0; i != count; i++)
    coords[i] = luaL_checknumber(L, i + 2);

  hb_font_set_var_coords_design(*f, coords, count);
  return 0;
}

static int font_set_var_coords_normalized(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  unsigned int count = lua_gettop(L) - 1;
  if (count > 128)
    count = 128;
  int coords[128];
  for (unsigned int i = 0; i != count; i++)
    coords[i] = luaL_checkinteger(L, i + 2);

  hb_font_set_var_coords_normalized(*f, coords, count);
  return 0;
}

static int font_set_var_named_instance(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  unsigned int instance = luaL_checkinteger(L, 2);

  hb_font_set_var_named_instance(*f, instance - 1);
  return 0;
}

static int font_get_var_coords_normalized(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  unsigned int count;
  const int *coords = hb_font_get_var_coords_normalized(*f, &count);
  for (unsigned int i = 0; i != count; i++)
    lua_pushinteger(L, coords[i]);
  return count;
}

static const struct luaL_Reg font_methods[] = {
  { "__gc", font_destroy },
  { "set_scale", font_set_scale },
  { "get_scale", font_get_scale },
  { "get_h_extents", font_get_h_extents },
  { "get_v_extents", font_get_v_extents },
  { "get_glyph_extents", font_get_glyph_extents },
  { "get_glyph_name", font_get_glyph_name },
  { "get_glyph_from_name", font_get_glyph_from_name },
  { "get_glyph_h_advance", font_get_glyph_h_advance },
  { "get_glyph_v_advance", font_get_glyph_v_advance },
  { "get_nominal_glyph", font_get_nominal_glyph },
#if HB_VERSION_MAJOR >= 3
  { "style_get_value", font_style_get_value },
#endif
  { "draw_glyph", font_draw_glyph },
  { "ot_color_glyph_get_png", font_ot_color_glyph_get_png },
  { "ot_metrics_get_position", font_ot_metrics_get_position },
  { "ot_metrics_get_variation", font_ot_metrics_get_variation },
  { "ot_metrics_get_x_variation", font_ot_metrics_get_x_variation },
  { "ot_metrics_get_y_variation", font_ot_metrics_get_y_variation },
  { "set_variations", font_set_variations },
  { "set_var_coords_design", font_set_var_coords_design },
  { "set_var_coords_normalized", font_set_var_coords_normalized },
  { "set_var_named_instance", font_set_var_named_instance },
  { "get_var_coords_normalized", font_get_var_coords_normalized },
  { NULL, NULL }
};

static const struct luaL_Reg font_functions[] = {
  { "new", font_new },
  { NULL,  NULL }
};

int register_font(lua_State *L) {
  return register_class(L, "harfbuzz.Font", font_methods, font_functions, NULL);
}
