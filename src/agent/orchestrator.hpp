//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_ORCHESTRATOR_HPP
#define MEMORA_ORCHESTRATOR_HPP

#pragma once
#include <string>
#include <vector>
#include "../retrieval/query_planner.hpp"
#include "llm_interface.hpp"

namespace memora::agent {
    struct Answer {
        std::string text;
        std::vector<std::string> sources; // chunk IDs or URIs
    };

    class Orchestrator {
    public:
        Orchestrator(retrieval::QueryPlanner &planner, LLMInterface &llm)
            : planner_(planner), llm_(llm) {
        }

        Answer process_query(const std::string &query);

    private:
        retrieval::QueryPlanner &planner_;
        LLMInterface &llm_;
    };
} // namespace memora::agent

#endif //MEMORA_ORCHESTRATOR_HPP
