# CMake generated Testfile for 
# Source directory: /home/gituga/durable-memory-demo
# Build directory: /home/gituga/durable-memory-demo/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[smoke]=] "/home/gituga/durable-memory-demo/build/smoke_test")
set_tests_properties([=[smoke]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/gituga/durable-memory-demo/CMakeLists.txt;60;add_test;/home/gituga/durable-memory-demo/CMakeLists.txt;0;")
add_test([=[validation]=] "/home/gituga/durable-memory-demo/build/validation_test")
set_tests_properties([=[validation]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/gituga/durable-memory-demo/CMakeLists.txt;71;add_test;/home/gituga/durable-memory-demo/CMakeLists.txt;0;")
add_test([=[core_model]=] "/home/gituga/durable-memory-demo/build/core_model_test")
set_tests_properties([=[core_model]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/gituga/durable-memory-demo/CMakeLists.txt;82;add_test;/home/gituga/durable-memory-demo/CMakeLists.txt;0;")
add_test([=[cpm_engine]=] "/home/gituga/durable-memory-demo/build/cpm_engine_test")
set_tests_properties([=[cpm_engine]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/gituga/durable-memory-demo/CMakeLists.txt;93;add_test;/home/gituga/durable-memory-demo/CMakeLists.txt;0;")
add_test([=[export]=] "/home/gituga/durable-memory-demo/build/export_test")
set_tests_properties([=[export]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/gituga/durable-memory-demo/CMakeLists.txt;104;add_test;/home/gituga/durable-memory-demo/CMakeLists.txt;0;")
add_test([=[error_export]=] "/home/gituga/durable-memory-demo/build/error_export_test")
set_tests_properties([=[error_export]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/gituga/durable-memory-demo/CMakeLists.txt;114;add_test;/home/gituga/durable-memory-demo/CMakeLists.txt;0;")
