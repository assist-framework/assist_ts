module.exports = grammar({

    name: "grammar_plugins",

    extras: $ => [ /\s/ ],

    rules: {

        source_file: $ => optional($.plugin_list),

        plugin_list: $ => seq(
            $.plugin,
            repeat(seq(',', $.plugin)),
            // Existing scenes commonly keep a trailing comma while editing
            // the plugin list. It is syntactically harmless and must not
            // prevent an otherwise valid TS scene from loading.
            optional(',')
        ),

        plugin: _ => /[^,\s]+/
    }
});
