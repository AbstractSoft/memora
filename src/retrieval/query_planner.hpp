//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_QUERY_PLANNER_HPP
#define MEMORA_QUERY_PLANNER_HPP

#pragma once
#include <string>
#include <vector>
#include "../indexing/hybrid_index.hpp"
#include "../ontology/concept_graph.hpp"
#include "../scoring/scorer.hpp"

namespace memora::retrieval {
    class QueryPlanner {
    public:
        QueryPlanner(indexing::HybridIndex &index,
                     ontology::ConceptGraph &graph,
                     scoring::IScorer &scorer)
            : index_(index), graph_(graph), scorer_(scorer) {
        }

        // Decide retrieval strategy, execute search, and re-score
        std::vector<indexing::HybridIndex::SearchResult>
        retrieve(const std::string &query, int top_k = 10) const;

    private:
        indexing::HybridIndex &index_;
        ontology::ConceptGraph &graph_;
        scoring::IScorer &scorer_;
    };
} // namespace memora::retrieval

#endif //MEMORA_QUERY_PLANNER_HPP
