//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_HEURISTIC_SCORER_HPP
#define MEMORA_HEURISTIC_SCORER_HPP

#include <vector>
#include "scorer.hpp"
#include "../indexing/hybrid_index.hpp"   // SearchResult

namespace memora::scoring {
    struct Weights {
        float semantic;
        float lexical;
        float graph;
        float source; // boost for headings, code blocks, etc.
        float recency;
    };

    class HeuristicScorer : public IScorer {
    public:
        explicit HeuristicScorer(Weights w) : weights_(w) {
        }

        // Re-rank search results using feature signals
        std::vector<indexing::HybridIndex::SearchResult>
        rescore(const std::string &query,
                const std::vector<indexing::HybridIndex::SearchResult> &candidates,
                const ontology::ConceptGraph &graph,
                const Document *doc_context = nullptr) const override;

    private:
        Weights weights_;
        // helper: lexical match strength, embedding similarity proxy, etc.
    };
} // namespace memora::scoring

#endif //MEMORA_HEURISTIC_SCORER_HPP
