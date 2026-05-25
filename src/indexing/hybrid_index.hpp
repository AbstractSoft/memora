//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_HYBRID_INDEX_HPP
#define MEMORA_HYBRID_INDEX_HPP

#include <vector>
#include <string>
#include "vector_index.hpp"
#include "lexical_index.hpp"
#include "../document/chunk.hpp"

namespace memora::indexing {
    class HybridIndex {
    public:
        void add_chunks(const std::vector<Chunk> &chunks);

        // Hybrid search returns ranked chunk IDs with scores
        struct SearchResult {
            std::string chunk_id;
            float score;

            enum class Source { Vector, Lexical, Combined } source;
        };

        std::vector<SearchResult> search(const std::string &query, int top_k = 10) const;

    private:
        VectorIndex vector_index_; // FAISS or hnswlib
        LexicalIndex lexical_index_; // e.g., inverted index with BM25
    };
} // namespace memora::indexing

#endif //MEMORA_HYBRID_INDEX_HPP
