//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_DOCUMENT_PARSER_HPP
#define MEMORA_DOCUMENT_PARSER_HPP

#include <memory>
#include <string>
#include <expected>
#include "document/document.hpp"

namespace memora::ingestion {

    enum class ParseError {
        file_not_found,
        invalid_format,
        extraction_failed
    };

    // Base interface for all parsers
    class IDocumentParser {
    public:
        virtual ~IDocumentParser() = default;
        virtual std::expected<std::unique_ptr<Document>, ParseError>
            parse(const std::string& path) = 0;
    };

} // namespace memora::ingestion

#endif //MEMORA_DOCUMENT_PARSER_HPP
