add_library(retrieval STATIC query_planner.cpp)
target_include_directories(retrieval PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(retrieval PUBLIC indexing ontology scoring)