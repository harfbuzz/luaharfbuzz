#include "luaharfbuzz.h"

/* Size of static arrays we use to avoid heap allocating memory when reading
 * data from HarfBuzz. */
#define STATIC_ARRAY_SIZE 128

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

static int font_ot_math_get_constant(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_ot_math_constant_t constant = (hb_ot_math_constant_t) luaL_checkinteger(L, 2);

  lua_pushinteger(L, hb_ot_math_get_constant(*f, constant));
  return 1;
}

static int font_ot_math_get_glyph_italics_correction(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t gid = (hb_codepoint_t) luaL_checkinteger(L, 2);

  lua_pushinteger(L, hb_ot_math_get_glyph_italics_correction(*f, gid));
  return 1;
}

static int font_ot_math_get_glyph_top_accent_attachment(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t gid = (hb_codepoint_t) luaL_checkinteger(L, 2);

  lua_pushinteger(L, hb_ot_math_get_glyph_top_accent_attachment(*f, gid));
  return 1;
}

static int font_ot_math_get_glyph_kerning(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t gid = (hb_codepoint_t) luaL_checkinteger(L, 2);
  hb_ot_math_kern_t kern = (hb_ot_math_kern_t) luaL_checkinteger(L, 3);
  hb_position_t correction_height = (hb_position_t) luaL_checkinteger(L, 4);

  lua_pushinteger(L, hb_ot_math_get_glyph_kerning(*f, gid, kern, correction_height));
  return 1;
}

static int font_ot_math_get_glyph_kernings(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t gid = (hb_codepoint_t) luaL_checkinteger(L, 2);
  hb_ot_math_kern_t kern = (hb_ot_math_kern_t) luaL_checkinteger(L, 3);

  hb_ot_math_kern_entry_t entries[STATIC_ARRAY_SIZE];
  unsigned int count = hb_ot_math_get_glyph_kernings(*f, gid, kern, 0, NULL, NULL);

  if (count) {
    unsigned int i = 0, offset = 0;
    lua_createtable(L, count, 0);
    do {
      count = STATIC_ARRAY_SIZE;
      hb_ot_math_get_glyph_kernings(*f, gid, kern, offset, &count, entries);
      for (i = 0; i < count; i++) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, entries[i].max_correction_height);
        lua_setfield(L, -2, "max_correction_height");
        lua_pushinteger(L, entries[i].kern_value);
        lua_setfield(L, -2, "kern_value");
        lua_rawseti(L, -2, offset + i + 1);
      }
      offset += count;
    } while (count == STATIC_ARRAY_SIZE);
  } else {
    lua_pushnil(L);
  }

  return 1;
}

static int font_ot_math_get_glyph_variants(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t gid = (hb_codepoint_t) luaL_checkinteger(L, 2);
  Direction *dir = (Direction *)luaL_checkudata(L, 3, "harfbuzz.Direction");

  hb_ot_math_glyph_variant_t variants[STATIC_ARRAY_SIZE];
  unsigned int count = hb_ot_math_get_glyph_variants(*f, gid, *dir, 0, NULL, NULL);

  if (count) {
    unsigned int i = 0, offset = 0;
    lua_createtable(L, count, 0);
    do {
      count = STATIC_ARRAY_SIZE;
      hb_ot_math_get_glyph_variants(*f, gid, *dir, offset, &count, variants);
      for (i = 0; i < count; i++) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, variants[i].glyph);
        lua_setfield(L, -2, "glyph");
        lua_pushinteger(L, variants[i].advance);
        lua_setfield(L, -2, "advance");
        lua_rawseti(L, -2, offset + i + 1);
      }
      offset += count;
    } while (count == STATIC_ARRAY_SIZE);
  } else {
    lua_pushnil(L);
  }

  return 1;
}

static int font_ot_math_get_min_connector_overlap(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  Direction *dir = (Direction *)luaL_checkudata(L, 2, "harfbuzz.Direction");

  lua_pushinteger(L, hb_ot_math_get_min_connector_overlap(*f, *dir));
  return 1;
}

static int font_ot_math_get_glyph_assembly(lua_State *L) {
  Font *f = (Font *)luaL_checkudata(L, 1, "harfbuzz.Font");
  hb_codepoint_t gid = (hb_codepoint_t) luaL_checkinteger(L, 2);
  Direction *dir = (Direction *)luaL_checkudata(L, 3, "harfbuzz.Direction");

  hb_ot_math_glyph_part_t parts[STATIC_ARRAY_SIZE];
  hb_position_t italics_correction = 0;
  unsigned int count = hb_ot_math_get_glyph_assembly(*f, gid, *dir, 0, NULL, NULL, &italics_correction);

  if (count) {
    unsigned int i = 0, offset = 0;
    lua_createtable(L, count, 0);
    do {
      count = STATIC_ARRAY_SIZE;
      hb_ot_math_get_glyph_assembly(*f, gid, *dir, offset, &count, parts, NULL);
      for (i = 0; i < count; i++) {
        lua_createtable(L, 0, 5);
        lua_pushinteger(L, parts[i].glyph);
        lua_setfield(L, -2, "glyph");
        lua_pushinteger(L, parts[i].start_connector_length);
        lua_setfield(L, -2, "start_connector_length");
        lua_pushinteger(L, parts[i].end_connector_length);
        lua_setfield(L, -2, "end_connector_length");
        lua_pushinteger(L, parts[i].full_advance);
        lua_setfield(L, -2, "full_advance");
        lua_pushinteger(L, parts[i].flags);
        lua_setfield(L, -2, "flags");
        lua_rawseti(L, -2, offset + i + 1);
      }
      offset += count;
    } while (count == STATIC_ARRAY_SIZE);
  } else {
    lua_pushnil(L);
  }

  lua_pushinteger(L, italics_correction);
  return 2;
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
  { "ot_color_glyph_get_png", font_ot_color_glyph_get_png },
  { "ot_metrics_get_position", font_ot_metrics_get_position },
  { "ot_metrics_get_variation", font_ot_metrics_get_variation },
  { "ot_metrics_get_x_variation", font_ot_metrics_get_x_variation },
  { "ot_metrics_get_y_variation", font_ot_metrics_get_y_variation },
  { "ot_math_get_constant", font_ot_math_get_constant },
  { "ot_math_get_glyph_italics_correction", font_ot_math_get_glyph_italics_correction },
  { "ot_math_get_glyph_top_accent_attachment", font_ot_math_get_glyph_top_accent_attachment },
  { "ot_math_get_glyph_kerning", font_ot_math_get_glyph_kerning },
  { "ot_math_get_glyph_kernings", font_ot_math_get_glyph_kernings },
  { "ot_math_get_glyph_variants", font_ot_math_get_glyph_variants },
  { "ot_math_get_min_connector_overlap", font_ot_math_get_min_connector_overlap },
  { "ot_math_get_glyph_assembly", font_ot_math_get_glyph_assembly },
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
