//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_EPUB_PARSER_HPP
#define MEMORA_EPUB_PARSER_HPP

#include "document_parser.hpp"

namespace memora::ingestion {

    class EpubParser : public IDocumentParser {
    public:
        std::expected<std::unique_ptr<Document>, ParseError>
            parse(const std::string& path) override;
    };

} // namespace memora::ingestion

#endif //MEMORA_EPUB_PARSER_HPP
