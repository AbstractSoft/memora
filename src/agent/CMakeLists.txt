add_library(agent STATIC orchestrator.cpp llm_interface.cpp)
target_include_directories(agent PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(agent PUBLIC retrieval)