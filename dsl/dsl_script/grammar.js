function commaSep1(rule) {
    return seq(rule, repeat(seq(',', rule)));
}

module.exports = grammar({

    name: "grammar_script",

    extras: $ => [
        /\s+/,
        $.comment
    ],

    word: $ => $.identifier,

    rules: {

        //==============================================================
        // Root
        //==============================================================

        source_file: $ => repeat($.statement),


        //==============================================================
        // Statements
        //==============================================================

        statement: $ =>
            choice(
                $.assignment,
                $.call
            ),

        //==============================================================
        // Assignment
        //
        // A : TriangleGeometry()
        // D = FindDistance(A,B)
        //
        //==============================================================

         assignment: $ =>
             seq(field("variable", $.identifier),
                 ":",
                 field("value", $.literal_value)
             ),

        //==============================================================
        // Function call
        //
        // Foo()
        // Foo(A,B)
        // Foo(A,B,x:10)
        //
        //==============================================================

         call: $ => seq(field("function",$.identifier),
                        "(",
                        optional(field("arguments",$.argument_list)),
                        ")"
                    ),


        //==============================================================
        // Argument list
        //
        // Foo(
        //     A,
        //     B,
        //     epsilon:1e-4
        // )
        //
        //==============================================================

        argument_list: $ => seq($.argument,repeat(seq(",",$.argument))),

        argument: $ => choice($.named_argument,$.regular_argmunent),

        regular_argmunent: $ => $.identifier,

        named_argument: $ => seq(field("name",$.identifier),
                                 ":",
                                 field("value",$.literal_value)
                            ),

        //==============================================================
        // Values
        //
        // A
        // A.point
        // Foo()
        // 1e-4
        //
        //==============================================================

         literal_value: $ =>
             choice(
                 $.call,
                 $.type_identifier,
                 $.string,
                 $.number,
                 $.boolean,
                 $.list
             ),


         list: $ =>
             seq(
                 "[",
                 optional(
                     seq(
                         $.literal_value,
                         repeat(
                             seq(
                                 ",",
                                 $.literal_value
                             )
                         )
                     )
                 ),
                 "]"
             ),


        //==============================================================
        // Literals
        //==============================================================

        boolean: _ => choice("True","False"),

        string: _ => token(seq('\'',
                               repeat(choice(/[^\'\\]/,/\\./)),
                               '\'')),

        number: _ => token(/[+-]?[0-9]+(\.[0-9]+)?([eE][+-]?[0-9]+)?/),

        //==============================================================
        // Identifier
        //==============================================================

        identifier: _ => /[A-Za-z_][A-Za-z0-9_]*/,

        type_identifier: $ => seq(field("classname",$.identifier),
                                  optional(field("templatename",$.template_arguments))),

        template_arguments: $ => seq('<',commaSep1($.identifier),'>'),

        //==============================================================
        // Comments
        //==============================================================

        comment: _ => token(choice(seq("//",/.*/),seq("#",/.*/)))

    }
});
