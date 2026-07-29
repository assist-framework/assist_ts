# assist_ts

## Overview

`assist_ts` is an ASSIST plugin providing a generic framework to integrate Tree-sitter based parsers and Domain Specific Languages (DSL).

The objective of this plugin is to allow ASSIST extensions to define their own textual representation while sharing a common parsing infrastructure.

A DSL is described using a Tree-sitter grammar and integrated as an ASSIST extension. Once loaded, the DSL parser converts textual descriptions into an `assist_ast` representation.

The generated AST is then used by ASSIST to build, manipulate and process the corresponding model.

---

## Architecture

The `assist_ts` plugin is organized around two main concepts:

```
assist_ts/
├── assist_ts/        # Generic Tree-sitter integration
└── dsl/              # DSL implementations
```

The `assist_ts` directory contains the generic infrastructure:

- Tree-sitter grammar loading,
- parser creation,
- parser registration,
- common AST generation mechanisms.

The `dsl` directory contains the different languages supported by ASSIST.

Each DSL is independent and provides:

- its own grammar,
- its own parser,
- its own semantic interpretation rules.

The documentation of each DSL is provided separately.

---

## Tree-sitter integration

Tree-sitter is used as the parsing backend.

Each DSL provides a grammar describing its syntax. The generated Tree-sitter parser is loaded by the `assist_ts` plugin.

At runtime, the plugin:

1. discovers available Tree-sitter extensions (`*.ts` files),
2. loads the corresponding grammars,
3. initializes the parser,
4. registers the DSL parser,
5. makes the parser available to ASSIST.

This mechanism allows new textual languages to be integrated without modifying the ASSIST core.

---

## Parsing workflow

The typical workflow for a DSL is:

```
Text file
    |
    v
Tree-sitter parser
    |
    v
DSL parser
    |
    v
assist_ast
    |
    v
ASSIST model
```

The Tree-sitter grammar is responsible for recognizing the syntax.

The DSL parser interprets the parsed tree and generates an `assist_ast` representation.

The AST provides a common intermediate representation independent of the original textual syntax.

---

## assist_ast generation

The main purpose of a DSL parser is to translate a textual description into ASSIST's internal abstract syntax tree.

This separation provides several advantages:

- the textual syntax can evolve independently,
- multiple DSLs can describe the same ASSIST concepts,
- tools can manipulate models through a common representation,
- the original source format can be preserved and transformed.

The `assist_ast` becomes the central representation used by ASSIST tools and components.

---

## DSL specific interpretation

Each DSL defines how its syntax maps to the ASSIST AST.

For example, a DSL can define:

- node creation,
- data declarations,
- attributes,
- connections,
- custom semantic constructs.

The parser is responsible for transforming these language-specific concepts into generic AST elements.

---

## Extending ASSIST with a new DSL

A new DSL can be added by:

1. Creating a Tree-sitter grammar.
2. Generating the corresponding parser.
3. Implementing the DSL parser.
4. Registering the parser in `assist_ts`.
5. Defining the mapping between DSL constructs and `assist_ast`.
6. Adding the DSL implementation in the `dsl` directory.

The common infrastructure provided by `assist_ts` ensures that all DSLs share the same integration mechanism.

