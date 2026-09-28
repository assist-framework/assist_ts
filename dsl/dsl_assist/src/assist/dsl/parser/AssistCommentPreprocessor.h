#pragma once

#include <cctype>
#include <cstddef>
#include <string>
#include <vector>

namespace assist::dsl::detail {

// Tree-sitter's assist grammar deliberately keeps comments as top-level AST
// entries so comments between two nodes are not swallowed by the previous
// node. The downside is that a comment between a node header/attribute and the
// following attribute would otherwise terminate the node.
//
// For parsing only, mask exactly those comment/blank-line runs that are
// followed by an attribute continuation ('.', '[' or '@'). The replacement is
// byte-for-byte (spaces only, including the trivia newlines), so Tree-sitter byte offsets still point into the
// untouched source that is used to build the AST. Comments between nodes are
// left intact and therefore remain normal comment AST entries.
inline std::string maskAssistAttributeTrivia(const std::string& source)
{
    struct Line {
        std::size_t begin;
        std::size_t end; // excludes '\n', includes a possible '\r'
    };

    if (source.empty())
        return source;

    std::vector<Line> lines;
    lines.reserve(64);

    std::size_t begin = 0;
    while (begin < source.size()) {
        std::size_t end = source.find('\n', begin);
        if (end == std::string::npos)
            end = source.size();

        lines.push_back({begin, end});

        if (end == source.size())
            break;
        begin = end + 1;
    }

    const auto firstNonHorizontalSpace = [&](const Line& line) {
        std::size_t i = line.begin;
        while (i < line.end &&
               (source[i] == ' ' || source[i] == '\t' || source[i] == '\r'))
            ++i;
        return i;
    };

    const auto isBlank = [&](const Line& line) {
        const std::size_t i = firstNonHorizontalSpace(line);
        return i >= line.end;
    };

    const auto isComment = [&](const Line& line) {
        const std::size_t i = firstNonHorizontalSpace(line);
        if (i >= line.end)
            return false;
        if (source[i] == '#')
            return true;
        return source[i] == '/' && i + 1 < line.end && source[i + 1] == '/';
    };

    const auto isAttributeContinuation = [&](const Line& line) {
        const std::size_t i = firstNonHorizontalSpace(line);
        if (i >= line.end)
            return false;
        return source[i] == '.' || source[i] == '[' || source[i] == '@';
    };

    std::string masked = source;

    for (std::size_t lineIndex = 0; lineIndex < lines.size();) {
        if (!isBlank(lines[lineIndex]) && !isComment(lines[lineIndex])) {
            ++lineIndex;
            continue;
        }

        const std::size_t triviaBegin = lineIndex;
        std::size_t next = lineIndex;
        while (next < lines.size() &&
               (isBlank(lines[next]) || isComment(lines[next])))
            ++next;

        // Only trivia immediately preceding another node attribute belongs to
        // the current node. Trivia preceding another node remains visible to
        // Tree-sitter as ordinary source-level comments/newlines.
        if (next < lines.size() && isAttributeContinuation(lines[next])) {
            const std::size_t byteBegin = lines[triviaBegin].begin;
            const std::size_t byteEnd = lines[next].begin;
            for (std::size_t i = byteBegin; i < byteEnd; ++i)
                masked[i] = ' ';
        }

        lineIndex = next;
    }

    return masked;
}

} // namespace assist::dsl::detail
