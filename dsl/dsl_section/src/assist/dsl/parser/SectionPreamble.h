#pragma once

#include <cstddef>
#include <string>
#include <utility>

namespace assist::dsl::detail {

struct SectionPreamble {
    std::string grammarSource;
    std::string description; // Exact file bytes before the first @section:.
};

// Section headings must start at column zero. Whitespace around the
// identifier is accepted just as in the outer Tree-sitter grammar.
inline bool startsSectionHeader(const std::string& source,
                                std::size_t begin, std::size_t end)
{
    if (begin >= end || source[begin] != '@') return false;
    std::size_t pos = begin + 1;
    while (pos < end && (source[pos] == ' ' || source[pos] == '\t')) ++pos;
    if (pos == end ||
        !((source[pos] >= 'a' && source[pos] <= 'z') ||
          (source[pos] >= 'A' && source[pos] <= 'Z') || source[pos] == '_'))
        return false;
    do {
        ++pos;
    } while (pos < end &&
             ((source[pos] >= 'a' && source[pos] <= 'z') ||
              (source[pos] >= 'A' && source[pos] <= 'Z') ||
              (source[pos] >= '0' && source[pos] <= '9') ||
              source[pos] == '_'));
    while (pos < end && (source[pos] == ' ' || source[pos] == '\t')) ++pos;
    return pos < end && source[pos] == ':';
}

// The description is free-form text, not Tree-sitter syntax. Mask it only
// for the OUTER grammar, preserving byte offsets, CR/LF and all content
// after the first section header for the specialized parsers.
inline SectionPreamble splitSectionPreamble(const std::string& source)
{
    SectionPreamble result{source, {}};
    std::size_t firstSection = source.size();
    std::size_t lineBegin = 0;
    while (lineBegin < source.size()) {
        const std::size_t newline = source.find('\n', lineBegin);
        const std::size_t lineEnd = newline == std::string::npos
            ? source.size() : newline;
        if (startsSectionHeader(source, lineBegin, lineEnd)) {
            firstSection = lineBegin;
            break;
        }
        if (newline == std::string::npos) break;
        lineBegin = newline + 1;
    }

    result.description = source.substr(0, firstSection);
    for (std::size_t i = 0; i < firstSection; ++i) {
        if (source[i] != '\n' && source[i] != '\r')
            result.grammarSource[i] = ' ';
    }
    return result;
}

} // namespace assist::dsl::detail
