# Assist Tree-sitter

Assist Tree-sitter provides parsing infrastructure for textual ASSIST languages. It connects Tree-sitter grammars to the AST and source-aware tools used to load, inspect and edit scenes.

The package contains the reusable `assist_ts` integration layer and DSL modules for ASSIST scenes, plugin declarations and scripts. Use it when a tool needs incremental parsing, syntax-aware navigation or reliable conversion between source text and ASSIST structures.

This is infrastructure for applications and language tooling; scene authors normally use it indirectly through Assist GUI or a supported textual scene format.

## License

This public ASSIST module is distributed under the MIT License.
