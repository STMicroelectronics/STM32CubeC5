# file-format: 1.0.0
if(CMAKE_BUILD_TYPE STREQUAL "release_GCC_NUCLEO-C5K1RC")
  target_sources(${CMAKE_PROJECT_NAME} PRIVATE ../../application/example.c ../../application/main.c ../../application/stm32c5xx_pwr_optim_example.c ../../application/example.h ../../application/main.h ../../application/pwr_optim_example.h)
elseif(CMAKE_BUILD_TYPE STREQUAL "debug_GCC_NUCLEO-C5K1RC")
  target_sources(${CMAKE_PROJECT_NAME} PRIVATE ../../application/example.c ../../application/main.c ../../application/stm32c5xx_pwr_optim_example.c ../../application/example.h ../../application/main.h ../../application/pwr_optim_example.h)
endif()
