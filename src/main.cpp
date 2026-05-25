//
// Created by Eduard Ghergu on 25.05.2026.
//
#include <iostream>
#include <memory>
#include "ingestion/document_parser.hpp"
#include "document/document.hpp"
#include "indexing/hybrid_index.hpp"
#include "ontology/concept_graph.hpp"
#include "retrieval/query_planner.hpp"
#include "scoring/heuristic_scorer.hpp"
#include "agent/orchestrator.hpp"

int main(int argc, char* argv[]) {
    // 1. Ingestion – parse an EPUB file
    auto parser = std::make_unique<ingestion::EpubParser>();
    auto doc = parser->parse("example.epub");
    if (!doc) {
        std::cerr << "Failed to parse document\n";
        return 1;
    }

    // 2. Chunk and index
    auto chunks = doc->chunk_by_semantic_boundaries();
    indexing::HybridIndex index;
    index.add_chunks(chunks);

    // 3. Build simple concept graph from headings and entities
    ontology::ConceptGraph graph;
    graph.extract_from(*doc);

    // 4. Scoring pipeline
    scoring::HeuristicScorer scorer(scoring::Weights{
        .semantic = 0.4,
        .lexical  = 0.3,
        .graph    = 0.2,
        .source   = 0.1,
        .recency  = 0.0
    });

    // 5. Retrieval orchestrator
    retrieval::QueryPlanner planner(index, graph, scorer);

    // 6. Agent (LLM wrapper placeholder)
    agent::LLMInterface llm;   // e.g., local llama.cpp or API
    agent::Orchestrator agent(planner, llm);

    // 7. Interactive loop (or serve via API)
    std::string query;
    while (std::getline(std::cin, query)) {
        if (query.empty()) break;
        auto answer = agent.process_query(query);
        std::cout << ">>> " << answer.text << "\n";
        for (auto& source : answer.sources)
            std::cout << "  [source: " << source << "]\n";
    }
    return 0;
}