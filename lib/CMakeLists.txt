cmake_minimum_required(VERSION 3.16)
project(Dehaze LANGUAGES CXX)

option(DEHAZE_BUILD_EXAMPLE "Build the video preview (requires a display)" OFF)
set(opencv_components core imgproc)
if(DEHAZE_BUILD_EXAMPLE)
    list(APPEND opencv_components videoio highgui)
endif()
find_package(OpenCV 4.5.5 EXACT REQUIRED COMPONENTS ${opencv_components})

add_library(Dehaze SHARED szpt.cpp)
target_compile_features(Dehaze PUBLIC cxx_std_17)
target_compile_definitions(Dehaze PRIVATE SZPT_EXPORTS)
if(WIN32)
    target_compile_definitions(Dehaze INTERFACE SZPT_USE_DLL)
endif()
if(MSVC)
    add_compile_options(/utf-8)
    target_compile_options(Dehaze PRIVATE /utf-8)
endif()
target_include_directories(Dehaze PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
    ${OpenCV_INCLUDE_DIRS})
target_link_libraries(Dehaze PUBLIC ${OpenCV_LIBS})

install(TARGETS Dehaze LIBRARY DESTINATION lib RUNTIME DESTINATION bin ARCHIVE DESTINATION lib)
install(FILES szpt.h DESTINATION include)

include(CTest)
if(BUILD_TESTING)
    add_executable(dehaze_smoke smoke_test.cpp)
    target_link_libraries(dehaze_smoke PRIVATE Dehaze)
    add_test(NAME dehaze_smoke COMMAND dehaze_smoke)
endif()
if(DEHAZE_BUILD_EXAMPLE)
    add_executable(dehaze_example example.cpp)
    target_link_libraries(dehaze_example PRIVATE Dehaze)
endif()
