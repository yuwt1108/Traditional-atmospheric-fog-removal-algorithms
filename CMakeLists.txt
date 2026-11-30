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

option(DEHAZE_BUILD_DEMOS "Build the photo and video demos" OFF)
if(DEHAZE_BUILD_DEMOS)
    find_package(OpenCV 4.5.5 EXACT REQUIRED COMPONENTS core imgproc imgcodecs videoio highgui)
    foreach(demo IN ITEMS demo_photo demo_video)
        add_executable(${demo} Demo/${demo}.cpp)
        target_link_libraries(${demo} PRIVATE Dehaze ${OpenCV_LIBS})
        if(MSVC)
            target_compile_options(${demo} PRIVATE /utf-8)
        endif()
    endforeach()
endif()
