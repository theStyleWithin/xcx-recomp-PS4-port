# The PS4 program. Not run by hand: tools/build_ps4.py writes sources.cmake (the lists of files) and then runs this.
cmake_minimum_required(VERSION 3.20)
project(xcx C CXX ASM)
set(PS4_KIT_NETFS OFF CACHE BOOL "" FORCE)
include($ENV{PS4_KIT}/ps4-kit.cmake)
include(${XCX_GEN_DIR}/sources.cmake)   # XCX_RUNTIME, XCX_GUEST, XCX_INCLUDES, XCX_LIBS, XCX_MAIN

add_executable(xcx entry.c ${XCX_RUNTIME} ${XCX_GUEST})
target_compile_features(xcx PRIVATE cxx_std_20)
set_target_properties(xcx PROPERTIES C_STANDARD 11 C_EXTENSIONS ON CXX_EXTENSIONS ON)
target_include_directories(xcx PRIVATE ${XCX_INCLUDES})
target_compile_options(xcx PRIVATE -O2 -fno-strict-aliasing -w)
# The converted game code: -O1 keeps its compile time and size bearable.
set_source_files_properties(${XCX_GUEST} PROPERTIES COMPILE_OPTIONS "-O1;-fvisibility=hidden")
set_source_files_properties(${XCX_MAIN} PROPERTIES COMPILE_DEFINITIONS "main=xcx_main")

target_compile_definitions(ps4kit_runtime PRIVATE PS4_KIT_DATA_DIR="/data/xcx")   # boot-trace.log, crash.log

ps4_kit_link_mesa(xcx)
target_link_libraries(xcx PRIVATE ${XCX_LIBS} -lSceAudioOut -lScePad -lSceUserService)
ps4_kit_app(xcx)
