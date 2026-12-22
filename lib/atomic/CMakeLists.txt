#[[
  Copyright 2026 Quintauris GmbH
  Licensed under the Apache License, Version 2.0 (the "License").
  https://www.apache.org/licenses/LICENSE-2.0
]]

csbl_static_library(
  NAME
  atomic
  SOURCES
  "${CMAKE_CURRENT_LIST_DIR}/include/csbl/atomic/csbl_atomic.h"
  "${CMAKE_CURRENT_LIST_DIR}/source/csbl_atomic\
${csbl_toolchain_specific_suffix}.s"
  INCLUDES
  "${CMAKE_CURRENT_LIST_DIR}/include"
  LIBRARIES
  machine)

csbl_test(NAME add LIBRARIES atomic)
csbl_test(NAME atomic LIBRARIES atomic)
