#[[
  Copyright 2026 Quintauris GmbH
  Licensed under the Apache License, Version 2.0 (the "License").
  https://www.apache.org/licenses/LICENSE-2.0
]]

csbl_static_library(
  NAME
  imsic
  SOURCES
  "${CMAKE_CURRENT_LIST_DIR}/source/csbl_hart.c"
  "${CMAKE_CURRENT_LIST_DIR}/source/csbl_file.c"
  "${CMAKE_CURRENT_LIST_DIR}/include/csbl/imsic/csbl_common.h"
  "${CMAKE_CURRENT_LIST_DIR}/include/csbl/imsic/csbl_hart.h"
  "${CMAKE_CURRENT_LIST_DIR}/include/csbl/imsic/csbl_file.h"
  INCLUDES
  "${CMAKE_CURRENT_LIST_DIR}/include"
  LIBRARIES
  machine)

csbl_test(NAME imsic LIBRARIES interrupt imsic)
