# CMake generated Testfile for 
# Source directory: C:/Users/ASUS/CLionProjects/search_engine
# Build directory: C:/Users/ASUS/CLionProjects/search_engine/cmake-build-debug
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(SearchEngineTests "C:/Users/ASUS/CLionProjects/search_engine/cmake-build-debug/SearchEngineTests.exe")
set_tests_properties(SearchEngineTests PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/ASUS/CLionProjects/search_engine/CMakeLists.txt;57;add_test;C:/Users/ASUS/CLionProjects/search_engine/CMakeLists.txt;0;")
subdirs("_deps/googletest-build")
subdirs("_deps/nlohmann_json-build")
