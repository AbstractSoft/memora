//
// Created by Eduard Ghergu on 25.05.2026.
//

#ifndef MEMORA_CONCEPT_GRAPH_HPP
#define MEMORA_CONCEPT_GRAPH_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include "relation.hpp"
#include "../document/concept_node.hpp"

namespace memora::ontology {
    class ConceptGraph {
    public:
        // Extract concepts from a document (headings, bold terms, entity recognition)
        void extract_from(const Document &doc);

        // Add a directed relation between concepts
        void add_relation(const std::string &from, RelationType type, const std::string &to);

        // Query the graph: find concepts related to a given concept (distance-limited)
        std::vector<std::string> get_related_concepts(const std::string &concept,
                                                      int max_distance = 2) const;

        // Graph‑based scoring: distance between two concepts
        float distance(const std::string &concept_a, const std::string &concept_b) const;

    private:
        std::unordered_map<std::string, ConceptNode> nodes_;
        // edges stored in adjacency lists
    };
} // namespace memora::ontology

#endif //MEMORA_CONCEPT_GRAPH_HPP
