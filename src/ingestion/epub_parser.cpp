//
// Created by Eduard Ghergu on 25.05.2026.
//

#include "epub_parser.hpp"
#include <libxml/parser.h>
#include <libxml/tree.h>
// ... actual parsing logic, extract spine, chapters, clean text ...

namespace memora::ingestion {
    std::expected<std::unique_ptr<Document>, ParseError>
    EpubParser::parse(const std::string &path) {
        // TODO: open ZIP container, parse container.xml, extract OPF,
        //       iterate over spine items, extract XHTML content.
        //       Build a Document with sections and paragraphs.
        return std::unexpected(ParseError::extraction_failed);
    }
} // namespace memora::ingestion
