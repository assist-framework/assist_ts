# DSL Registries and Runtime system

## Overview

The DSL system relies on several registries allowing independent components to communicate without direct dependencies.

The main registries are:

- `GrammarParserRegistry`
- `Registry`

They respectively manage:

- DSL parser creation,
- DSL function execution.

The runtime also provides a variable environment and a hierarchy of values used during execution.

---

# GrammarParserRegistry

## Purpose

The `GrammarParserRegistry` is the entry point used to register and retrieve DSL parsers.

It provides a factory mechanism allowing ASSIST to dynamically create parsers from their name.

```
namespace assist::dsl {

class GrammarParserRegistry {
public:

    template<class T>
    static int registerGrammarParser(const std::string & name);

    static std::shared_ptr<BaseDSLParser> getParser(
        const std::string & name
    );

};

}
```

---

## Registering a parser

A DSL parser registers itself using:

```
GrammarParserRegistry::registerGrammarParser<MyParser>(
    "my_dsl"
);
```

The registry stores a factory function capable of creating parser instances.

The concrete parser type is hidden from the rest of the application.

---

## Retrieving a parser

A parser can later be retrieved by name:

```
auto parser =
    GrammarParserRegistry::getParser("my_dsl");
```

This mechanism allows ASSIST components to use DSLs without knowing their implementation.

---

# Function Registry

## Purpose

The `Registry` class manages functions exposed by DSLs.

Functions provide the connection between the DSL language and native C++ code.

```
class Registry {

public:

    using Function =
        std::function<ValuePtr(const CallContext&)>;

    static int registerFunction(
        const std::string& name,
        Function function
    );

    static Function* find(
        const std::string& name
    );

};
```

---

## Function registration

A DSL can expose a function:

```
Registry::registerFunction(
    "createComponent",
    [](const CallContext& ctx)
    {
        ...
    }
);
```

The function can then be called from a parsed DSL expression.

---

# Runtime values

The execution engine manipulates values through the common `Value` interface.

```
class Value {
public:
    virtual ~Value() = default;
};
```

Several value types are provided:

| Class | Role |
|---|---|
| `BoolValue` | Boolean values |
| `NumberValue` | Numeric values |
| `StringValue` | Text values |
| `IdValue` | Identifiers |
| `RefValue` | References |
| `NodeValue` | ASSIST nodes |
| `ListValue` | Lists |
| `TypeValue` | Component descriptions |

This abstraction allows expressions to manipulate different types while keeping a unified interface.

---

# Variable Environment

The `Environment` class stores variables during execution.

```
class Environment {

public:

    void set(
        const std::string& name,
        ValuePtr value
    );

    ValuePtr get(
        const std::string& name
    ) const;

};
```

Variables are stored inside the execution context and can be reused by later expressions.

---

# Execution Context

The `ExecutionContext` gathers all information required during execution.

It contains:

- the current ASSIST node context,
- the variable environment.

```
class ExecutionContext {

public:

    core::BaseNodeContext * nodeContext;

    Environment environment;

};
```

Every expression receives this context when executed.

---

# Expressions

Expressions represent executable elements of a DSL program.

The main expression types are:

- `ValueExpression`
- `CallExpression`
- `TypeExpression`

Each expression implements:

```
ValuePtr execute(
    ExecutionContext& context
);
```

During execution, expressions can create objects, call functions or update variables.

---

# Program execution

The root object is the `Program`.

```
class Program {

public:

    std::vector<ExpressionPtr> expressions;

    void execute(
        core::BaseNodeContext * context
    );

};
```

The program executes expressions sequentially in a shared execution context.

This provides a simple execution model while allowing DSLs to interact with the ASSIST object hierarchy.
