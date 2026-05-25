cmake_minimum_required(VERSION 3.25)
project(memora
        VERSION 1.0.0
        DESCRIPTION "Agentic RAG second-brain in C++23"
        LANGUAGES CXX)

# C++23 standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Optional: use C++23 import std; in the future (module support)
# set(CMAKE_CXX_SCAN_FOR_MODULES ON)

# ---- Dependencies ----
# Find or fetch third-party libraries; adapt to your environment (vcpkg/Conan/system)
#find_package(Boost REQUIRED COMPONENTS program_options) # for CLI
#find_package(faiss REQUIRED)            # vector search
#find_package(ICU REQUIRED COMPONENTS uc i18n)  # Unicode / text processing
#find_package(LibXml2 REQUIRED)          # EPUB XML parsing
#find_package(SQLite3 REQUIRED)          # graph storage (lightweight)
# PDF extraction: could use PoDoFo or pdfium; we'll leave it as optional
# find_package(PDFIUM) etc.

# ---- Subdirectories ----
add_subdirectory(src/ingestion)
add_subdirectory(src/document)
add_subdirectory(src/indexing)
add_subdirectory(src/ontology)
add_subdirectory(src/retrieval)
add_subdirectory(src/scoring)
add_subdirectory(src/agent)

# ---- Main executable ----
add_executable(memora
        src/main.cpp
        src/ingestion/document_parser.hpp
        src/ingestion/epub_parser.hpp
        src/ingestion/epub_parser.cpp
        src/document/document.cpp
        src/document/document.hpp
        src/document/chunk.hpp
        src/indexing/hybrid_index.hpp
        src/ontology/concept_graph.hpp
        src/scoring/heuristic_scorer.hpp
        src/scoring/scorer.hpp
        src/agent/orchestrator.hpp
        src/retrieval/query_planner.hpp)
target_link_libraries(memora
        PRIVATE
        ingestion
        document
        indexing
        ontology
        retrieval
        scoring
        agent
        Boost::program_options
)
target_include_directories(memora PRIVATE ${CMAKE_SOURCE_DIR}/src)

# ---- Tests (optional) ----
enable_testing()
add_subdirectory(tests)