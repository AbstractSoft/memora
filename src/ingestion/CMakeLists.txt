add_library(ingestion STATIC
        epub_parser.cpp pdf_parser.cpp html_parser.cpp)
target_include_directories(ingestion PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ingestion PUBLIC document LibXml2::LibXml2)