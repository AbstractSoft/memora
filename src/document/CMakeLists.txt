add_library(document INTERFACE)   # header-only or with a small .cpp
target_include_directories(document INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})