# dsl_section

## Overview

`dsl_section` is a lightweight DSL used to organize ASSIST textual descriptions into named sections.

Its main purpose is not to interpret the content itself, but to identify sections and route their content to the appropriate DSL parser.

A section is introduced using a decorator syntax:

```
@section:
content
```

The section name determines which parser is responsible for interpreting the associated content.

This mechanism allows multiple DSLs to coexist inside the same file.

---

## Architecture

`dsl_section` acts as a dispatcher between the source file and specialized DSL parsers.

The parsing workflow is:

```
Text file
    |
    v
dsl_section parser
    |
    +----------------+
    |                |
    v                v
@section_A       @section_B
    |                |
    v                v
DSL parser A     DSL parser B
    |
    v
assist_ast
```

The section parser only identifies:

- the section name,
- the associated text content.

The semantic interpretation is delegated to the corresponding DSL.

---

## Syntax

A section is defined using:

```
@section_name:
section content
```

The section identifier follows the standard ASSIST identifier convention:

```
[A-Za-z_][A-Za-z0-9_]*
```

Examples:

```
@node:
MyNode : MechanicalObject

@python:
print("hello")

@config:
parameter=value
```

Each section can contain arbitrary textual content.

---

## Grammar

The root rule is a sequence of sections:

```
source_file:
    repeat(section)
```

A section is defined as:

```
section:
    "@"
    identifier
    ":"
    content
```

The grammar extracts two main fields:

| Field | Description |
|---|---|
| `name` | Section identifier used for dispatching |
| `content` | Raw textual content of the section |

---

## Content handling

The section content is parsed as raw text.

The parser does not interpret the internal syntax of a section.

For example:

```
@assist:

Node : MechanicalObject
.position [
0 0 0
]
```

The `dsl_section` parser only produces:

```
name = "assist"

content =
"
Node : MechanicalObject
.position [
0 0 0
]
"
```

The interpretation is performed later by the DSL associated with the section name.

---

## Section dispatching

After parsing, the section name is used to select the appropriate DSL parser.

Conceptually:

```
auto parser =
    GrammarParserRegistry::getParser(section.name);

parser->parse(section.content);
```

This allows a single document to contain multiple specialized languages.

---

## Multiple DSLs in one file

A file can contain several independent sections:

```
@assist:

root : Node


@python:

initialize_scene()


@material:

density = 1000
```

Each section is processed independently by its associated parser.

---

## External content token

The grammar uses an external Tree-sitter token:

```
externals: [
    $.content
]
```

The `content` token is responsible for capturing the complete section body.

This allows:

- multiline sections,
- arbitrary text,
- embedded languages,
- syntax that would otherwise conflict with the section grammar.

