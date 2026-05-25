//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_SCORER_HPP
#define MEMORA_SCORER_HPP

#include <vector>
#include <string>
#include "../indexing/hybrid_index.hpp"
#include "../ontology/concept_graph.hpp"

class Document; // forward

namespace memora::scoring {
    // Base scorer interface
    class IScorer {
    public:
        virtual ~IScorer() = default;

        virtual std::vector<indexing::HybridIndex::SearchResult>
        rescore(const std::string &query,
                const std::vector<indexing::HybridIndex::SearchResult> &candidates,
                const ontology::ConceptGraph &graph,
                const Document *doc_context = nullptr) const = 0;
    };
} // namespace memora::scoring

#endif //MEMORA_SCORER_HPP
