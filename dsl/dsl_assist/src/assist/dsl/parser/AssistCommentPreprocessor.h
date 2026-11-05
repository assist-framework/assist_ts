#pragma once

#include <cctype>
#include <cstddef>
#include <string>
#include <sstream>
#include <ostream>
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

// The compiled Tree-sitter grammar accepts a plain identifier after the
// leading '.', not a SOFA path containing '/' and '.'. A grammar regeneration
// would change all DSL consumers. For just the explicit "./..." attribute
// syntax, mask path punctuation with identifier characters *for parsing only*.
// The buffer has exactly the original byte length, so parseAttributeProxyOut/
// parseAttributeProxyIn still extract the unmodified "/Node/Object.data" from
// the original source via Tree-sitter's byte offsets.
//
// Only attribute lines beginning "./" are rewritten. Ordinary connections,
// comments, XML and general ASSIST attributes are left untouched.
inline std::string maskAssistSofaAttributePaths(std::string masked)
{
    std::size_t start = 0;
    while (start < masked.size()) {
        const auto endPos = masked.find('\n', start);
        const auto end = endPos == std::string::npos ? masked.size() : endPos;
        std::size_t index = start;
        while (index < end && (masked[index] == ' ' || masked[index] == '\t'))
            ++index;
        if (index + 2 < end && masked[index] == '.' && masked[index + 1] == '/' &&
            (std::isalnum(static_cast<unsigned char>(masked[index + 2]))
             || masked[index + 2] == '_')) {
            // Keep the initial dot (the grammar's attribute introducer).
            // Replace only the path token, until its assignment/proxy operator.
            for (std::size_t at = index + 1; at < end; ++at) {
                const char ch = masked[at];
                if (ch == ' ' || ch == '\t' || ch == '\r' ||
                    ch == '=' || ch == '~' || ch == '<' || ch == '>' ||
                    ch == '{' || ch == '}')
                    break;
                if (ch == '/' || ch == '.' || ch == '-')
                    masked[at] = '_';
            }
        }
        if (end == masked.size()) break;
        start = end + 1;
    }
    return masked;
}

// A restored/inactive AST section must be commented as ONE block, including
// every embedded XML line. Prefixing only "@xml [" and "]" leaves live XML.
inline void writeDisabledSourceBlock(std::ostream& os,
                                     const std::string& body,
                                     unsigned indent)
{
    std::istringstream lines(body);
    std::string line;
    while (std::getline(lines, line)) {
        for (unsigned i = 0; i < indent; ++i) os << "    ";
        os << "// " << line << '\n';
    }
}

} // namespace assist::dsl::detail
