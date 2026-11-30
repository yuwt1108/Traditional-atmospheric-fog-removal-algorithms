cmake_minimum_required(VERSION 3.16)
project(Dehaze LANGUAGES CXX)

find_package(OpenCV 4.5.5 EXACT REQUIRED COMPONENTS core imgproc)
add_library(Dehaze SHARED Demo/szpt.cpp)
target_compile_features(Dehaze PUBLIC cxx_std_17)
target_compile_definitions(Dehaze PRIVATE SZPT_EXPORTS)
if(WIN32)
    target_compile_definitions(Dehaze INTERFACE SZPT_USE_DLL)
    target_compile_options(Dehaze PRIVATE /utf-8)
endif()
target_include_directories(Dehaze PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Demo>
    $<INSTALL_INTERFACE:include>
    ${OpenCV_INCLUDE_DIRS})
target_link_libraries(Dehaze PUBLIC ${OpenCV_LIBS})

install(TARGETS Dehaze LIBRARY DESTINATION lib RUNTIME DESTINATION bin ARCHIVE DESTINATION lib)
install(FILES Demo/szpt.h DESTINATION include)

include(CTest)
if(BUILD_TESTING)
    add_executable(dehaze_smoke library/smoke_test.cpp)
    target_link_libraries(dehaze_smoke PRIVATE Dehaze)
    add_test(NAME dehaze_smoke COMMAND dehaze_smoke)

    add_executable(dehaze_percentile_test library/validation/percentile_test.cpp)
    target_link_libraries(dehaze_percentile_test PRIVATE Dehaze)
    add_test(NAME dehaze_percentile_test COMMAND dehaze_percentile_test)
endif()
