//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_DOCUMENT_HPP
#define MEMORA_DOCUMENT_HPP

#pragma once
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include "chunk.hpp"
#include "concept_node.hpp"

namespace memora::document {
    class Document {
    public:
        struct Metadata {
            std::string title;
            std::string author;
            std::string source_uri;
            std::string format; // "epub", "pdf", etc.
            // ...
        };

        struct Section {
            std::string heading;
            int level;
            std::string content; // or paragraphs
            std::vector<Section> subsections;
            // ...
        };

        explicit Document(Metadata meta) : metadata_(std::move(meta)) {
        }

        // Add a top-level section
        void add_section(Section sec) { sections_.push_back(std::move(sec)); }

        // Chunk into retrievable units (semantic-aware, not just token count)
        std::vector<Chunk> chunk_by_semantic_boundaries() const;

        const Metadata &metadata() const { return metadata_; }
        const std::vector<Section> &sections() const { return sections_; }

    private:
        Metadata metadata_;
        std::vector<Section> sections_;
    };
} // namespace memora::document

#endif //MEMORA_DOCUMENT_HPP
