# memora

Agentic RAG second brain for programming, books (and more) in C++23.

## Architecture

- **Ingestion**: EPUB (primary), PDF, HTML parsers producing structured `Document` objects.
- **Document model**: Sections → Chunks with metadata.
- **Indexing**: Hybrid (dense vector + lexical) via FAISS / hnswlib and BM25.
- **Ontology**: Concept graph extracted from headings, entities, and relations.
- **Retrieval**: Query planner that combines graph lookup, vector search, and full text.
- **Scoring**: Heuristic reranker (→ ML-based later) with weights for semantic, lexical, graph, source, recency.
- **Agent**: Orchestrator that feeds retrieved evidence + context into an LLM.

## Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg.cmake   # if using vcpkg
cmake --build .