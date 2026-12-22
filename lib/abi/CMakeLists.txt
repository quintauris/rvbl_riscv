#[[
  Copyright 2026 Quintauris GmbH
  Licensed under the Apache License, Version 2.0 (the "License").
  https://www.apache.org/licenses/LICENSE-2.0
]]

csbl_static_library(
  NAME
  abi
  SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/include/csbl/abi/csbl_abi.h"
  "${CMAKE_CURRENT_SOURCE_DIR}/source/\
csbl_abi${csbl_toolchain_specific_suffix}.s"
  INCLUDES
  "${CMAKE_CURRENT_SOURCE_DIR}/include"
  LIBRARIES
  type)

csbl_test(NAME global_pointer LIBRARIES abi)
csbl_test(NAME stack_pointer LIBRARIES abi)
csbl_test(NAME thread_pointer LIBRARIES abi)
csbl_test(NAME system_call LIBRARIES abi)
