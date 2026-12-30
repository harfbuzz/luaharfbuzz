#include "luaharfbuzz.h"

static const struct luahb_constant_t ot_constants[] = {
  { "NAME_ID_COPYRIGHT",             HB_OT_NAME_ID_COPYRIGHT },
  { "NAME_ID_FONT_FAMILY",           HB_OT_NAME_ID_FONT_FAMILY },
  { "NAME_ID_FONT_SUBFAMILY",        HB_OT_NAME_ID_FONT_SUBFAMILY },
  { "NAME_ID_UNIQUE_ID",             HB_OT_NAME_ID_UNIQUE_ID },
  { "NAME_ID_FULL_NAME",             HB_OT_NAME_ID_FULL_NAME },
  { "NAME_ID_VERSION_STRING",        HB_OT_NAME_ID_VERSION_STRING },
  { "NAME_ID_POSTSCRIPT_NAME",       HB_OT_NAME_ID_POSTSCRIPT_NAME },
  { "NAME_ID_TRADEMARK",             HB_OT_NAME_ID_TRADEMARK },
  { "NAME_ID_MANUFACTURER",          HB_OT_NAME_ID_MANUFACTURER },
  { "NAME_ID_DESIGNER",              HB_OT_NAME_ID_DESIGNER },
  { "NAME_ID_DESCRIPTION",           HB_OT_NAME_ID_DESCRIPTION },
  { "NAME_ID_VENDOR_URL",            HB_OT_NAME_ID_VENDOR_URL },
  { "NAME_ID_DESIGNER_URL",          HB_OT_NAME_ID_DESIGNER_URL },
  { "NAME_ID_LICENSE",               HB_OT_NAME_ID_LICENSE },
  { "NAME_ID_LICENSE_URL",           HB_OT_NAME_ID_LICENSE_URL },
  { "NAME_ID_TYPOGRAPHIC_FAMILY",    HB_OT_NAME_ID_TYPOGRAPHIC_FAMILY },
  { "NAME_ID_TYPOGRAPHIC_SUBFAMILY", HB_OT_NAME_ID_TYPOGRAPHIC_SUBFAMILY },
  { "NAME_ID_MAC_FULL_NAME",         HB_OT_NAME_ID_MAC_FULL_NAME },
  { "NAME_ID_SAMPLE_TEXT",           HB_OT_NAME_ID_SAMPLE_TEXT },
  { "NAME_ID_CID_FINDFONT_NAME",     HB_OT_NAME_ID_CID_FINDFONT_NAME },
  { "NAME_ID_WWS_FAMILY",            HB_OT_NAME_ID_WWS_FAMILY },
  { "NAME_ID_WWS_SUBFAMILY",         HB_OT_NAME_ID_WWS_SUBFAMILY },
  { "NAME_ID_LIGHT_BACKGROUND",      HB_OT_NAME_ID_LIGHT_BACKGROUND },
  { "NAME_ID_DARK_BACKGROUND",       HB_OT_NAME_ID_DARK_BACKGROUND },
  { "NAME_ID_VARIATIONS_PS_PREFIX",  HB_OT_NAME_ID_VARIATIONS_PS_PREFIX },
  { "NAME_ID_INVALID",               HB_OT_NAME_ID_INVALID },
  { "LAYOUT_NO_SCRIPT_INDEX",        HB_OT_LAYOUT_NO_SCRIPT_INDEX },
  { "LAYOUT_NO_FEATURE_INDEX",       HB_OT_LAYOUT_NO_FEATURE_INDEX },
  { "LAYOUT_DEFAULT_LANGUAGE_INDEX", HB_OT_LAYOUT_DEFAULT_LANGUAGE_INDEX },
  { "LAYOUT_NO_VARIATIONS_INDEX",    HB_OT_LAYOUT_NO_VARIATIONS_INDEX },
  { "LAYOUT_GLYPH_CLASS_UNCLASSIFIED", HB_OT_LAYOUT_GLYPH_CLASS_UNCLASSIFIED },
  { "LAYOUT_GLYPH_CLASS_BASE_GLYPH",   HB_OT_LAYOUT_GLYPH_CLASS_BASE_GLYPH },
  { "LAYOUT_GLYPH_CLASS_LIGATURE",     HB_OT_LAYOUT_GLYPH_CLASS_LIGATURE },
  { "LAYOUT_GLYPH_CLASS_MARK",         HB_OT_LAYOUT_GLYPH_CLASS_MARK },
  { "LAYOUT_GLYPH_CLASS_COMPONENT",    HB_OT_LAYOUT_GLYPH_CLASS_COMPONENT },
  { NULL, 0 }
};

static void push_tag(lua_State *L, hb_tag_t tag) {
  Tag *tp = (Tag *)lua_newuserdata(L, sizeof(*tp));
  luaL_getmetatable(L, "harfbuzz.Tag");
  lua_setmetatable(L, -2);
  *tp = tag;
}

static void push_script(lua_State *L, hb_script_t script) {
  Script *sp = (Script *)lua_newuserdata(L, sizeof(*sp));
  luaL_getmetatable(L, "harfbuzz.Script");
  lua_setmetatable(L, -2);
  *sp = script;
}

static void push_language(lua_State *L, hb_language_t language) {
  Language *lp = (Language *)lua_newuserdata(L, sizeof(*lp));
  luaL_getmetatable(L, "harfbuzz.Language");
  lua_setmetatable(L, -2);
  *lp = language;
}

static void push_tags(lua_State *L, const hb_tag_t *tags, unsigned int count) {
  unsigned int i;

  if (!count) {
    lua_pushnil(L);
    return;
  }

  lua_createtable(L, count, 0);
  for (i = 0; i < count; i++) {
    push_tag(L, tags[i]);
    lua_rawseti(L, -2, i + 1);
  }
}

static int ot_tags_from_script_and_language(lua_State *L) {
  Script *script = (Script *)luaL_checkudata(L, 1, "harfbuzz.Script");
  Language *language = (Language *)luaL_checkudata(L, 2, "harfbuzz.Language");
  hb_tag_t script_tags[HB_OT_MAX_TAGS_PER_SCRIPT];
  hb_tag_t language_tags[HB_OT_MAX_TAGS_PER_LANGUAGE];
  unsigned int script_count = HB_OT_MAX_TAGS_PER_SCRIPT;
  unsigned int language_count = HB_OT_MAX_TAGS_PER_LANGUAGE;

  hb_ot_tags_from_script_and_language(*script, *language, &script_count, script_tags, &language_count, language_tags);

  push_tags(L, script_tags, script_count);
  push_tags(L, language_tags, language_count);
  return 2;
}

static int ot_tag_to_script(lua_State *L) {
  Tag *tag = (Tag *)luaL_checkudata(L, 1, "harfbuzz.Tag");

  push_script(L, hb_ot_tag_to_script(*tag));
  return 1;
}

static int ot_tag_to_language(lua_State *L) {
  Tag *tag = (Tag *)luaL_checkudata(L, 1, "harfbuzz.Tag");

  push_language(L, hb_ot_tag_to_language(*tag));
  return 1;
}

static int ot_tags_to_script_and_language(lua_State *L) {
  Tag *script_tag = (Tag *)luaL_checkudata(L, 1, "harfbuzz.Tag");
  Tag *language_tag = (Tag *)luaL_checkudata(L, 2, "harfbuzz.Tag");
  hb_script_t script;
  hb_language_t language;

  hb_ot_tags_to_script_and_language(*script_tag, *language_tag, &script, &language);

  push_script(L, script);
  push_language(L, language);
  return 2;
}

static int ot_layout_get_horizontal_baseline_tag_for_script(lua_State *L) {
  Script *script = (Script *)luaL_checkudata(L, 1, "harfbuzz.Script");

  push_tag(L, (hb_tag_t) hb_ot_layout_get_horizontal_baseline_tag_for_script(*script));
  return 1;
}

static const struct luaL_Reg ot_methods[] = {
  { NULL, NULL }
};

static const struct luaL_Reg ot_functions[] = {
  { "tags_from_script_and_language", ot_tags_from_script_and_language },
  { "tag_to_script", ot_tag_to_script },
  { "tag_to_language", ot_tag_to_language },
  { "tags_to_script_and_language", ot_tags_to_script_and_language },
  { "layout_get_horizontal_baseline_tag_for_script", ot_layout_get_horizontal_baseline_tag_for_script },
  { NULL,  NULL }
};

int register_ot(lua_State *L) {
  return register_class(L, "harfbuzz.ot", ot_methods, ot_functions, ot_constants);
}
