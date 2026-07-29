# dsl_assist

## Overview

`dsl_assist` is the native ASSIST DSL describing the structure and configuration of ASSIST objects.

This DSL provides a compact textual representation to create nodes, define data fields, configure attributes and establish connections between objects.

Unlike general-purpose programming languages, `dsl_assist` is designed to describe ASSIST models. It focuses on expressing:

- object hierarchy,
- component types,
- data declarations,
- attribute values,
- object connections,
- proxy and multiplexing mechanisms.

The language is parsed using the Tree-sitter infrastructure provided by `assist_ts`.

---

# Language structure

A DSL file is composed of a sequence of ASSIST entries.

The root grammar rule is:

```
source_file: repeat(assist_entry)
```

Each entry can represent:

- a node,
- a data field,
- a connection,
- a comment,
- an empty line.

```
assist_entry:
    node
  | data
  | connection
  | comment
  | newline
```

---

# Nodes

Nodes represent ASSIST objects.

A node declaration associates an identifier with an object type.

The syntax is:

```
identifier : Type
```

Example:

```
solver : EulerImplicitSolver
```

The grammar creates a node containing:

- an identifier,
- a type description.

The type can optionally contain namespaces and templates.

Example:

```
mechanical : sofa::component::MechanicalObject<Vec3>
```

---

# Data declarations

Data fields are declared using the same identifier syntax but with a type enclosed in parentheses.

The syntax is:

```
identifier : (Type)
```

Example:

```
position : (Vec3)
```

Data declarations represent typed values associated with an ASSIST object.

---

# Attributes

Nodes and data can be configured using attribute modifiers.

After a declaration, a sequence of modifiers can be specified:

```
node : Type
.attribute=value
.attribute="string"
.attribute another value
```

The grammar supports several attribute types:

- attribute assignment,
- attribute connections,
- input/output proxies,
- multiplexer links,
- custom text fields.

---

# Attribute values

## Single line values

Simple values can be written directly:

```
.iterations=100
```

The parser stores the complete line content as the attribute value.

---

## String values

Quoted values are supported:

```
.filename="mesh.obj"
```

String values are enclosed by double quotes.

---

## Multiline values

Complex values can span multiple lines using raw content blocks.

Example:

```
.description [
This is a multiline text.
It can contain several lines.
]
```

The raw content is handled through an external Tree-sitter token.

This mechanism allows DSL extensions to embed custom textual content.

---

# Connections

Connections define relationships between ASSIST objects.

The syntax is:

```
source - destination
```

Example:

```
solver - mechanicalObject
```

Paths can also reference attributes:

```
controller.output - solver.input
```

A path is composed of:

- an object identifier,
- optionally an attribute suffix.

```
node.attribute
```

---

# Attribute connections

Attributes can directly reference another path.

The syntax is:

```
.attribute ~ path
```

Example:

```
.input ~ controller.output
```

This creates a semantic link between attributes.

---

# Proxy system

`dsl_assist` supports proxy declarations to expose or consume external attributes.

## Input proxy

Syntax:

```
.attribute < identifier
```

An input proxy receives a value from another element.

---

## Output proxy

Syntax:

```
.attribute > identifier
```

An output proxy exposes an attribute externally.

---

# Multiplexer links

The DSL also supports multiplexing mechanisms.

## Multiplexer input

Syntax:

```
.attribute { identifier
```

## Multiplexer output

Syntax:

```
.attribute } identifier
```

These constructs allow DSL descriptions to connect objects through intermediate routing mechanisms.

---

# Type system

Types are described using identifiers, namespaces and optional templates.

The grammar supports:

## Simple types

```
MechanicalObject
```

## Namespaced types

```
sofa::component::MechanicalObject
```

## Template types

```
MechanicalObject<Vec3>
```

A type contains:

- optional namespaces,
- a class name,
- an optional template parameter.

---

# Comments

Two comment styles are supported.

C++ style:

```
 // comment
```

Python style:

```
# comment
```

Comments are ignored by the parser.

---

# External tokens

`dsl_assist` uses Tree-sitter external scanners for complex constructs.

Two external tokens are provided:

## raw_content

Used for multiline attribute values and custom textual fields.

It allows the grammar to capture content that does not follow the normal DSL syntax.

## template

Used to parse template parameters in type declarations.

Example:

```
MechanicalObject<Vec3>
```

---

# Grammar overview

The main grammar entities are:

| Element | Purpose |
|---|---|
| `node` | ASSIST object declaration |
| `data` | Typed data declaration |
| `connection` | Object relationship |
| `attribute_set` | Attribute value assignment |
| `attribute_connection` | Attribute link |
| `attribute_proxy_in` | Input proxy |
| `attribute_proxy_out` | Output proxy |
| `attribute_plex_in` | Multiplexer input |
| `attribute_plex_out` | Multiplexer output |
| `text_field` | Custom raw text block |

---

# Examples

A complete `dsl_assist` file can look like:

```
root : Simulation
solver : EulerImplicitSolver
.mechanical ~ mechanical

mechanical : MechanicalObject<Vec3>
.position [
0 0 0
]

controller : Controller
.output > command
```

The parser converts this textual representation into an executable ASSIST representation.

