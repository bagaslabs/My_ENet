cmake_minimum_required(VERSION 3.16)

project(MyENet VERSION 2.3.0 LANGUAGES CXX)

option(MYENET_BUILD_EXAMPLE "Build the ENet connection example" ON)

add_library(myenet STATIC src/enet.cpp)
add_library(MyENet::MyENet ALIAS myenet)

target_include_directories(myenet
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(myenet PUBLIC cxx_std_11)
set_target_properties(myenet PROPERTIES
    CXX_EXTENSIONS ON
    EXPORT_NAME MyENet
)

if(WIN32)
    target_link_libraries(myenet PUBLIC ws2_32 winmm)
else()
    target_link_libraries(myenet PUBLIC m)
endif()

if(MYENET_BUILD_EXAMPLE)
    add_executable(enet_connect examples/connect.cpp)
    target_link_libraries(enet_connect PRIVATE MyENet::MyENet)
endif()

include(GNUInstallDirs)
install(TARGETS myenet EXPORT MyENetTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT MyENetTargets
    FILE MyENetTargets.cmake
    NAMESPACE MyENet::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/MyENet
)
