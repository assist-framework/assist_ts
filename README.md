# Assist Tree-sitter

Assist Tree-sitter provides source-aware parsing for ASSIST languages and connects textual files to the persistent AST model.

## Modules

- **`assist_ts`** contains the reusable Tree-sitter and AST integration.
- **`dsl`** groups grammars for scenes, plugin declarations and scripts.

Applications normally use this package indirectly when they load, edit or navigate a supported textual format.
