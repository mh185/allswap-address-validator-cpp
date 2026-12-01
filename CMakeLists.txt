cmake_minimum_required(VERSION 3.16)
project(allswap_address_validator VERSION 1.0.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(allswap_address_validator INTERFACE)
add_library(allswap_address_validator::allswap_address_validator ALIAS allswap_address_validator)

target_compile_features(allswap_address_validator INTERFACE cxx_std_17)
target_include_directories(
  allswap_address_validator
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

install(TARGETS allswap_address_validator EXPORT allswap_address_validatorTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(
  EXPORT allswap_address_validatorTargets
  FILE allswap_address_validatorTargets.cmake
  NAMESPACE allswap_address_validator::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/allswap_address_validator
)

configure_package_config_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/cmake/allswap_address_validatorConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/allswap_address_validatorConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/allswap_address_validator
)
write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/allswap_address_validatorConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)
install(
  FILES
    ${CMAKE_CURRENT_BINARY_DIR}/allswap_address_validatorConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/allswap_address_validatorConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/allswap_address_validator
)
