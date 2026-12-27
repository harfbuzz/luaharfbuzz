#include "luaharfbuzzsubset.h"

static int subset_input_new(lua_State *L) {
  SubsetInput *ud;
  hb_subset_input_t *input;
  input = hb_subset_input_create_or_fail();
  if (input == NULL) {
    lua_pushnil(L);
  } else {
    ud = (SubsetInput *)lua_newuserdata(L, sizeof(hb_subset_input_t *));
    *ud = input;
    luaL_getmetatable(L, "harfbuzz.SubsetInput");
    lua_setmetatable(L, -2);
  }
  return 1;
}

// hb_subset_input_pin_axis_location
static int subset_input_pin_axis_location(lua_State *L) {
  // arguments: input, face, tag, value
  SubsetInput *input = (SubsetInput *)luaL_checkudata(L, 1, "harfbuzz.SubsetInput");
  Face *face = (Face *)luaL_checkudata(L, 2, "harfbuzz.Face");
  if (*face == NULL) {
    lua_pushboolean(L, 0);
    return 1;
  }

  Tag *tag = (Tag *)luaL_checkudata(L, 3, "harfbuzz.Tag");
  lua_Number value = luaL_checknumber(L, 4);
  hb_bool_t ok = hb_subset_input_pin_axis_location(*input, *face, *tag, value);
  lua_pushboolean(L, ok);
  return 1;
}

// hb_subset_input_keep_everything
static int subset_input_keep_everything(lua_State *L) {
  // arguments: input only
  SubsetInput *input = (SubsetInput *)luaL_checkudata(L, 1, "harfbuzz.SubsetInput");
  hb_subset_input_keep_everything(*input);
  return 0;
}


static int subset_input_unicode_set(lua_State *L) {
  SubsetInput *input = (SubsetInput *)luaL_checkudata(L, 1, "harfbuzz.SubsetInput");
  hb_set_t *unicode_set = hb_subset_input_unicode_set(*input);
  if (unicode_set == NULL) {
    lua_pushnil(L);
  } else {
    // add metatable for hb_set_t
    hb_set_t **ud = (hb_set_t **)lua_newuserdata(L, sizeof(hb_set_t *));
    *ud = unicode_set;
    luaL_getmetatable(L, "harfbuzz.Set");
    lua_setmetatable(L, -2);
  }
  return 1;
}

// hb_subset_input_get_flags
static int subset_input_get_flags(lua_State *L) {
  SubsetInput *input = (SubsetInput *)luaL_checkudata(L, 1, "harfbuzz.SubsetInput");
  lua_pushinteger(L, hb_subset_input_get_flags(*input));
  return 1;
}

// hb_subset_input_set_flags
static int subset_input_set_flags(lua_State *L) {
  SubsetInput *input = (SubsetInput *)luaL_checkudata(L, 1, "harfbuzz.SubsetInput");
  hb_subset_input_set_flags(*input, (unsigned int) luaL_checkinteger(L, 2));
  return 0;
}

// subset_input_destroy
static int subset_input_destroy(lua_State *L) {
  SubsetInput *input = (SubsetInput *)luaL_checkudata(L, 1, "harfbuzz.SubsetInput");
  hb_subset_input_destroy(*input);
  return 0;
}

static const struct luaL_Reg subset_methods[] = {
    {"__gc", subset_input_destroy},
    {"unicode_set", subset_input_unicode_set},
    {"pin_axis_location", subset_input_pin_axis_location},
    {"keep_everything", subset_input_keep_everything},
    {"get_flags", subset_input_get_flags},
    {"set_flags", subset_input_set_flags},
    {NULL, NULL}};

static const struct luaL_Reg subset_functions[] = {
    {"new", subset_input_new},
    {NULL, NULL}};

static const struct luahb_constant_t subset_constants[] = {
    {"FLAGS_DEFAULT", HB_SUBSET_FLAGS_DEFAULT},
    {"FLAGS_NO_HINTING", HB_SUBSET_FLAGS_NO_HINTING},
    {"FLAGS_RETAIN_GIDS", HB_SUBSET_FLAGS_RETAIN_GIDS},
    {"FLAGS_DESUBROUTINIZE", HB_SUBSET_FLAGS_DESUBROUTINIZE},
    {"FLAGS_NAME_LEGACY", HB_SUBSET_FLAGS_NAME_LEGACY},
    {"FLAGS_SET_OVERLAPS_FLAG", HB_SUBSET_FLAGS_SET_OVERLAPS_FLAG},
    {"FLAGS_PASSTHROUGH_UNRECOGNIZED", HB_SUBSET_FLAGS_PASSTHROUGH_UNRECOGNIZED},
    {"FLAGS_NOTDEF_OUTLINE", HB_SUBSET_FLAGS_NOTDEF_OUTLINE},
    {"FLAGS_GLYPH_NAMES", HB_SUBSET_FLAGS_GLYPH_NAMES},
    {"FLAGS_NO_PRUNE_UNICODE_RANGES", HB_SUBSET_FLAGS_NO_PRUNE_UNICODE_RANGES},
#if HB_VERSION_ATLEAST(7, 2, 0)
    {"FLAGS_NO_LAYOUT_CLOSURE", HB_SUBSET_FLAGS_NO_LAYOUT_CLOSURE},
#endif
#if HB_VERSION_ATLEAST(8, 5, 0)
    {"FLAGS_OPTIMIZE_IUP_DELTAS", HB_SUBSET_FLAGS_OPTIMIZE_IUP_DELTAS},
#endif
#if HB_VERSION_ATLEAST(11, 1, 0)
    {"FLAGS_NO_BIDI_CLOSURE", HB_SUBSET_FLAGS_NO_BIDI_CLOSURE},
#endif
#if HB_VERSION_ATLEAST(13, 0, 0)
    {"FLAGS_DOWNGRADE_CFF2", HB_SUBSET_FLAGS_DOWNGRADE_CFF2},
#endif
#if HB_VERSION_ATLEAST(14, 3, 0)
    {"FLAGS_CFF_IDENTITY_CHARSET", HB_SUBSET_FLAGS_CFF_IDENTITY_CHARSET},
#endif
    {NULL, 0}};

int register_subset_input(lua_State *L) {
  return register_class(L, "harfbuzz.SubsetInput", subset_methods, subset_functions,
                        subset_constants);
}
