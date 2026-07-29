# dsl_plugins

## Overview

`dsl_plugins` is an initialization DSL used to declare the ASSIST plugins required during the loading of a document.

Its purpose is to define which extensions must be loaded before parsing and interpreting the other DSL sections.

The plugin list is processed at the beginning of the loading process, before the creation of the final `assist_ast`.

This mechanism ensures that all required components, parsers and factories are available before the document is interpreted.

---

## Role in the loading pipeline

`dsl_plugins` is the first step of the ASSIST loading workflow.

The global process is:

```
Plugin declaration
        |
        v
Load ASSIST plugins
        |
        v
Initialize DSL parsers
        |
        v
Parse document sections
        |
        v
Generate assist_ast
```

The plugin declaration provides the runtime environment required by the following parsing stages.

---

## Syntax

The syntax consists of a comma-separated list of plugin names.

Example:

```
Sofa,MyCustomPlugin,MechanicalPlugin
```

Each plugin name is a simple token.

Whitespace is ignored.

---

## Grammar

The root rule accepts an optional plugin list:

```
source_file:
    optional(plugin_list)
```

The plugin list is defined as:

```
plugin_list:
    plugin
    repeat("," plugin)
```

A plugin is any sequence of characters that does not contain a comma or whitespace:

```
plugin:
    /[^,\s]+/
```

---

## Examples

A simple plugin declaration:

```
Sofa
```

Multiple plugins:

```
Sofa,ASSIST,MyRobotPlugin
```

The following forms are equivalent:

```
Sofa,ASSIST,RobotPlugin
```

and:

```
Sofa, ASSIST, RobotPlugin
```

because whitespace is ignored by the grammar.

---

## Plugin loading

After parsing, each plugin identifier is used by ASSIST to load the corresponding extension.

Conceptually:

```
for(plugin : plugin_list)
{
    PluginManager::load(plugin);
}
```

The loading phase may provide:

- new ASSIST components,
- new object factories,
- new DSL parsers,
- additional runtime functions.

---

## Interaction with other DSLs

`dsl_plugins` does not interpret model descriptions.

Its role is to prepare the environment required by other DSLs.

For example:

```
MyRobotPlugin

@assist:

robot : MyRobotComponent
```

The `MyRobotPlugin` must be loaded before the `@assist` section is interpreted, otherwise the component type may not be available.

---

## Position in the document

The plugin declaration is expected to be processed before other DSL sections.

A typical ASSIST document loading order is:

```
@plugins:

Sofa,MyPlugin


@assist:

root : MyComponent
```

The plugin information is used to initialize the parsing environment before processing the remaining content.

