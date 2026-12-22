#[[
  Copyright 2026 Quintauris GmbH
  Licensed under the Apache License, Version 2.0 (the "License").
  https://www.apache.org/licenses/LICENSE-2.0
]]

csbl_static_library(
  NAME
  plic
  SOURCES
  "${CMAKE_CURRENT_LIST_DIR}/source/csbl_plic.c"
  "${CMAKE_CURRENT_LIST_DIR}/include/csbl/plic/csbl_plic.h"
  INCLUDES
  "${CMAKE_CURRENT_LIST_DIR}/include"
  LIBRARIES
  machine)

csbl_test(NAME plic LIBRARIES interrupt plic)
