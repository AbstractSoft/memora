add_library(scoring STATIC heuristic_scorer.cpp)
target_include_directories(scoring PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(scoring PUBLIC indexing ontology)