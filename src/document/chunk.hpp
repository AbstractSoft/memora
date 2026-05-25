//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_CHUNK_HPP
#define MEMORA_CHUNK_HPP

#include <string>
#include <vector>
#include <optional>

namespace memora::document {
    struct Chunk {
        std::string id; // unique
        std::string text;
        std::string source_doc_id;
        std::optional<int> section_index;
        std::optional<int> paragraph_index;
        // Could store embedding vector here or keep separate
    };
} // namespace memora::document

#endif //MEMORA_CHUNK_HPP
