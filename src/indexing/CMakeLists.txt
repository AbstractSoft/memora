add_library(indexing STATIC vector_index.cpp lexical_index.cpp hybrid_index.cpp)
target_include_directories(indexing PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(indexing PUBLIC faiss::faiss ICU::uc document)