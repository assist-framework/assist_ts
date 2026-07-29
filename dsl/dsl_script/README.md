# dsl_script

## Overview

`dsl_script` is an ASSIST scripting DSL used to execute operations through the ASSIST runtime.

Unlike structural DSLs such as `dsl_assist`, which describe models and generate `assist_ast`, `dsl_script` describes executable expressions.

Its purpose is to provide a lightweight scripting layer able to:

- call registered functions,
- manipulate values,
- create typed objects,
- store intermediate results using variables.

The execution is based on the ASSIST DSL runtime system and its function registry.

---

# Role in the ASSIST architecture

`dsl_script` is interpreted after the required plugins and runtime components have been loaded.

The workflow is:

```
@plugins
    |
    v
Load plugins and functions
    |
    v
@script
    |
    v
Parse expressions
    |
    v
Execute through Registry
    |
    v
ASSIST runtime
```

The script language provides a bridge between textual commands and native C++ functionality.

---

# Syntax overview

A script is composed of statements.

The root grammar rule is:

```
source_file:
    repeat(statement)
```

A statement can either:

- assign a value to a variable,
- call a registered function.

```
statement:
    assignment
    |
    call
```

---

# Function calls

The main purpose of `dsl_script` is to invoke registered functions.

The syntax is:

```
FunctionName(arguments)
```

Examples:

```
ComputeDistance(A,B)

CreateMesh(filename:'mesh.obj')

Filter(data, threshold:0.01)
```

Functions are resolved through the ASSIST function registry.

---

# Function registry integration

Each function used by a script must be registered in the runtime.

Conceptually:

```
Registry::registerFunction(
    "ComputeDistance",
    function
);
```

During execution, the parser retrieves the function by name:

```
auto function =
    Registry::find("ComputeDistance");
```

This mechanism allows DSL scripts to call native C++ code without requiring direct dependencies.

---

# Arguments

Functions support two types of arguments.

## Regular arguments

Regular arguments are passed by position.

Example:

```
ComputeDistance(A,B)
```

The arguments are interpreted as identifiers resolved in the current execution context.

---

## Named arguments

Named arguments associate a value with a name.

Syntax:

```
Function(parameter:value)
```

Example:

```
Solver(
    tolerance:0.001,
    iterations:100
)
```

Named arguments are useful for optional parameters and improving readability.

---

# Variables

Scripts can store intermediate results.

The syntax is:

```
variable : value
```

Example:

```
geometry : TriangleGeometry()
```

The resulting value is stored in the execution environment and can later be reused:

```
distance : FindDistance(geometry, target)
```

Variables are managed by the DSL execution context.

---

# Values

The grammar supports several literal values.

## Numbers

```
1
-3.14
1e-5
```

---

## Strings

Strings are written using single quotes:

```
'mesh.obj'
```

---

## Booleans

Supported values are:

```
True
False
```

---

## Lists

Lists are supported:

```
[1,2,3]
```

or:

```
[
    A,
    B,
    C
]
```

---

## Type identifiers

The language can reference ASSIST types.

Examples:

```
MechanicalObject
```

or:

```
MechanicalObject<Vec3>
```

Types can be used when creating objects through registered functions.

---

# Comments

Two comment styles are supported:

```
# comment
```

and:

```
// comment
```

Comments are ignored during parsing.

---

# Execution model

The script parser generates an executable representation composed of expressions.

Each expression is evaluated inside an execution context containing:

- the current variables,
- the ASSIST node context,
- registered runtime functions.

The execution sequence is:

```
Parse script
    |
    v
Create expressions
    |
    v
Execute expressions
    |
    v
Update runtime state
```

---

# Examples

A complete script:

```
# Create geometry

geometry : TriangleGeometry()

# Compute a value

distance : FindDistance(
    geometry,
    target
)

Export(
    filename:'result.mesh'
)
```

