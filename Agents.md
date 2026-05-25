# Agents in KnowledgeBrain

The **KnowledgeBrain** system is built as an agentic RAG (Retrieval-Augmented Generation) pipeline.  
Agents are responsible for interpreting user queries, planning which retrieval strategies to use, executing searches across multiple indexes and the concept graph, re‑ranking results with a scoring pipeline, and finally constructing an informed answer (optionally with the help of an LLM).

This document outlines the agent architecture, its components, and the reasoning behind the design.

---

## Overview

An agent in KnowledgeBrain is not a single monolithic module but a coordinated set of components that act together to turn a natural language question into a precise, sourced answer. The key idea is to combine **semantic search**, **lexical/Boolean search**, and **graph traversal** under a unified planner that can choose the most effective strategy depending on the query type.

The agent does **not** hold state across queries by default (a stateless RAG agent), but the system is designed so that conversation history or user context can be injected later.

---

## Agent Components

### 1. Query Planner (`retrieval::QueryPlanner`)

The query planner is the brain of the retrieval step. Given a user query, it:

- Classifies the query intent (e.g., concept definition, code example lookup, comparison, “where is … discussed?”).
- Selects one or more retrieval back‑ends:
  - **Graph lookup** – when the query maps to a known concept in the ontology (e.g., “What is RAII?” directly fetches the RAII node and its neighbours).
  - **Vector (dense) search** – for fuzzy, semantic matches when wording differs from the index (e.g., “error handling in modern C++”).
  - **Lexical (keyword) search** – for exact technical terms, code symbols, or precise phrases (e.g., `std::unique_ptr`).
- Combines the results from different sources into a single candidate list.
- Passes the candidates to the **scoring pipeline** for re‑ranking.

The planner is implemented in `src/retrieval/query_planner.hpp`. It holds references to the hybrid index and the concept graph, making it easy to extend with new retrieval strategies.

### 2. Hybrid Index (Searcher)

Although the index itself is not an “agent”, the planner talks to it. The `indexing::HybridIndex` wraps:

- **Vector index** – backed by FAISS or hnswlib, storing dense embeddings of chunks.
- **Lexical index** – an inverted index providing BM25 or similar keyword scoring.

This dual index ensures high recall for both conceptual and exact‑match queries.

### 3. Concept Graph (`ontology::ConceptGraph`)

The ontology gives the agent a “second‑brain” memory of how ideas relate. It is used for:

- Looking up known concepts directly (avoiding unnecessary search).
- Finding related concepts (e.g., when the user asks about “ownership” the system can also surface “RAII” and “smart pointers”).
- Graph‑distance scoring – a feature in the scoring layer that boosts chunks connected to query concepts.

Nodes in the graph represent concepts, chapters, or even code patterns. Edges are typed (e.g., `defines`, `example_of`, `contrasts_with`).

### 4. Scoring Pipeline (`scoring::IScorer`)

The initial search returns a list of candidates that may still be noisy. The **scorer** re‑ranks them using a weighted combination of signals:

- **Semantic** – cosine similarity between query and chunk embedding.
- **Lexical** – BM25 / exact match strength.
- **Graph** – distance or relation strength to query concepts.
- **Source type** – boost for titles, definitions, code blocks, etc.
- **Recency** (if date metadata exists).

The current default implementation is `HeuristicScorer` (weights configurable at runtime). The interface is ready for a future ML‑based reranker (`MLRanker`) that can learn from user feedback (clicks, thumbs‑up/down).

### 5. LLM Interface (`agent::LLMInterface`)

The LLM interface abstracts the generative part. It can be:

- A local model served by llama.cpp or similar.
- A remote API (OpenAI, Anthropic, etc.).

The interface receives a prompt built from the retrieved evidence (chunks + graph context) and returns a text answer. This component is intentionally thin – it does **not** do planning or retrieval itself, adhering to the principle of keeping retrieval logic inside C++ for speed and control.

The prompt includes:

- The user query.
- The top‑ranked chunks with source citations.
- A brief summary of related concepts from the graph.
- Instructions to answer only from the provided context (to avoid hallucinations).

### 6. Orchestrator (`agent::Orchestrator`)

The orchestrator ties everything together. Its `process_query()` method performs the following steps:

1. **Receive** the user query.
2. **Call** the `QueryPlanner` to retrieve and re‑rank evidence.
3. **Construct** a prompt from the evidence, graph context, and query.
4. **Invoke** the LLM interface.
5. **Return** an `Answer` object containing the final text and a list of source identifiers.

This component is the entry point for the interactive loop (or a future REST API). Because the planner and scorer are injected, the orchestrator is testable and configurable.

---

## Data Flow Diagram (per query)

User Query
│
▼
Orchestrator
│
▼
QueryPlanner ──► HybridIndex (vector + lexical)
│ │
│ ▼
│ Candidate List
│
▼
Scorer (Heuristic / ML)
│
▼
Re‑ranked Candidates
│
▼
Prompt Builder (Orchestrator)
│
▼
LLM Interface
│
▼
Final Answer + Sources

---

## Agentic Behaviour and Future Extensions

The current design implements a **single‑shot retrieval agent**. Future iterations can add:

- **Multi‑step reasoning**: The planner could decompose a query into sub‑questions, perform multiple retrievals, and combine results (e.g., “Explain X and compare with Y”).
- **Memory / context**: Storing past interactions to refine future searches (e.g., a user study session).
- **Feedback loop**: Incorporating explicit feedback to update the scoring model weights online, or even fine‑tune the LLM prompt.
- **Tool use**: The agent could fetch external documentation, run code snippets in a sandbox, or access a developer’s personal notes if integrated.

The modular C++ structure (planner → scorer → LLM) makes it straightforward to extend without rewriting the whole system.

---

## Implementation Notes

- All major components are **stateless with respect to queries** (except the graph and index, which persist knowledge).
- The planner uses **C++23** features like `std::expected` for error handling and `std::span` for efficient data passing.
- The scoring interface is polymorphic (`IScorer`) to allow swapping heuristic and ML rankers at runtime.
- The ontology graph is stored in SQLite for portability; heavier graph databases (Neo4j) can be added later by implementing a new `ConceptGraph` backend that adheres to the same interface.

---

## Summary

The KnowledgeBrain agent is a practical, focused RAG agent that emphasises **precise retrieval over generative guessing**. By combining a hybrid search, a concept graph, and a tunable scoring layer, it acts as a true “second brain” for technical knowledge, capable of answering both “find the exact code” and “explain the concept” with equal reliability.