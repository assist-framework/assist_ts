module.exports = grammar({

    name: "grammar_plugins",

    extras: $ => [ /\s/ ],

    rules: {

        source_file: $ => optional($.plugin_list),

        plugin_list: $ => seq(
            $.plugin,
            repeat(seq(',', $.plugin))
        ),

        plugin: _ => /[^,\s]+/
    }
});
