module.exports = grammar({

    name: "grammar_section",

    externals: $ => [
        $.content
    ],

    rules: {

        source_file: $ =>
            repeat($.section),

        section: $ => seq(
            "@",
            field("name", $.identifier),
            ":",
            field("content", $.content)
        ),

        identifier: _ =>
            /[A-Za-z_][A-Za-z0-9_]*/
    }
});
