#[[
  Copyright 2026 Quintauris GmbH
  Licensed under the Apache License, Version 2.0 (the "License").
  https://www.apache.org/licenses/LICENSE-2.0
]]

csbl_static_library(
  NAME
  aclint
  SOURCES
  "${CMAKE_CURRENT_LIST_DIR}/source/csbl_aclint.c"
  "${CMAKE_CURRENT_LIST_DIR}/include/csbl/aclint/csbl_aclint.h"
  INCLUDES
  "${CMAKE_CURRENT_LIST_DIR}/include"
  LIBRARIES
  machine
  abi)

csbl_test(NAME aclint LIBRARIES interrupt aclint)
