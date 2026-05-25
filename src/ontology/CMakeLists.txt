add_library(ontology STATIC concept_graph.cpp)
target_include_directories(ontology PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ontology PUBLIC SQLite::SQLite3 document)