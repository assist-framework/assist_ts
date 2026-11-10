module.exports = grammar({

    name: "grammar_assist",

    extras: $ => [ /\s+/ ],

    externals: $ => [
            $.raw_content,
            $.template
    ],

    rules: {
        source_file: $ => repeat($.assist_entry),

        assist_entry: $ => choice(
            $.node,
            $.data,
            $.connection,
            $.comment,
            $.newline,
        ),

        node: $ => seq(field("identifier",$.identifier), ":", field("type",$.type_identifier), $.newline,
                       repeat($.attribute_modifier)),

        data: $ => seq(field("identifier",$.identifier), ":", "(" , field("type",$.type_identifier), ")", $.newline,
                       repeat($.attribute_modifier)),

        connection: $ => seq($.path, "-", $.path),

        path: $ => seq(field("path_node", $.identifier), optional(seq(".", field("path_attribute",$.path_suffix)))),

        attribute_modifier: $ => seq(choice(
                                         $.attribute_set,
                                         $.attribute_connection,
                                         $.attribute_proxy_in,
                                         $.attribute_proxy_out,
                                         $.attribute_plex_in,
                                         $.attribute_plex_out,
                                         $.text_field
                                    ), $.newline),

        text_field: $ => seq(optional(seq("@",field("parser",$.identifier))), field("raw_content",$.raw_content), "]"),

        attribute_set: $ => choice(seq(".", field("attribute", $.identifier),"=", field("raw_value", $.raw_content), "]"), //Multiline attribute value { VALUE }
                                   seq(".", field("attribute", $.identifier),"=", field("string_value", $.string_value)), //Value with quote
                                   seq(".", field("attribute", $.identifier),"=", field("line_value", $.line_value))), //Single ligne attribute

        attribute_connection: $ => seq(".", field("attribute", $.identifier),"~", field("path", $.path)),

        // Ordinary proxy attributes are identifiers. A SofaRoot may also
        // expose a Data stored inside its @xml[] section, whose canonical
        // route is /Node/Object.data.
        attribute_proxy_in: $ => seq(".", field("attribute", choice($.identifier, $.sofa_route)),"<", field("identifier", $.identifier)),

        attribute_proxy_out: $ => seq(".", field("attribute", choice($.identifier, $.sofa_route)),">", field("identifier", $.identifier)),

        attribute_plex_in: $ => seq(".", field("attribute", choice($.identifier, $.sofa_route)),"{", field("identifier", $.identifier)),

        attribute_plex_out: $ => seq(".", field("attribute", choice($.identifier, $.sofa_route)),"}", field("identifier", $.identifier)),

        string_value: _ => token(/"[^"]*"/),

        line_value: _ => token(/[^\[\r\n][^\r\n]*/),

        identifier: _ => /[A-Za-z_][A-Za-z0-9_]*/,

        // Starts with '/', so it cannot shadow the ordinary identifier rule.
        // Deliberately excludes proxy/multiplex punctuation.
        sofa_route: _ => token(/\/[A-Za-z0-9_\/\.\-]*/),

        namespace: _ => /[A-Za-z_][A-Za-z0-9_]*/,

        path_suffix: _ => token(/[^\s\r\n]+/),

        type_identifier: $ => seq(repeat(seq($.namespace,"::")),
                                  field("class",$.identifier),
                                  optional(seq(field("template",$.template), ">"))
                                  ),

        comment: _ => token(choice(seq("//",/.*/),seq("#",/.*/))),

        newline: _ => /\r?\n/,
    }
});
