#include <tree_sitter/parser.h>

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif

#define LANGUAGE_VERSION 14
#define STATE_COUNT 74
#define LARGE_STATE_COUNT 2
#define SYMBOL_COUNT 44
#define ALIAS_COUNT 0
#define TOKEN_COUNT 24
#define EXTERNAL_TOKEN_COUNT 2
#define FIELD_COUNT 13
#define MAX_ALIAS_SEQUENCE_LENGTH 7
#define PRODUCTION_ID_COUNT 16

enum {
  anon_sym_COLON = 1,
  anon_sym_LPAREN = 2,
  anon_sym_RPAREN = 3,
  anon_sym_DASH = 4,
  anon_sym_DOT = 5,
  anon_sym_AT = 6,
  anon_sym_RBRACK = 7,
  anon_sym_EQ = 8,
  anon_sym_TILDE = 9,
  anon_sym_LT = 10,
  anon_sym_GT = 11,
  anon_sym_LBRACE = 12,
  anon_sym_RBRACE = 13,
  sym_string_value = 14,
  sym_line_value = 15,
  aux_sym_identifier_token1 = 16,
  sym_sofa_route = 17,
  sym_path_suffix = 18,
  anon_sym_COLON_COLON = 19,
  sym_comment = 20,
  sym_newline = 21,
  sym_raw_content = 22,
  sym_template = 23,
  sym_source_file = 24,
  sym_assist_entry = 25,
  sym_node = 26,
  sym_data = 27,
  sym_connection = 28,
  sym_path = 29,
  sym_attribute_modifier = 30,
  sym_text_field = 31,
  sym_attribute_set = 32,
  sym_attribute_connection = 33,
  sym_attribute_proxy_in = 34,
  sym_attribute_proxy_out = 35,
  sym_attribute_plex_in = 36,
  sym_attribute_plex_out = 37,
  sym_identifier = 38,
  sym_namespace = 39,
  sym_type_identifier = 40,
  aux_sym_source_file_repeat1 = 41,
  aux_sym_node_repeat1 = 42,
  aux_sym_type_identifier_repeat1 = 43,
};

static const char * const ts_symbol_names[] = {
  [ts_builtin_sym_end] = "end",
  [anon_sym_COLON] = ":",
  [anon_sym_LPAREN] = "(",
  [anon_sym_RPAREN] = ")",
  [anon_sym_DASH] = "-",
  [anon_sym_DOT] = ".",
  [anon_sym_AT] = "@",
  [anon_sym_RBRACK] = "]",
  [anon_sym_EQ] = "=",
  [anon_sym_TILDE] = "~",
  [anon_sym_LT] = "<",
  [anon_sym_GT] = ">",
  [anon_sym_LBRACE] = "{",
  [anon_sym_RBRACE] = "}",
  [sym_string_value] = "string_value",
  [sym_line_value] = "line_value",
  [aux_sym_identifier_token1] = "identifier_token1",
  [sym_sofa_route] = "sofa_route",
  [sym_path_suffix] = "path_suffix",
  [anon_sym_COLON_COLON] = "::",
  [sym_comment] = "comment",
  [sym_newline] = "newline",
  [sym_raw_content] = "raw_content",
  [sym_template] = "template",
  [sym_source_file] = "source_file",
  [sym_assist_entry] = "assist_entry",
  [sym_node] = "node",
  [sym_data] = "data",
  [sym_connection] = "connection",
  [sym_path] = "path",
  [sym_attribute_modifier] = "attribute_modifier",
  [sym_text_field] = "text_field",
  [sym_attribute_set] = "attribute_set",
  [sym_attribute_connection] = "attribute_connection",
  [sym_attribute_proxy_in] = "attribute_proxy_in",
  [sym_attribute_proxy_out] = "attribute_proxy_out",
  [sym_attribute_plex_in] = "attribute_plex_in",
  [sym_attribute_plex_out] = "attribute_plex_out",
  [sym_identifier] = "identifier",
  [sym_namespace] = "namespace",
  [sym_type_identifier] = "type_identifier",
  [aux_sym_source_file_repeat1] = "source_file_repeat1",
  [aux_sym_node_repeat1] = "node_repeat1",
  [aux_sym_type_identifier_repeat1] = "type_identifier_repeat1",
};

static const TSSymbol ts_symbol_map[] = {
  [ts_builtin_sym_end] = ts_builtin_sym_end,
  [anon_sym_COLON] = anon_sym_COLON,
  [anon_sym_LPAREN] = anon_sym_LPAREN,
  [anon_sym_RPAREN] = anon_sym_RPAREN,
  [anon_sym_DASH] = anon_sym_DASH,
  [anon_sym_DOT] = anon_sym_DOT,
  [anon_sym_AT] = anon_sym_AT,
  [anon_sym_RBRACK] = anon_sym_RBRACK,
  [anon_sym_EQ] = anon_sym_EQ,
  [anon_sym_TILDE] = anon_sym_TILDE,
  [anon_sym_LT] = anon_sym_LT,
  [anon_sym_GT] = anon_sym_GT,
  [anon_sym_LBRACE] = anon_sym_LBRACE,
  [anon_sym_RBRACE] = anon_sym_RBRACE,
  [sym_string_value] = sym_string_value,
  [sym_line_value] = sym_line_value,
  [aux_sym_identifier_token1] = aux_sym_identifier_token1,
  [sym_sofa_route] = sym_sofa_route,
  [sym_path_suffix] = sym_path_suffix,
  [anon_sym_COLON_COLON] = anon_sym_COLON_COLON,
  [sym_comment] = sym_comment,
  [sym_newline] = sym_newline,
  [sym_raw_content] = sym_raw_content,
  [sym_template] = sym_template,
  [sym_source_file] = sym_source_file,
  [sym_assist_entry] = sym_assist_entry,
  [sym_node] = sym_node,
  [sym_data] = sym_data,
  [sym_connection] = sym_connection,
  [sym_path] = sym_path,
  [sym_attribute_modifier] = sym_attribute_modifier,
  [sym_text_field] = sym_text_field,
  [sym_attribute_set] = sym_attribute_set,
  [sym_attribute_connection] = sym_attribute_connection,
  [sym_attribute_proxy_in] = sym_attribute_proxy_in,
  [sym_attribute_proxy_out] = sym_attribute_proxy_out,
  [sym_attribute_plex_in] = sym_attribute_plex_in,
  [sym_attribute_plex_out] = sym_attribute_plex_out,
  [sym_identifier] = sym_identifier,
  [sym_namespace] = sym_namespace,
  [sym_type_identifier] = sym_type_identifier,
  [aux_sym_source_file_repeat1] = aux_sym_source_file_repeat1,
  [aux_sym_node_repeat1] = aux_sym_node_repeat1,
  [aux_sym_type_identifier_repeat1] = aux_sym_type_identifier_repeat1,
};

static const TSSymbolMetadata ts_symbol_metadata[] = {
  [ts_builtin_sym_end] = {
    .visible = false,
    .named = true,
  },
  [anon_sym_COLON] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LPAREN] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_RPAREN] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DASH] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_DOT] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_AT] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_RBRACK] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_EQ] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_TILDE] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LT] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_GT] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_LBRACE] = {
    .visible = true,
    .named = false,
  },
  [anon_sym_RBRACE] = {
    .visible = true,
    .named = false,
  },
  [sym_string_value] = {
    .visible = true,
    .named = true,
  },
  [sym_line_value] = {
    .visible = true,
    .named = true,
  },
  [aux_sym_identifier_token1] = {
    .visible = false,
    .named = false,
  },
  [sym_sofa_route] = {
    .visible = true,
    .named = true,
  },
  [sym_path_suffix] = {
    .visible = true,
    .named = true,
  },
  [anon_sym_COLON_COLON] = {
    .visible = true,
    .named = false,
  },
  [sym_comment] = {
    .visible = true,
    .named = true,
  },
  [sym_newline] = {
    .visible = true,
    .named = true,
  },
  [sym_raw_content] = {
    .visible = true,
    .named = true,
  },
  [sym_template] = {
    .visible = true,
    .named = true,
  },
  [sym_source_file] = {
    .visible = true,
    .named = true,
  },
  [sym_assist_entry] = {
    .visible = true,
    .named = true,
  },
  [sym_node] = {
    .visible = true,
    .named = true,
  },
  [sym_data] = {
    .visible = true,
    .named = true,
  },
  [sym_connection] = {
    .visible = true,
    .named = true,
  },
  [sym_path] = {
    .visible = true,
    .named = true,
  },
  [sym_attribute_modifier] = {
    .visible = true,
    .named = true,
  },
  [sym_text_field] = {
    .visible = true,
    .named = true,
  },
  [sym_attribute_set] = {
    .visible = true,
    .named = true,
  },
  [sym_attribute_connection] = {
    .visible = true,
    .named = true,
  },
  [sym_attribute_proxy_in] = {
    .visible = true,
    .named = true,
  },
  [sym_attribute_proxy_out] = {
    .visible = true,
    .named = true,
  },
  [sym_attribute_plex_in] = {
    .visible = true,
    .named = true,
  },
  [sym_attribute_plex_out] = {
    .visible = true,
    .named = true,
  },
  [sym_identifier] = {
    .visible = true,
    .named = true,
  },
  [sym_namespace] = {
    .visible = true,
    .named = true,
  },
  [sym_type_identifier] = {
    .visible = true,
    .named = true,
  },
  [aux_sym_source_file_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_node_repeat1] = {
    .visible = false,
    .named = false,
  },
  [aux_sym_type_identifier_repeat1] = {
    .visible = false,
    .named = false,
  },
};

enum {
  field_attribute = 1,
  field_class = 2,
  field_identifier = 3,
  field_line_value = 4,
  field_parser = 5,
  field_path = 6,
  field_path_attribute = 7,
  field_path_node = 8,
  field_raw_content = 9,
  field_raw_value = 10,
  field_string_value = 11,
  field_template = 12,
  field_type = 13,
};

static const char * const ts_field_names[] = {
  [0] = NULL,
  [field_attribute] = "attribute",
  [field_class] = "class",
  [field_identifier] = "identifier",
  [field_line_value] = "line_value",
  [field_parser] = "parser",
  [field_path] = "path",
  [field_path_attribute] = "path_attribute",
  [field_path_node] = "path_node",
  [field_raw_content] = "raw_content",
  [field_raw_value] = "raw_value",
  [field_string_value] = "string_value",
  [field_template] = "template",
  [field_type] = "type",
};

static const TSFieldMapSlice ts_field_map_slices[PRODUCTION_ID_COUNT] = {
  [1] = {.index = 0, .length = 1},
  [2] = {.index = 1, .length = 1},
  [3] = {.index = 2, .length = 2},
  [4] = {.index = 4, .length = 2},
  [5] = {.index = 6, .length = 1},
  [6] = {.index = 7, .length = 2},
  [7] = {.index = 9, .length = 2},
  [8] = {.index = 11, .length = 1},
  [9] = {.index = 12, .length = 2},
  [10] = {.index = 14, .length = 2},
  [11] = {.index = 16, .length = 2},
  [12] = {.index = 18, .length = 2},
  [13] = {.index = 20, .length = 2},
  [14] = {.index = 22, .length = 2},
  [15] = {.index = 24, .length = 2},
};

static const TSFieldMapEntry ts_field_map_entries[] = {
  [0] =
    {field_path_node, 0},
  [1] =
    {field_class, 0},
  [2] =
    {field_path_attribute, 2},
    {field_path_node, 0},
  [4] =
    {field_identifier, 0},
    {field_type, 2},
  [6] =
    {field_class, 1},
  [7] =
    {field_class, 0},
    {field_template, 1},
  [9] =
    {field_identifier, 0},
    {field_type, 3},
  [11] =
    {field_raw_content, 0},
  [12] =
    {field_class, 1},
    {field_template, 2},
  [14] =
    {field_attribute, 1},
    {field_identifier, 3},
  [16] =
    {field_attribute, 1},
    {field_string_value, 3},
  [18] =
    {field_attribute, 1},
    {field_line_value, 3},
  [20] =
    {field_attribute, 1},
    {field_path, 3},
  [22] =
    {field_parser, 1},
    {field_raw_content, 2},
  [24] =
    {field_attribute, 1},
    {field_raw_value, 3},
};

static const TSSymbol ts_alias_sequences[PRODUCTION_ID_COUNT][MAX_ALIAS_SEQUENCE_LENGTH] = {
  [0] = {0},
};

static const uint16_t ts_non_terminal_alias_map[] = {
  0,
};

static const TSStateId ts_primary_state_ids[STATE_COUNT] = {
  [0] = 0,
  [1] = 1,
  [2] = 2,
  [3] = 3,
  [4] = 4,
  [5] = 5,
  [6] = 6,
  [7] = 7,
  [8] = 8,
  [9] = 9,
  [10] = 10,
  [11] = 11,
  [12] = 12,
  [13] = 9,
  [14] = 14,
  [15] = 15,
  [16] = 16,
  [17] = 17,
  [18] = 18,
  [19] = 19,
  [20] = 19,
  [21] = 21,
  [22] = 22,
  [23] = 23,
  [24] = 24,
  [25] = 25,
  [26] = 26,
  [27] = 22,
  [28] = 28,
  [29] = 29,
  [30] = 30,
  [31] = 31,
  [32] = 32,
  [33] = 33,
  [34] = 34,
  [35] = 35,
  [36] = 31,
  [37] = 37,
  [38] = 37,
  [39] = 39,
  [40] = 40,
  [41] = 41,
  [42] = 42,
  [43] = 43,
  [44] = 44,
  [45] = 45,
  [46] = 46,
  [47] = 47,
  [48] = 48,
  [49] = 49,
  [50] = 50,
  [51] = 51,
  [52] = 52,
  [53] = 53,
  [54] = 54,
  [55] = 55,
  [56] = 56,
  [57] = 57,
  [58] = 58,
  [59] = 59,
  [60] = 60,
  [61] = 61,
  [62] = 62,
  [63] = 16,
  [64] = 64,
  [65] = 65,
  [66] = 66,
  [67] = 67,
  [68] = 47,
  [69] = 43,
  [70] = 9,
  [71] = 66,
  [72] = 50,
  [73] = 44,
};

static bool ts_lex(TSLexer *lexer, TSStateId state) {
  START_LEXER();
  eof = lexer->eof(lexer);
  switch (state) {
    case 0:
      if (eof) ADVANCE(10);
      if (lookahead == '"') ADVANCE(2);
      if (lookahead == '(') ADVANCE(13);
      if (lookahead == ')') ADVANCE(14);
      if (lookahead == '-') ADVANCE(15);
      if (lookahead == '.') ADVANCE(16);
      if (lookahead == '/') ADVANCE(31);
      if (lookahead == ':') ADVANCE(12);
      if (lookahead == '<') ADVANCE(21);
      if (lookahead == '=') ADVANCE(19);
      if (lookahead == '>') ADVANCE(22);
      if (lookahead == '@') ADVANCE(17);
      if (lookahead == ']') ADVANCE(18);
      if (lookahead == '{') ADVANCE(23);
      if (lookahead == '}') ADVANCE(24);
      if (lookahead == '~') ADVANCE(20);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(0)
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(30);
      END_STATE();
    case 1:
      if (lookahead == '\n') ADVANCE(35);
      if (lookahead == '\r') ADVANCE(1);
      if (lookahead == '#') ADVANCE(34);
      if (lookahead == '.') ADVANCE(16);
      if (lookahead == '/') ADVANCE(6);
      if (lookahead == ':') ADVANCE(7);
      if (lookahead == '@') ADVANCE(17);
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(1)
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(30);
      END_STATE();
    case 2:
      if (lookahead == '"') ADVANCE(25);
      if (lookahead != 0) ADVANCE(2);
      END_STATE();
    case 3:
      if (lookahead == '"') ADVANCE(28);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(27);
      if (lookahead == '\n' ||
          lookahead == '\r') SKIP(3)
      if (lookahead != 0 &&
          lookahead != '[') ADVANCE(29);
      END_STATE();
    case 4:
      if (lookahead == ')') ADVANCE(14);
      if (lookahead == ':') ADVANCE(7);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(4)
      END_STATE();
    case 5:
      if (lookahead == '-') ADVANCE(15);
      if (lookahead == '.') ADVANCE(16);
      if (lookahead == ':') ADVANCE(11);
      if (lookahead == '<') ADVANCE(21);
      if (lookahead == '=') ADVANCE(19);
      if (lookahead == '>') ADVANCE(22);
      if (lookahead == '{') ADVANCE(23);
      if (lookahead == '}') ADVANCE(24);
      if (lookahead == '~') ADVANCE(20);
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(5)
      END_STATE();
    case 6:
      if (lookahead == '/') ADVANCE(34);
      END_STATE();
    case 7:
      if (lookahead == ':') ADVANCE(33);
      END_STATE();
    case 8:
      if (lookahead == '\t' ||
          lookahead == '\n' ||
          lookahead == '\r' ||
          lookahead == ' ') SKIP(8)
      if (lookahead != 0) ADVANCE(32);
      END_STATE();
    case 9:
      if (eof) ADVANCE(10);
      if (lookahead == '\n') ADVANCE(35);
      if (lookahead == '\r') ADVANCE(1);
      if (lookahead == '#') ADVANCE(34);
      if (lookahead == '.') ADVANCE(16);
      if (lookahead == '/') ADVANCE(6);
      if (lookahead == ':') ADVANCE(7);
      if (lookahead == '@') ADVANCE(17);
      if (lookahead == '\t' ||
          lookahead == ' ') SKIP(9)
      if (('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(30);
      END_STATE();
    case 10:
      ACCEPT_TOKEN(ts_builtin_sym_end);
      END_STATE();
    case 11:
      ACCEPT_TOKEN(anon_sym_COLON);
      END_STATE();
    case 12:
      ACCEPT_TOKEN(anon_sym_COLON);
      if (lookahead == ':') ADVANCE(33);
      END_STATE();
    case 13:
      ACCEPT_TOKEN(anon_sym_LPAREN);
      END_STATE();
    case 14:
      ACCEPT_TOKEN(anon_sym_RPAREN);
      END_STATE();
    case 15:
      ACCEPT_TOKEN(anon_sym_DASH);
      END_STATE();
    case 16:
      ACCEPT_TOKEN(anon_sym_DOT);
      END_STATE();
    case 17:
      ACCEPT_TOKEN(anon_sym_AT);
      END_STATE();
    case 18:
      ACCEPT_TOKEN(anon_sym_RBRACK);
      END_STATE();
    case 19:
      ACCEPT_TOKEN(anon_sym_EQ);
      END_STATE();
    case 20:
      ACCEPT_TOKEN(anon_sym_TILDE);
      END_STATE();
    case 21:
      ACCEPT_TOKEN(anon_sym_LT);
      END_STATE();
    case 22:
      ACCEPT_TOKEN(anon_sym_GT);
      END_STATE();
    case 23:
      ACCEPT_TOKEN(anon_sym_LBRACE);
      END_STATE();
    case 24:
      ACCEPT_TOKEN(anon_sym_RBRACE);
      END_STATE();
    case 25:
      ACCEPT_TOKEN(sym_string_value);
      END_STATE();
    case 26:
      ACCEPT_TOKEN(sym_string_value);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r') ADVANCE(29);
      END_STATE();
    case 27:
      ACCEPT_TOKEN(sym_line_value);
      if (lookahead == '"') ADVANCE(28);
      if (lookahead == '[') ADVANCE(29);
      if (lookahead == '\t' ||
          lookahead == ' ') ADVANCE(27);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r') ADVANCE(29);
      END_STATE();
    case 28:
      ACCEPT_TOKEN(sym_line_value);
      if (lookahead == '"') ADVANCE(26);
      if (lookahead == '\n' ||
          lookahead == '\r') ADVANCE(2);
      if (lookahead != 0) ADVANCE(28);
      END_STATE();
    case 29:
      ACCEPT_TOKEN(sym_line_value);
      if (lookahead != 0 &&
          lookahead != '\n' &&
          lookahead != '\r') ADVANCE(29);
      END_STATE();
    case 30:
      ACCEPT_TOKEN(aux_sym_identifier_token1);
      if (('0' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(30);
      END_STATE();
    case 31:
      ACCEPT_TOKEN(sym_sofa_route);
      if (('-' <= lookahead && lookahead <= '9') ||
          ('A' <= lookahead && lookahead <= 'Z') ||
          lookahead == '_' ||
          ('a' <= lookahead && lookahead <= 'z')) ADVANCE(31);
      END_STATE();
    case 32:
      ACCEPT_TOKEN(sym_path_suffix);
      if (lookahead != 0 &&
          lookahead != '\t' &&
          lookahead != '\n' &&
          lookahead != '\r' &&
          lookahead != ' ') ADVANCE(32);
      END_STATE();
    case 33:
      ACCEPT_TOKEN(anon_sym_COLON_COLON);
      END_STATE();
    case 34:
      ACCEPT_TOKEN(sym_comment);
      if (lookahead != 0 &&
          lookahead != '\n') ADVANCE(34);
      END_STATE();
    case 35:
      ACCEPT_TOKEN(sym_newline);
      if (lookahead == '\n') ADVANCE(35);
      if (lookahead == '\r') ADVANCE(1);
      END_STATE();
    default:
      return false;
  }
}

static const TSLexMode ts_lex_modes[STATE_COUNT] = {
  [0] = {.lex_state = 0, .external_lex_state = 1},
  [1] = {.lex_state = 9},
  [2] = {.lex_state = 9, .external_lex_state = 2},
  [3] = {.lex_state = 9, .external_lex_state = 2},
  [4] = {.lex_state = 9, .external_lex_state = 2},
  [5] = {.lex_state = 9, .external_lex_state = 2},
  [6] = {.lex_state = 9, .external_lex_state = 2},
  [7] = {.lex_state = 9},
  [8] = {.lex_state = 9},
  [9] = {.lex_state = 5},
  [10] = {.lex_state = 9, .external_lex_state = 2},
  [11] = {.lex_state = 0},
  [12] = {.lex_state = 0},
  [13] = {.lex_state = 9},
  [14] = {.lex_state = 9},
  [15] = {.lex_state = 0},
  [16] = {.lex_state = 9},
  [17] = {.lex_state = 9},
  [18] = {.lex_state = 9},
  [19] = {.lex_state = 0},
  [20] = {.lex_state = 0},
  [21] = {.lex_state = 0},
  [22] = {.lex_state = 4, .external_lex_state = 3},
  [23] = {.lex_state = 0},
  [24] = {.lex_state = 0},
  [25] = {.lex_state = 0},
  [26] = {.lex_state = 3, .external_lex_state = 2},
  [27] = {.lex_state = 9, .external_lex_state = 3},
  [28] = {.lex_state = 0},
  [29] = {.lex_state = 5},
  [30] = {.lex_state = 0},
  [31] = {.lex_state = 9, .external_lex_state = 3},
  [32] = {.lex_state = 0},
  [33] = {.lex_state = 0},
  [34] = {.lex_state = 0},
  [35] = {.lex_state = 0},
  [36] = {.lex_state = 0, .external_lex_state = 3},
  [37] = {.lex_state = 0, .external_lex_state = 3},
  [38] = {.lex_state = 9, .external_lex_state = 3},
  [39] = {.lex_state = 4},
  [40] = {.lex_state = 0, .external_lex_state = 2},
  [41] = {.lex_state = 9},
  [42] = {.lex_state = 0},
  [43] = {.lex_state = 9},
  [44] = {.lex_state = 0},
  [45] = {.lex_state = 9},
  [46] = {.lex_state = 0},
  [47] = {.lex_state = 9},
  [48] = {.lex_state = 9},
  [49] = {.lex_state = 0},
  [50] = {.lex_state = 0},
  [51] = {.lex_state = 0},
  [52] = {.lex_state = 9},
  [53] = {.lex_state = 9},
  [54] = {.lex_state = 9},
  [55] = {.lex_state = 9},
  [56] = {.lex_state = 0},
  [57] = {.lex_state = 9},
  [58] = {.lex_state = 9},
  [59] = {.lex_state = 9},
  [60] = {.lex_state = 9},
  [61] = {.lex_state = 9},
  [62] = {.lex_state = 0},
  [63] = {.lex_state = 0},
  [64] = {.lex_state = 9},
  [65] = {.lex_state = 4},
  [66] = {.lex_state = 8},
  [67] = {.lex_state = 0},
  [68] = {.lex_state = 0},
  [69] = {.lex_state = 0},
  [70] = {.lex_state = 0, .external_lex_state = 2},
  [71] = {.lex_state = 8},
  [72] = {.lex_state = 0},
  [73] = {.lex_state = 0},
};

enum {
  ts_external_token_raw_content = 0,
  ts_external_token_template = 1,
};

static const TSSymbol ts_external_scanner_symbol_map[EXTERNAL_TOKEN_COUNT] = {
  [ts_external_token_raw_content] = sym_raw_content,
  [ts_external_token_template] = sym_template,
};

static const bool ts_external_scanner_states[4][EXTERNAL_TOKEN_COUNT] = {
  [1] = {
    [ts_external_token_raw_content] = true,
    [ts_external_token_template] = true,
  },
  [2] = {
    [ts_external_token_raw_content] = true,
  },
  [3] = {
    [ts_external_token_template] = true,
  },
};

static const uint16_t ts_parse_table[LARGE_STATE_COUNT][SYMBOL_COUNT] = {
  [0] = {
    [ts_builtin_sym_end] = ACTIONS(1),
    [anon_sym_COLON] = ACTIONS(1),
    [anon_sym_LPAREN] = ACTIONS(1),
    [anon_sym_RPAREN] = ACTIONS(1),
    [anon_sym_DASH] = ACTIONS(1),
    [anon_sym_DOT] = ACTIONS(1),
    [anon_sym_AT] = ACTIONS(1),
    [anon_sym_RBRACK] = ACTIONS(1),
    [anon_sym_EQ] = ACTIONS(1),
    [anon_sym_TILDE] = ACTIONS(1),
    [anon_sym_LT] = ACTIONS(1),
    [anon_sym_GT] = ACTIONS(1),
    [anon_sym_LBRACE] = ACTIONS(1),
    [anon_sym_RBRACE] = ACTIONS(1),
    [sym_string_value] = ACTIONS(1),
    [aux_sym_identifier_token1] = ACTIONS(1),
    [sym_sofa_route] = ACTIONS(1),
    [anon_sym_COLON_COLON] = ACTIONS(1),
    [sym_raw_content] = ACTIONS(1),
    [sym_template] = ACTIONS(1),
  },
  [1] = {
    [sym_source_file] = STATE(42),
    [sym_assist_entry] = STATE(7),
    [sym_node] = STATE(18),
    [sym_data] = STATE(18),
    [sym_connection] = STATE(18),
    [sym_path] = STATE(67),
    [sym_identifier] = STATE(29),
    [aux_sym_source_file_repeat1] = STATE(7),
    [ts_builtin_sym_end] = ACTIONS(3),
    [aux_sym_identifier_token1] = ACTIONS(5),
    [sym_comment] = ACTIONS(7),
    [sym_newline] = ACTIONS(9),
  },
};

static const uint16_t ts_small_parse_table[] = {
  [0] = 7,
    ACTIONS(13), 1,
      anon_sym_DOT,
    ACTIONS(15), 1,
      anon_sym_AT,
    ACTIONS(19), 1,
      sym_raw_content,
    ACTIONS(11), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(17), 2,
      aux_sym_identifier_token1,
      sym_comment,
    STATE(6), 2,
      sym_attribute_modifier,
      aux_sym_node_repeat1,
    STATE(45), 7,
      sym_text_field,
      sym_attribute_set,
      sym_attribute_connection,
      sym_attribute_proxy_in,
      sym_attribute_proxy_out,
      sym_attribute_plex_in,
      sym_attribute_plex_out,
  [31] = 7,
    ACTIONS(13), 1,
      anon_sym_DOT,
    ACTIONS(15), 1,
      anon_sym_AT,
    ACTIONS(19), 1,
      sym_raw_content,
    ACTIONS(21), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(23), 2,
      aux_sym_identifier_token1,
      sym_comment,
    STATE(2), 2,
      sym_attribute_modifier,
      aux_sym_node_repeat1,
    STATE(45), 7,
      sym_text_field,
      sym_attribute_set,
      sym_attribute_connection,
      sym_attribute_proxy_in,
      sym_attribute_proxy_out,
      sym_attribute_plex_in,
      sym_attribute_plex_out,
  [62] = 7,
    ACTIONS(13), 1,
      anon_sym_DOT,
    ACTIONS(15), 1,
      anon_sym_AT,
    ACTIONS(19), 1,
      sym_raw_content,
    ACTIONS(25), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(27), 2,
      aux_sym_identifier_token1,
      sym_comment,
    STATE(6), 2,
      sym_attribute_modifier,
      aux_sym_node_repeat1,
    STATE(45), 7,
      sym_text_field,
      sym_attribute_set,
      sym_attribute_connection,
      sym_attribute_proxy_in,
      sym_attribute_proxy_out,
      sym_attribute_plex_in,
      sym_attribute_plex_out,
  [93] = 7,
    ACTIONS(13), 1,
      anon_sym_DOT,
    ACTIONS(15), 1,
      anon_sym_AT,
    ACTIONS(19), 1,
      sym_raw_content,
    ACTIONS(29), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(31), 2,
      aux_sym_identifier_token1,
      sym_comment,
    STATE(4), 2,
      sym_attribute_modifier,
      aux_sym_node_repeat1,
    STATE(45), 7,
      sym_text_field,
      sym_attribute_set,
      sym_attribute_connection,
      sym_attribute_proxy_in,
      sym_attribute_proxy_out,
      sym_attribute_plex_in,
      sym_attribute_plex_out,
  [124] = 7,
    ACTIONS(35), 1,
      anon_sym_DOT,
    ACTIONS(38), 1,
      anon_sym_AT,
    ACTIONS(43), 1,
      sym_raw_content,
    ACTIONS(33), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(41), 2,
      aux_sym_identifier_token1,
      sym_comment,
    STATE(6), 2,
      sym_attribute_modifier,
      aux_sym_node_repeat1,
    STATE(45), 7,
      sym_text_field,
      sym_attribute_set,
      sym_attribute_connection,
      sym_attribute_proxy_in,
      sym_attribute_proxy_out,
      sym_attribute_plex_in,
      sym_attribute_plex_out,
  [155] = 8,
    ACTIONS(5), 1,
      aux_sym_identifier_token1,
    ACTIONS(7), 1,
      sym_comment,
    ACTIONS(9), 1,
      sym_newline,
    ACTIONS(46), 1,
      ts_builtin_sym_end,
    STATE(29), 1,
      sym_identifier,
    STATE(67), 1,
      sym_path,
    STATE(8), 2,
      sym_assist_entry,
      aux_sym_source_file_repeat1,
    STATE(18), 3,
      sym_node,
      sym_data,
      sym_connection,
  [183] = 8,
    ACTIONS(48), 1,
      ts_builtin_sym_end,
    ACTIONS(50), 1,
      aux_sym_identifier_token1,
    ACTIONS(53), 1,
      sym_comment,
    ACTIONS(56), 1,
      sym_newline,
    STATE(29), 1,
      sym_identifier,
    STATE(67), 1,
      sym_path,
    STATE(8), 2,
      sym_assist_entry,
      aux_sym_source_file_repeat1,
    STATE(18), 3,
      sym_node,
      sym_data,
      sym_connection,
  [211] = 1,
    ACTIONS(59), 9,
      anon_sym_COLON,
      anon_sym_DASH,
      anon_sym_DOT,
      anon_sym_EQ,
      anon_sym_TILDE,
      anon_sym_LT,
      anon_sym_GT,
      anon_sym_LBRACE,
      anon_sym_RBRACE,
  [223] = 2,
    ACTIONS(61), 3,
      sym_raw_content,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(63), 4,
      anon_sym_DOT,
      anon_sym_AT,
      aux_sym_identifier_token1,
      sym_comment,
  [235] = 6,
    ACTIONS(65), 1,
      anon_sym_EQ,
    ACTIONS(67), 1,
      anon_sym_TILDE,
    ACTIONS(69), 1,
      anon_sym_LT,
    ACTIONS(71), 1,
      anon_sym_GT,
    ACTIONS(73), 1,
      anon_sym_LBRACE,
    ACTIONS(75), 1,
      anon_sym_RBRACE,
  [254] = 6,
    ACTIONS(77), 1,
      anon_sym_LPAREN,
    ACTIONS(79), 1,
      aux_sym_identifier_token1,
    STATE(19), 1,
      aux_sym_type_identifier_repeat1,
    STATE(38), 1,
      sym_identifier,
    STATE(64), 1,
      sym_type_identifier,
    STATE(65), 1,
      sym_namespace,
  [273] = 2,
    ACTIONS(59), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(81), 3,
      anon_sym_DOT,
      aux_sym_identifier_token1,
      sym_comment,
  [283] = 3,
    ACTIONS(85), 1,
      anon_sym_DOT,
    ACTIONS(83), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(87), 2,
      aux_sym_identifier_token1,
      sym_comment,
  [295] = 5,
    ACTIONS(89), 1,
      aux_sym_identifier_token1,
    STATE(20), 1,
      aux_sym_type_identifier_repeat1,
    STATE(37), 1,
      sym_identifier,
    STATE(62), 1,
      sym_type_identifier,
    STATE(65), 1,
      sym_namespace,
  [311] = 2,
    ACTIONS(91), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(93), 2,
      aux_sym_identifier_token1,
      sym_comment,
  [320] = 2,
    ACTIONS(95), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(97), 2,
      aux_sym_identifier_token1,
      sym_comment,
  [329] = 2,
    ACTIONS(99), 2,
      ts_builtin_sym_end,
      sym_newline,
    ACTIONS(101), 2,
      aux_sym_identifier_token1,
      sym_comment,
  [338] = 4,
    ACTIONS(79), 1,
      aux_sym_identifier_token1,
    STATE(24), 1,
      aux_sym_type_identifier_repeat1,
    STATE(31), 1,
      sym_identifier,
    STATE(65), 1,
      sym_namespace,
  [351] = 4,
    ACTIONS(89), 1,
      aux_sym_identifier_token1,
    STATE(24), 1,
      aux_sym_type_identifier_repeat1,
    STATE(36), 1,
      sym_identifier,
    STATE(65), 1,
      sym_namespace,
  [364] = 4,
    ACTIONS(69), 1,
      anon_sym_LT,
    ACTIONS(71), 1,
      anon_sym_GT,
    ACTIONS(73), 1,
      anon_sym_LBRACE,
    ACTIONS(75), 1,
      anon_sym_RBRACE,
  [377] = 2,
    ACTIONS(103), 1,
      anon_sym_COLON_COLON,
    ACTIONS(59), 2,
      sym_template,
      anon_sym_RPAREN,
  [385] = 3,
    ACTIONS(105), 1,
      aux_sym_identifier_token1,
    STATE(14), 1,
      sym_identifier,
    STATE(59), 1,
      sym_path,
  [395] = 3,
    ACTIONS(107), 1,
      aux_sym_identifier_token1,
    STATE(24), 1,
      aux_sym_type_identifier_repeat1,
    STATE(65), 1,
      sym_namespace,
  [405] = 3,
    ACTIONS(110), 1,
      aux_sym_identifier_token1,
    ACTIONS(112), 1,
      sym_sofa_route,
    STATE(11), 1,
      sym_identifier,
  [415] = 3,
    ACTIONS(114), 1,
      sym_string_value,
    ACTIONS(116), 1,
      sym_line_value,
    ACTIONS(118), 1,
      sym_raw_content,
  [425] = 2,
    ACTIONS(120), 1,
      anon_sym_COLON_COLON,
    ACTIONS(59), 2,
      sym_template,
      sym_newline,
  [433] = 3,
    ACTIONS(105), 1,
      aux_sym_identifier_token1,
    STATE(14), 1,
      sym_identifier,
    STATE(17), 1,
      sym_path,
  [443] = 3,
    ACTIONS(83), 1,
      anon_sym_DASH,
    ACTIONS(122), 1,
      anon_sym_COLON,
    ACTIONS(124), 1,
      anon_sym_DOT,
  [453] = 2,
    ACTIONS(105), 1,
      aux_sym_identifier_token1,
    STATE(55), 1,
      sym_identifier,
  [460] = 2,
    ACTIONS(126), 1,
      sym_newline,
    ACTIONS(128), 1,
      sym_template,
  [467] = 2,
    ACTIONS(105), 1,
      aux_sym_identifier_token1,
    STATE(54), 1,
      sym_identifier,
  [474] = 2,
    ACTIONS(105), 1,
      aux_sym_identifier_token1,
    STATE(53), 1,
      sym_identifier,
  [481] = 2,
    ACTIONS(105), 1,
      aux_sym_identifier_token1,
    STATE(52), 1,
      sym_identifier,
  [488] = 2,
    ACTIONS(130), 1,
      aux_sym_identifier_token1,
    STATE(40), 1,
      sym_identifier,
  [495] = 2,
    ACTIONS(126), 1,
      anon_sym_RPAREN,
    ACTIONS(132), 1,
      sym_template,
  [502] = 2,
    ACTIONS(134), 1,
      anon_sym_RPAREN,
    ACTIONS(136), 1,
      sym_template,
  [509] = 2,
    ACTIONS(134), 1,
      sym_newline,
    ACTIONS(138), 1,
      sym_template,
  [516] = 1,
    ACTIONS(103), 1,
      anon_sym_COLON_COLON,
  [520] = 1,
    ACTIONS(140), 1,
      sym_raw_content,
  [524] = 1,
    ACTIONS(142), 1,
      sym_newline,
  [528] = 1,
    ACTIONS(144), 1,
      ts_builtin_sym_end,
  [532] = 1,
    ACTIONS(146), 1,
      sym_newline,
  [536] = 1,
    ACTIONS(148), 1,
      anon_sym_GT,
  [540] = 1,
    ACTIONS(150), 1,
      sym_newline,
  [544] = 1,
    ACTIONS(152), 1,
      anon_sym_RBRACK,
  [548] = 1,
    ACTIONS(154), 1,
      sym_newline,
  [552] = 1,
    ACTIONS(156), 1,
      sym_newline,
  [556] = 1,
    ACTIONS(158), 1,
      aux_sym_identifier_token1,
  [560] = 1,
    ACTIONS(160), 1,
      anon_sym_GT,
  [564] = 1,
    ACTIONS(162), 1,
      anon_sym_RBRACK,
  [568] = 1,
    ACTIONS(164), 1,
      sym_newline,
  [572] = 1,
    ACTIONS(166), 1,
      sym_newline,
  [576] = 1,
    ACTIONS(168), 1,
      sym_newline,
  [580] = 1,
    ACTIONS(170), 1,
      sym_newline,
  [584] = 1,
    ACTIONS(172), 1,
      anon_sym_RBRACK,
  [588] = 1,
    ACTIONS(174), 1,
      sym_newline,
  [592] = 1,
    ACTIONS(176), 1,
      sym_newline,
  [596] = 1,
    ACTIONS(178), 1,
      sym_newline,
  [600] = 1,
    ACTIONS(180), 1,
      sym_newline,
  [604] = 1,
    ACTIONS(182), 1,
      sym_newline,
  [608] = 1,
    ACTIONS(184), 1,
      anon_sym_RPAREN,
  [612] = 1,
    ACTIONS(91), 1,
      anon_sym_DASH,
  [616] = 1,
    ACTIONS(186), 1,
      sym_newline,
  [620] = 1,
    ACTIONS(188), 1,
      anon_sym_COLON_COLON,
  [624] = 1,
    ACTIONS(190), 1,
      sym_path_suffix,
  [628] = 1,
    ACTIONS(192), 1,
      anon_sym_DASH,
  [632] = 1,
    ACTIONS(154), 1,
      anon_sym_RPAREN,
  [636] = 1,
    ACTIONS(146), 1,
      anon_sym_RPAREN,
  [640] = 1,
    ACTIONS(59), 1,
      sym_raw_content,
  [644] = 1,
    ACTIONS(194), 1,
      sym_path_suffix,
  [648] = 1,
    ACTIONS(196), 1,
      anon_sym_GT,
  [652] = 1,
    ACTIONS(198), 1,
      anon_sym_GT,
};

static const uint32_t ts_small_parse_table_map[] = {
  [SMALL_STATE(2)] = 0,
  [SMALL_STATE(3)] = 31,
  [SMALL_STATE(4)] = 62,
  [SMALL_STATE(5)] = 93,
  [SMALL_STATE(6)] = 124,
  [SMALL_STATE(7)] = 155,
  [SMALL_STATE(8)] = 183,
  [SMALL_STATE(9)] = 211,
  [SMALL_STATE(10)] = 223,
  [SMALL_STATE(11)] = 235,
  [SMALL_STATE(12)] = 254,
  [SMALL_STATE(13)] = 273,
  [SMALL_STATE(14)] = 283,
  [SMALL_STATE(15)] = 295,
  [SMALL_STATE(16)] = 311,
  [SMALL_STATE(17)] = 320,
  [SMALL_STATE(18)] = 329,
  [SMALL_STATE(19)] = 338,
  [SMALL_STATE(20)] = 351,
  [SMALL_STATE(21)] = 364,
  [SMALL_STATE(22)] = 377,
  [SMALL_STATE(23)] = 385,
  [SMALL_STATE(24)] = 395,
  [SMALL_STATE(25)] = 405,
  [SMALL_STATE(26)] = 415,
  [SMALL_STATE(27)] = 425,
  [SMALL_STATE(28)] = 433,
  [SMALL_STATE(29)] = 443,
  [SMALL_STATE(30)] = 453,
  [SMALL_STATE(31)] = 460,
  [SMALL_STATE(32)] = 467,
  [SMALL_STATE(33)] = 474,
  [SMALL_STATE(34)] = 481,
  [SMALL_STATE(35)] = 488,
  [SMALL_STATE(36)] = 495,
  [SMALL_STATE(37)] = 502,
  [SMALL_STATE(38)] = 509,
  [SMALL_STATE(39)] = 516,
  [SMALL_STATE(40)] = 520,
  [SMALL_STATE(41)] = 524,
  [SMALL_STATE(42)] = 528,
  [SMALL_STATE(43)] = 532,
  [SMALL_STATE(44)] = 536,
  [SMALL_STATE(45)] = 540,
  [SMALL_STATE(46)] = 544,
  [SMALL_STATE(47)] = 548,
  [SMALL_STATE(48)] = 552,
  [SMALL_STATE(49)] = 556,
  [SMALL_STATE(50)] = 560,
  [SMALL_STATE(51)] = 564,
  [SMALL_STATE(52)] = 568,
  [SMALL_STATE(53)] = 572,
  [SMALL_STATE(54)] = 576,
  [SMALL_STATE(55)] = 580,
  [SMALL_STATE(56)] = 584,
  [SMALL_STATE(57)] = 588,
  [SMALL_STATE(58)] = 592,
  [SMALL_STATE(59)] = 596,
  [SMALL_STATE(60)] = 600,
  [SMALL_STATE(61)] = 604,
  [SMALL_STATE(62)] = 608,
  [SMALL_STATE(63)] = 612,
  [SMALL_STATE(64)] = 616,
  [SMALL_STATE(65)] = 620,
  [SMALL_STATE(66)] = 624,
  [SMALL_STATE(67)] = 628,
  [SMALL_STATE(68)] = 632,
  [SMALL_STATE(69)] = 636,
  [SMALL_STATE(70)] = 640,
  [SMALL_STATE(71)] = 644,
  [SMALL_STATE(72)] = 648,
  [SMALL_STATE(73)] = 652,
};

static const TSParseActionEntry ts_parse_actions[] = {
  [0] = {.entry = {.count = 0, .reusable = false}},
  [1] = {.entry = {.count = 1, .reusable = false}}, RECOVER(),
  [3] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_source_file, 0),
  [5] = {.entry = {.count = 1, .reusable = false}}, SHIFT(9),
  [7] = {.entry = {.count = 1, .reusable = false}}, SHIFT(18),
  [9] = {.entry = {.count = 1, .reusable = true}}, SHIFT(18),
  [11] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_node, 5, .production_id = 4),
  [13] = {.entry = {.count = 1, .reusable = false}}, SHIFT(25),
  [15] = {.entry = {.count = 1, .reusable = false}}, SHIFT(35),
  [17] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_node, 5, .production_id = 4),
  [19] = {.entry = {.count = 1, .reusable = true}}, SHIFT(46),
  [21] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_node, 4, .production_id = 4),
  [23] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_node, 4, .production_id = 4),
  [25] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_data, 7, .production_id = 7),
  [27] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_data, 7, .production_id = 7),
  [29] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_data, 6, .production_id = 7),
  [31] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_data, 6, .production_id = 7),
  [33] = {.entry = {.count = 1, .reusable = true}}, REDUCE(aux_sym_node_repeat1, 2),
  [35] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_node_repeat1, 2), SHIFT_REPEAT(25),
  [38] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_node_repeat1, 2), SHIFT_REPEAT(35),
  [41] = {.entry = {.count = 1, .reusable = false}}, REDUCE(aux_sym_node_repeat1, 2),
  [43] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_node_repeat1, 2), SHIFT_REPEAT(46),
  [46] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_source_file, 1),
  [48] = {.entry = {.count = 1, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2),
  [50] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_source_file_repeat1, 2), SHIFT_REPEAT(9),
  [53] = {.entry = {.count = 2, .reusable = false}}, REDUCE(aux_sym_source_file_repeat1, 2), SHIFT_REPEAT(18),
  [56] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_source_file_repeat1, 2), SHIFT_REPEAT(18),
  [59] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_identifier, 1),
  [61] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_modifier, 2),
  [63] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_attribute_modifier, 2),
  [65] = {.entry = {.count = 1, .reusable = true}}, SHIFT(26),
  [67] = {.entry = {.count = 1, .reusable = true}}, SHIFT(23),
  [69] = {.entry = {.count = 1, .reusable = true}}, SHIFT(34),
  [71] = {.entry = {.count = 1, .reusable = true}}, SHIFT(33),
  [73] = {.entry = {.count = 1, .reusable = true}}, SHIFT(32),
  [75] = {.entry = {.count = 1, .reusable = true}}, SHIFT(30),
  [77] = {.entry = {.count = 1, .reusable = true}}, SHIFT(15),
  [79] = {.entry = {.count = 1, .reusable = true}}, SHIFT(27),
  [81] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_identifier, 1),
  [83] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_path, 1, .production_id = 1),
  [85] = {.entry = {.count = 1, .reusable = false}}, SHIFT(71),
  [87] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_path, 1, .production_id = 1),
  [89] = {.entry = {.count = 1, .reusable = true}}, SHIFT(22),
  [91] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_path, 3, .production_id = 3),
  [93] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_path, 3, .production_id = 3),
  [95] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_connection, 3),
  [97] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_connection, 3),
  [99] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_assist_entry, 1),
  [101] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_assist_entry, 1),
  [103] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_namespace, 1),
  [105] = {.entry = {.count = 1, .reusable = true}}, SHIFT(13),
  [107] = {.entry = {.count = 2, .reusable = true}}, REDUCE(aux_sym_type_identifier_repeat1, 2), SHIFT_REPEAT(39),
  [110] = {.entry = {.count = 1, .reusable = true}}, SHIFT(9),
  [112] = {.entry = {.count = 1, .reusable = true}}, SHIFT(21),
  [114] = {.entry = {.count = 1, .reusable = false}}, SHIFT(57),
  [116] = {.entry = {.count = 1, .reusable = false}}, SHIFT(58),
  [118] = {.entry = {.count = 1, .reusable = true}}, SHIFT(56),
  [120] = {.entry = {.count = 1, .reusable = false}}, REDUCE(sym_namespace, 1),
  [122] = {.entry = {.count = 1, .reusable = true}}, SHIFT(12),
  [124] = {.entry = {.count = 1, .reusable = true}}, SHIFT(66),
  [126] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_type_identifier, 2, .production_id = 5),
  [128] = {.entry = {.count = 1, .reusable = true}}, SHIFT(44),
  [130] = {.entry = {.count = 1, .reusable = true}}, SHIFT(70),
  [132] = {.entry = {.count = 1, .reusable = true}}, SHIFT(73),
  [134] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_type_identifier, 1, .production_id = 2),
  [136] = {.entry = {.count = 1, .reusable = true}}, SHIFT(72),
  [138] = {.entry = {.count = 1, .reusable = true}}, SHIFT(50),
  [140] = {.entry = {.count = 1, .reusable = true}}, SHIFT(51),
  [142] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_text_field, 2, .production_id = 8),
  [144] = {.entry = {.count = 1, .reusable = true}},  ACCEPT_INPUT(),
  [146] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_type_identifier, 4, .production_id = 9),
  [148] = {.entry = {.count = 1, .reusable = true}}, SHIFT(43),
  [150] = {.entry = {.count = 1, .reusable = true}}, SHIFT(10),
  [152] = {.entry = {.count = 1, .reusable = true}}, SHIFT(41),
  [154] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_type_identifier, 3, .production_id = 6),
  [156] = {.entry = {.count = 1, .reusable = true}}, SHIFT(5),
  [158] = {.entry = {.count = 1, .reusable = true}}, REDUCE(aux_sym_type_identifier_repeat1, 2),
  [160] = {.entry = {.count = 1, .reusable = true}}, SHIFT(47),
  [162] = {.entry = {.count = 1, .reusable = true}}, SHIFT(60),
  [164] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_proxy_in, 4, .production_id = 10),
  [166] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_proxy_out, 4, .production_id = 10),
  [168] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_plex_in, 4, .production_id = 10),
  [170] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_plex_out, 4, .production_id = 10),
  [172] = {.entry = {.count = 1, .reusable = true}}, SHIFT(61),
  [174] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_set, 4, .production_id = 11),
  [176] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_set, 4, .production_id = 12),
  [178] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_connection, 4, .production_id = 13),
  [180] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_text_field, 4, .production_id = 14),
  [182] = {.entry = {.count = 1, .reusable = true}}, REDUCE(sym_attribute_set, 5, .production_id = 15),
  [184] = {.entry = {.count = 1, .reusable = true}}, SHIFT(48),
  [186] = {.entry = {.count = 1, .reusable = true}}, SHIFT(3),
  [188] = {.entry = {.count = 1, .reusable = true}}, SHIFT(49),
  [190] = {.entry = {.count = 1, .reusable = true}}, SHIFT(63),
  [192] = {.entry = {.count = 1, .reusable = true}}, SHIFT(28),
  [194] = {.entry = {.count = 1, .reusable = true}}, SHIFT(16),
  [196] = {.entry = {.count = 1, .reusable = true}}, SHIFT(68),
  [198] = {.entry = {.count = 1, .reusable = true}}, SHIFT(69),
};

#ifdef __cplusplus
extern "C" {
#endif
void *tree_sitter_grammar_assist_external_scanner_create(void);
void tree_sitter_grammar_assist_external_scanner_destroy(void *);
bool tree_sitter_grammar_assist_external_scanner_scan(void *, TSLexer *, const bool *);
unsigned tree_sitter_grammar_assist_external_scanner_serialize(void *, char *);
void tree_sitter_grammar_assist_external_scanner_deserialize(void *, const char *, unsigned);

#ifdef _WIN32
#define extern __declspec(dllexport)
#endif

extern const TSLanguage *tree_sitter_grammar_assist(void) {
  static const TSLanguage language = {
    .version = LANGUAGE_VERSION,
    .symbol_count = SYMBOL_COUNT,
    .alias_count = ALIAS_COUNT,
    .token_count = TOKEN_COUNT,
    .external_token_count = EXTERNAL_TOKEN_COUNT,
    .state_count = STATE_COUNT,
    .large_state_count = LARGE_STATE_COUNT,
    .production_id_count = PRODUCTION_ID_COUNT,
    .field_count = FIELD_COUNT,
    .max_alias_sequence_length = MAX_ALIAS_SEQUENCE_LENGTH,
    .parse_table = &ts_parse_table[0][0],
    .small_parse_table = ts_small_parse_table,
    .small_parse_table_map = ts_small_parse_table_map,
    .parse_actions = ts_parse_actions,
    .symbol_names = ts_symbol_names,
    .field_names = ts_field_names,
    .field_map_slices = ts_field_map_slices,
    .field_map_entries = ts_field_map_entries,
    .symbol_metadata = ts_symbol_metadata,
    .public_symbol_map = ts_symbol_map,
    .alias_map = ts_non_terminal_alias_map,
    .alias_sequences = &ts_alias_sequences[0][0],
    .lex_modes = ts_lex_modes,
    .lex_fn = ts_lex,
    .external_scanner = {
      &ts_external_scanner_states[0][0],
      ts_external_scanner_symbol_map,
      tree_sitter_grammar_assist_external_scanner_create,
      tree_sitter_grammar_assist_external_scanner_destroy,
      tree_sitter_grammar_assist_external_scanner_scan,
      tree_sitter_grammar_assist_external_scanner_serialize,
      tree_sitter_grammar_assist_external_scanner_deserialize,
    },
    .primary_state_ids = ts_primary_state_ids,
  };
  return &language;
}
#ifdef __cplusplus
}
#endif
